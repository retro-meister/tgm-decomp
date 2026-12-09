"""Merge a run of one-function C files into one translation unit.

Usage: uv run tools/merge_tu.py <name> <first_func> <last_func> [--dry-run]

Writes src/<name>.c from the files of every function from <first_func> to <last_func> (address order):
includes first, then every type, extern and prototype once (in first-seen order), then the functions.
Prototypes of functions defined in the file are rebuilt from the definitions and kept only where a call
comes before the definition, so a caller's wrong guess at a signature shows up as a compile error.
config/splat.yaml gets one `c` entry for the run and one `.rodata` entry for the rodata range the run owns
(tools/tu_report.py), cut out of the `rodata` blobs. Strings in that range that the code names as
`D_xxxxxxxx` become literals. Const tables and strings reached only through pointer tables are listed:
they must be defined in the merged file by hand. The old files are deleted.

Merging can change code generation (prototypes now visible to every function, shared statics and strings),
so afterwards run `uv run tools/configure.py && uv run ninja`; the build must still say OK.
Declarations of one name that differ between the files are listed, since they are the usual cause of a
mismatch or a compile error; fix them by hand in the merged file.
"""
import argparse
import json
from pathlib import Path
import re

from common import ROOT
from split import splat_yaml_path, target_units

PROTO_RE = re.compile(r"^(?!typedef\b)[\w\s\*]*?\b(\w+)\s*\([^{]*\)\s*;$", re.S)
EXTERN_RE = re.compile(r"^extern\b[^;(]*?\b(\w+)\s*(?:\[[^;]*)?;$", re.S)
TYPE_RE = re.compile(r"^typedef\b.*?\b(\w+)\s*(?:\[[^\]]*\])?\s*;$", re.S)
DEFINE_RE = re.compile(r"^#\s*define\s+(\w+)")


def top_level_items(text):
    """Split C source without comments into (kind, text): 'pp', 'decl' or 'func'."""
    items = []
    i, n = 0, len(text)
    while i < n:
        if text[i].isspace():
            i += 1
            continue
        if text[i] == "#":
            j = i
            while True:
                end = text.find("\n", j)
                end = n if end < 0 else end
                if text[end - 1 : end] != "\\":
                    break
                j = end + 1
            items.append(("pp", text[i:end].rstrip()))
            i = end + 1
            continue
        depth, j, is_func, quote = 0, i, None, None
        while j < n:
            c = text[j]
            if quote:
                if c == "\\":
                    j += 1
                elif c == quote:
                    quote = None
            elif c in "\"'":
                quote = c
            elif c == "{":
                if depth == 0 and is_func is None:
                    is_func = text[i:j].rstrip().endswith(")")
                depth += 1
            elif c == "}":
                depth -= 1
                if depth == 0 and is_func:
                    break
            elif c == ";" and depth == 0:
                break
            j += 1
        items.append(("func" if is_func else "decl", text[i : j + 1].strip()))
        i = j + 1
    return items


def norm(text):
    return re.sub(r"\s+", " ", text).strip()


def proto_key(text):
    """A prototype without its parameter names, so `f(s32 a)` and `f(s32 arg0)` count as one."""
    m = re.match(r"^(.*?\()(.*)(\)\s*;)$", text, re.S)
    if not m or "(" in m.group(2):
        return text
    params = []
    for prm in m.group(2).split(","):
        prm = prm.strip()
        mm = re.match(r"^(.*?[\w\*])\s*\b(\w+)$", prm)
        params.append(mm.group(1).strip() if mm and mm.group(1).strip() not in ("unsigned", "signed", "struct", "const") else prm)
    return m.group(1) + ", ".join(re.sub(r"\s*\*\s*", " *", x) for x in params) + m.group(3)


def decl_name(text):
    m = re.match(r"^extern\s+[\w\s\*]+\(\s*\*\s*(\w+)\s*(\[[^\]]*\])*\s*\)\s*\(", text)
    if m:
        return "extern", m.group(1)
    for kind, rx in (("proto", PROTO_RE), ("extern", EXTERN_RE), ("type", TYPE_RE)):
        m = rx.match(text)
        if m:
            return kind, m.group(1)
    return None, None


