"""Merge a run of one-function C files into one translation unit.

Usage: uv run tools/merge_tu.py <name> <first_func> <last_func> [--dry-run]

Writes src/<name>.c from the files of every function from <first_func> to <last_func> (address order):
includes first, then every type, extern and prototype once (in first-seen order), then the functions.
Prototypes of functions defined in the file are rebuilt from the definitions and kept only where a call
comes before the definition, so a caller's wrong guess at a signature shows up as a compile error.
config/splat.yaml gets one `c` entry for the run and one `.rodata` entry for its rodata, which must be a
contiguous run of per-function `.rodata` entries. The old files are deleted.

Merging can change code generation (prototypes now visible to every function, shared statics and strings),
so afterwards run `uv run tools/configure.py && uv run ninja`; the build must still say OK.
Declarations of one name that differ between the files are listed, since they are the usual cause of a
mismatch or a compile error; fix them by hand in the merged file.
"""
import argparse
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


def decl_name(text):
    for kind, rx in (("proto", PROTO_RE), ("extern", EXTERN_RE), ("type", TYPE_RE)):
        m = rx.match(text)
        if m:
            return kind, m.group(1)
    return None, None


def merge_sources(paths):
    includes, decls, funcs, seen, named, warnings = [], [], [], set(), {}, []
    for path in paths:
        for kind, text in top_level_items(path.read_text(encoding="utf-8")):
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
                if first[1] != key:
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


def rewrite_yaml(units, name):
    path = splat_yaml_path()
    lines = path.read_text(encoding="utf-8").splitlines()
    stubs = {u["stub"] for u in units}
    out, done_c, done_ro, ro_idx = [], False, False, []
    entry = re.compile(r"^(\s*)- \[(0x[0-9a-fA-F]+), (c|\.rodata), (\w+)\]\s*$")
    for k, line in enumerate(lines):
        m = entry.match(line)
        if m and m.group(4) in stubs:
            indent, off, kind = m.group(1), m.group(2), m.group(3)
            if kind == "c":
                if not done_c:
                    out.append(f"{indent}- [{off}, c, {name}]")
                    done_c = True
            else:
                ro_idx.append(k)
                if not done_ro:
                    out.append(f"{indent}- [{off}, .rodata, {name}]")
                    done_ro = True
            continue
        out.append(line)
    if ro_idx and ro_idx != list(range(ro_idx[0], ro_idx[-1] + 1)):
        raise SystemExit("the .rodata entries of these functions are not contiguous in config/splat.yaml; split the rodata blob between them first")
    return path, "\n".join(out) + "\n"


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("name", help="name of the merged file (src/<name>.c)")
    ap.add_argument("first", help="first function of the run")
    ap.add_argument("last", help="last function of the run")
    ap.add_argument("--dry-run", action="store_true", help="print the warnings and the merged file, change nothing")
    args = ap.parse_args()

    units = target_units()
    names = [u["name"] for u in units]
    if args.first not in names or args.last not in names:
        raise SystemExit("first/last must be functions that have their own C file")
    run = units[names.index(args.first) : names.index(args.last) + 1]
    paths = [ROOT / u["source"] for u in run]
    body, warnings = merge_sources(paths)
    for w in warnings:
        print("differs:", w)
    if args.dry_run:
        print(body)
        return
    yaml_path, yaml_text = rewrite_yaml(run, args.name)
    dst = ROOT / "src" / f"{args.name}.c"
    if dst.exists() and dst not in paths:
        raise SystemExit(f"{dst} already exists")
    for p in paths:
        p.unlink()
    dst.write_text(body, encoding="utf-8")
    yaml_path.write_text(yaml_text, encoding="utf-8")
    print(f"wrote {dst.relative_to(ROOT)} ({len(run)} functions); now run: uv run tools/configure.py && uv run ninja")


if __name__ == "__main__":
    main()