NARROW = {"u8", "s8", "u16", "s16", "char", "unsigned char", "short", "unsigned short", "signed char"}


def param_types(text):
    """Parameter types of a prototype or definition head, or None."""
    m = re.match(r"^.*?\((.*)\)\s*;?$", proto_key(norm(text).rstrip("{; ") + ";"), re.S)
    if not m or "(" in m.group(1):
        return None
    return [x.strip() for x in m.group(1).split(",")]


def split_args(text):
    out, depth, cur, quote = [], 0, "", None
    for c in text:
        if quote:
            cur += c
            if c == quote and not cur.endswith("\\" + quote):
                quote = None
            continue
        if c in "\"'":
            quote = c
        if c in "([{":
            depth += 1
        elif c in ")]}":
            depth -= 1
        if c == "," and depth == 0:
            out.append(cur.strip())
            cur = ""
        else:
            cur += c
    out.append(cur.strip())
    return out


def cast_narrow_calls(text_all, name, casts):
    """Add (type) casts to the listed argument positions of every call of `name` inside function bodies."""
    out, pos = [], 0
    for m in re.finditer(rf"\b{name}\s*\(", text_all):
        line_start = text_all.rfind("\n", 0, m.start()) + 1
        if not text_all[line_start].isspace():
            continue
        depth, j = 1, m.end()
        while depth and j < len(text_all):
            depth += {"(": 1, ")": -1}.get(text_all[j], 0)
            j += 1
        args = split_args(text_all[m.end() : j - 1])
        for i, typ in casts.items():
            if i < len(args) and not args[i].startswith(f"({typ})"):
                simple = re.fullmatch(r"[\w.]+(->[\w.]+)*(\[[^\]]*\])*", args[i])
                args[i] = f"({typ})" + (args[i] if simple else f"({args[i]})")
        out.append(text_all[pos : m.end()] + ", ".join(args) + ")")
        pos = j
    out.append(text_all[pos:])
    return "".join(out)


def header_decls():
    """Typedef bodies and extern declarations of the shared headers."""
    types, externs = {}, {}
    for header in ("common.h", "psyq.h", "game.h"):
        path = ROOT / "include" / header
        if not path.is_file():
            continue
        text = re.sub(r"/\*.*?\*/", "", path.read_text(encoding="utf-8"), flags=re.S)
        text = re.sub(r"//[^\n]*", "", text)
        for kind, item in top_level_items(text):
            if kind != "decl":
                continue
            what, name = decl_name(item)
            if what == "type":
                types[name] = norm(item)
            elif what == "extern":
                externs[name] = norm(item)
    return types, externs


def extern_shape(text):
    """`extern T name[dims];` without the first array size, to compare `x[]` with `x[4]`."""
    return re.sub(r"(\b\w+)\s*\[[^\]]*\]", r"\1[]", norm(text), count=1)


def view_cast(text, name):
    """An expression that reads `name` with the type of this extern declaration, or None."""
    m = re.match(rf"^extern\s+(.*?)\b{name}\b\s*(.*);$", norm(text))
    if not m or "(" in m.group(1) + m.group(2):
        return None
    prefix, suffix = m.group(1).strip(), m.group(2).strip()
    if suffix.startswith("["):
        rest = suffix[suffix.index("]") + 1 :]
        if not suffix.startswith("[]"):
            return f"(*({prefix} (*){suffix})&{name})"
        return f"(({prefix} (*){rest})&{name})" if rest else f"(({prefix} *)&{name})"
    return f"(*({prefix} *)&{name})"


def merge_sources(paths):
    includes, decls, funcs, seen, named, warnings = [], [], [], set(), {}, []
    head_types, head_externs = header_decls()
    types, taken, local_externs = dict(head_types), set(), {}
    paths = [p if isinstance(p, tuple) else (p.name, p.read_text(encoding="utf-8")) for p in paths]
    defs = {}
    for _, text_all in paths:
        for kind, text in top_level_items(text_all):
            if kind == "func":
                head = text[: text.index("{")]
                m = re.search(r"\b(\w+)\s*\([^()]*\)\s*$", head)
                if m and param_types(head) is not None:
                    defs[m.group(1)] = param_types(head)
    wider = {}
    for _, text_all in paths:
        for kind, text in top_level_items(text_all):
            what, name = decl_name(text) if kind == "decl" else (None, None)
            if what == "proto" and name in defs and param_types(text) is not None:
                mine = [t for t in param_types(text) if t != "void"]
                have = [t for t in defs[name] if t != "void"]
                if len(mine) > len(have) and len(mine) > len(wider.get(name, [])):
                    wider[name] = mine
    grown = []
    for fname, text_all in paths:
        for name, mine in wider.items():
            m = re.search(rf"^([\w \*]+?\b{name})\s*\(([^()]*)\)(\s*\{{)", text_all, re.M)
            if not m:
                continue
            have = [] if m.group(2).strip() in ("", "void") else [x.strip() for x in m.group(2).split(",")]
            extra = [f"{t} arg{i}".replace("* arg", "*arg") for i, t in enumerate(mine) if i >= len(have)]
            text_all = text_all[: m.start()] + f"{m.group(1)}({', '.join(have + extra)}){m.group(3)}" + text_all[m.end() :]
            defs[name] = [t for t in defs[name] if t != "void"] + mine[len(have) :]
            warnings.append(f"{name} gets {len(extra)} more parameter(s): its callers pass them")
        grown.append((fname, text_all))
    paths = grown
    variants = {}
    for _, text_all in paths:
        for kind, text in top_level_items(text_all):
            what, name = decl_name(text) if kind == "decl" else (None, None)
            if what == "proto" and name not in defs and param_types(text) is not None:
                variants.setdefault(name, []).append(norm(text))
    canon = {}
    for name, texts in variants.items():
        keys = {proto_key(t) for t in texts}
        if len(keys) < 2:
            continue
        rets = [re.match(rf"^(.*?)\b{name}\b", t).group(1).strip() for t in texts]
        ret = next((r for r in rets if r != "void"), "void")
        lists = [param_types(t) for t in texts]
        width = max(len(l) for l in lists)
        base = next(l for l in lists if len(l) == width)
        params = []
        for i in range(width):
            options = [l[i] for l in lists if i < len(l)]
            params.append(next((o for o in options if o not in NARROW), base[i]))
        canon[name] = f"{ret} {name}({', '.join(params)});".replace("* ", "*")
        defs[name] = params
        warnings.append(f"proto {name}: {len(keys)} variants, using `{canon[name]}`")
    fixed = []
    for fname, text_all in paths:
        for kind, text in top_level_items(text_all):
            what, name = decl_name(text) if kind == "decl" else (None, None)
            if what == "proto" and name in canon and param_types(text) is not None:
                mine, real = param_types(text), defs[name]
                casts = {i: t for i, t in enumerate(mine) if i < len(real) and t != real[i] and t in NARROW and real[i] not in NARROW}
                text_all = text_all.replace(text, canon[name], 1)
                if casts:
                    text_all = cast_narrow_calls(text_all, name, casts)
                    warnings.append(f"calls of {name} in {fname} get casts {casts}: its prototype there was narrower")
                continue
            if what == "proto" and name in defs and param_types(text) is not None:
                mine, real = param_types(text), defs[name]
                casts = {i: t for i, t in enumerate(mine) if i < len(real) and t != real[i] and t in NARROW and real[i] not in NARROW}
                if casts:
                    text_all = cast_narrow_calls(text_all, name, casts)
                    warnings.append(f"calls of {name} in {fname} get casts {casts}: its prototype there was narrower than the definition")
        fixed.append((fname, text_all))
    paths = fixed
    for path in paths:
        source = path
        path = Path(source[0])
        text_all = source[1]
        for kind, text in top_level_items(text_all):
            what, name = decl_name(text) if kind == "decl" else (None, None)
            if what != "type":
                continue
            body = norm(text)
            if name in types and types[name] != body:
                n = 2
                while f"{name}_{n}" in taken or re.search(rf"\b{name}_{n}\b", text_all):
                    n += 1
                same = next((alias for alias, b in types.items() if b == re.sub(rf"\b{name}\b", alias, body) and alias.startswith(name + "_")), None)
                new = same or f"{name}_{n}"
                text_all = re.sub(rf"\b{name}\b", new, text_all)
                types[new] = norm(re.sub(rf"\b{name}\b", new, text))
                taken.add(new)
                if not same:
                    warnings.append(f"type {name}: {path.name} defines it differently, kept as {new}")
            else:
                types[name] = body
        for kind, text in top_level_items(text_all):
            what, name = decl_name(text) if kind == "decl" else (None, None)
            if what == "type" and name in head_types and head_types[name] == norm(text):
                text_all = text_all.replace(text, "", 1)
            if what != "extern":
                continue
            if name not in head_externs and name not in local_externs:
                local_externs[name] = norm(text)
                continue
            where = "game.h" if name in head_externs else "an earlier function"
            first = head_externs.get(name) or local_externs[name]
            if extern_shape(text) == extern_shape(first):
                text_all = text_all.replace(text, "", 1)
                continue
            view = view_cast(text, name)
            if view is None:
                warnings.append(f"extern {name}: {path.name} declares `{norm(text)}`, {where} `{first}`")
                continue
            body_start = text_all.index(text) + len(text)
            text_all = text_all[: text_all.index(text)] + re.sub(rf"\b{name}\b", lambda m: view, text_all[body_start:])
            warnings.append(f"view: {path.name} reads {name} as `{norm(text)[7:-1]}` ({where}: `{first[7:-1]}`), kept through a cast")
        for kind, text in top_level_items(text_all):
            key = norm(text)
            if kind == "func":
                if key in seen:
                    continue
                seen.add(key)
                funcs.append(text)
                continue
            if kind == "pp" and text.startswith("#include"):
                if key not in seen:
                    includes.append(text)
                seen.add(key)
                continue
            if kind == "decl" and decl_name(text)[0] == "proto":
                key = proto_key(key)
            if key in seen:
                continue
            seen.add(key)
            if kind == "pp":
                m = DEFINE_RE.match(text)
                what, name = ("define", m.group(1)) if m else (None, None)
            else:
                what, name = decl_name(text)
            if name:
                first = named.setdefault((what, name), (path.name, key))
                if first[1] != key and not (what == "proto" and proto_key(first[1]) == proto_key(key)):
                    warnings.append(f"{what} {name}: {first[0]} has `{first[1][:90]}`, {path.name} has `{key[:90]}`")
            decls.append(text)
    decls, protos = own_prototypes(decls, funcs)
    if any(norm(i) == '#include "game.h"' for i in includes):
        includes = [i for i in includes if norm(i) != '#include "common.h"']
    blocks = ["\n".join(includes), "\n".join(decls), "\n".join(protos), "\n\n".join(funcs)]
    return "\n\n".join(b for b in blocks if b) + "\n", warnings


def own_prototypes(decls, funcs):
    """Replace the callers' guesses at prototypes of functions defined here with ones taken from the
    definitions, and keep only those needed because a call comes before the definition."""
    sigs = {}
    for text in funcs:
        head = text[: text.index("{")].strip()
        m = re.search(r"\b(\w+)\s*\([^()]*\)$", head)
        if m and not head.startswith("static inline"):
            sigs[m.group(1)] = head
    kept = [d for d in decls if not (decl_name(d)[0] == "proto" and decl_name(d)[1] in sigs)]
    order = list(sigs)
    needed = []
    for k, text in enumerate(funcs):
        for name in order:
            if name not in needed and re.search(rf"\b{name}\s*\(", text[text.index("{") :]):
                defined_at = next(i for i, f in enumerate(funcs) if f[: f.index("{")].strip() == sigs[name])
                if defined_at > k:
                    needed.append(name)
    return kept, [sigs[name] + ";" for name in order if name in needed]


def c_literal(raw):
    out = []
    for b in raw:
        if b == 0x22 or b == 0x5C:
            out.append("\\" + chr(b))
        elif b == 10:
            out.append("\\n")
        elif 0x20 <= b < 0x7F:
            out.append(chr(b))
        else:
            out.append("\\%03o" % b)
    return '"' + "".join(out) + '"'


def rodata_plan(run):
    """The rodata range the run owns, its string labels as C literals, and what blocks moving it."""
    import tu_report

    res = tu_report.analyse(8, 3)
    funcs, ro = res["funcs"], res["ro"]
    index = {f["name"]: i for i, f in enumerate(funcs)}
    a, b = index[run[0]["name"]], index[run[-1]["name"]]
    def by_table(it):
        via = sorted(it.get("via_users") or [])
        return not it["users"] and via and a <= via[0] <= b

    owned = [it for it in ro if (it["users"] and a <= it["users"][0] <= b) or by_table(it)]
    if not owned:
        return None, None, {}, [], {}
    start = owned[0]["addr"]
    last = owned[-1]
    end = last["addr"] + last["size"]
    k = ro.index(last) + 1
    if k < len(ro) and ro[k]["kind"] == "pad" and k + 1 < len(ro) and not ro[k + 1]["users"]:
        end = ro[k]["addr"] + ro[k]["size"]
    strings, problems, pads = {}, [], {}
    for it in ro:
        if not start <= it["addr"] < end:
            continue
        users = it["users"]
        if users and (users[0] < a or users[-1] > b):
            problems.append(f"{it['kind']} {it['addr']:08X} {it['text']} is also used outside the run")
        elif it["kind"] == "str" and (it["label"] or it.get("via")):
            if it["label"] and users and not it.get("via"):
                strings[it["label"]] = c_literal(it["raw"])
            if it.get("garbage"):
                pads[it["raw"].decode("latin-1")] = it["garbage"].hex()
        elif it["kind"] == "str" and not users:
            problems.append(f"string {it['addr']:08X} {it['text']} has no label and no pointer table")
        elif it["kind"] == "const":
            problems.append(f"const {it['addr']:08X} ({it['size']} bytes, label {it['label']}) must be defined in C")
    return start, end, strings, problems, pads


ENTRY_RE = re.compile(r"^(\s*)- \[(0x[0-9a-fA-F]+), ([.\w]+), (\w+)\]\s*$")


def rewrite_yaml(units, name, ro_start=None, ro_end=None):
    path = splat_yaml_path()
    lines = path.read_text(encoding="utf-8").splitlines()
    stubs = {u["stub"] for u in units}
    vram = 0x80010000
    out, done_c = [], False
    ro_offs = [int(m.group(2), 16) for m in map(ENTRY_RE.match, lines) if m and m.group(3) in (".rodata", "rodata")]
    for line in lines:
        m = ENTRY_RE.match(line)
        if not m:
            out.append(line)
            continue
        indent, off, kind, stub = m.group(1), int(m.group(2), 16), m.group(3), m.group(4)
        if kind == "c" and stub in stubs:
            if not done_c:
                out.append(f"{indent}- [{off:#x}, c, {name}]")
                done_c = True
            continue
        if kind in (".rodata", "rodata") and ro_start is not None:
            s_off, e_off = ro_start - vram, ro_end - vram
            if kind == ".rodata" and stub in stubs and not s_off <= off < e_off:
                raise SystemExit(f"rodata entry {off:#x} of {stub} is outside the run's rodata range")
            if s_off <= off < e_off:
                if kind == ".rodata" and stub not in stubs:
                    raise SystemExit(f"rodata entry {off:#x} of {stub} is inside the run's rodata range")
                if off == s_off:
                    out.append(f"{indent}- [{off:#x}, .rodata, {name}]")
                    if e_off not in ro_offs and not any(s_off < o < e_off for o in ro_offs):
                        out.append(f"{indent}- [{e_off:#x}, rodata, rodata_{e_off:06x}]")
                elif not any(s_off < o < off for o in ro_offs) and s_off not in ro_offs:
                    pass
                continue
            prev = max((o for o in ro_offs if o <= s_off), default=None)
            nxt = min((o for o in ro_offs if o >= e_off), default=None)
            out.append(line)
            if off == prev and prev != s_off:
                out.append(f"{indent}- [{s_off:#x}, .rodata, {name}]")
                if nxt != e_off:
                    out.append(f"{indent}- [{e_off:#x}, rodata, rodata_{e_off:06x}]")
            continue
        out.append(line)
    if ro_start is not None and (ro_start - vram) in ro_offs:
        e_off = ro_end - vram
        if e_off not in ro_offs and not any(f"[{e_off:#x}," in l for l in out):
            k = max(i for i, l in enumerate(out) if (mm := ENTRY_RE.match(l)) and mm.group(3) in (".rodata", "rodata") and int(mm.group(2), 16) < e_off)
            ind = ENTRY_RE.match(out[k]).group(1)
            out.insert(k + 1, f"{ind}- [{e_off:#x}, rodata, rodata_{e_off:06x}]")
    return path, "\n".join(out) + "\n"


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("name", help="name of the merged file (src/<name>.c)")
    ap.add_argument("first", nargs="?", help="first function of the run")
    ap.add_argument("last", nargs="?", help="last function of the run")
    ap.add_argument("--remerge", action="store_true", help="rebuild src/<name>.c of an already merged unit from the one-function files in git HEAD")
    ap.add_argument("--force", action="store_true", help="merge even when rodata still needs hand-written definitions")
    ap.add_argument("--dry-run", action="store_true", help="print the warnings and the merged file, change nothing")
    args = ap.parse_args()

    units = target_units()
    names = [u["name"] for u in units]
    if args.remerge:
        import subprocess

        from split import load_symbols

        unit = next(u for u in units if u["stub"] == args.name)
        inside = sorted((addr, n) for n, (addr, size) in load_symbols().items() if unit["address"] <= addr < unit["address"] + unit["span"] and n != "_gp")
        sources = []
        for _, n in inside:
            got = subprocess.run(["git", "show", f"HEAD:src/{n}.c"], cwd=ROOT, capture_output=True, text=True)
            if got.returncode == 0:
                sources.append((f"{n}.c", got.stdout))
        body, warnings = merge_sources(sources)
        run = [{"name": inside[0][1]}, {"name": inside[-1][1]}]
        _, _, strings, problems, pads = rodata_plan(run)
        for label, lit in strings.items():
            body = re.sub(rf"^extern [^;]*\b{label}\b[^;]*;\n", "", body, flags=re.M)
            body = re.sub(rf"\b{label}\b", lambda m: lit, body)
        for w in warnings + problems:
            print("note:", w)
        (ROOT / "src" / f"{args.name}.c").write_text(body, encoding="utf-8")
        print(f"rewrote src/{args.name}.c from {len(sources)} files")
        return
    if args.first not in names or args.last not in names:
        raise SystemExit("first/last must be functions that have their own C file")
    run = units[names.index(args.first) : names.index(args.last) + 1]
    paths = [ROOT / u["source"] for u in run]
    body, warnings = merge_sources(paths)
    ro_start, ro_end, strings, problems, pads = rodata_plan(run)
    for label, lit in strings.items():
        body = re.sub(rf"^extern [^;]*\b{label}\b[^;]*;\n", "", body, flags=re.M)
        body = re.sub(rf"\b{label}\b", lambda m: lit, body)
    for w in warnings:
        print("differs:", w)
    for w in problems:
        print("rodata:", w)
    if ro_start is not None:
        print(f"rodata range {ro_start:08X}-{ro_end:08X}, {len(strings)} strings become literals")
    if args.dry_run:
        print(body)
        return
    if problems and not args.force:
        raise SystemExit("rodata of this run needs definitions in C first (--force merges anyway)")
    yaml_path, yaml_text = rewrite_yaml(run, args.name, ro_start, ro_end)
    dst = ROOT / "src" / f"{args.name}.c"
    if dst.exists() and dst not in paths:
        raise SystemExit(f"{dst} already exists")
    for p in paths:
        p.unlink()
    dst.write_text(body, encoding="utf-8")
    if pads:
        pad_path = ROOT / "config" / "rodata-pad.json"
        table = json.loads(pad_path.read_text()) if pad_path.exists() else {}
        table.setdefault(f"src/{args.name}.c", {}).update(pads)
        pad_path.write_text(json.dumps(table, indent=2, sort_keys=True) + "\n", encoding="utf-8")
        print(f"recorded {len(pads)} stale alignment pads in config/rodata-pad.json")
    yaml_path.write_text(yaml_text, encoding="utf-8")
    print(f"wrote {dst.relative_to(ROOT)} ({len(run)} functions); now run: uv run tools/configure.py && uv run ninja")


if __name__ == "__main__":
    main()
