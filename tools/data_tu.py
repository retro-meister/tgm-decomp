"""Move the initialised data (.data) of a translation unit from the disassembly into its C file.

Usage: uv run tools/data_tu.py --plan                 show which file gets which run of .data
       uv run tools/data_tu.py <name> [--dry-run]     write the definitions into src/<name>.c
       uv run tools/data_tu.py --all                  every file in the plan, keeping only byte-identical ones

Each object file has one contiguous .data section and the objects are linked in code order, so the data
symbols are assigned to files in address order (a file that uses a symbol is preferred as its owner).
A definition takes the type the file (or a shared header) already declares for the symbol and gets its
initializer from the ROM bytes: pointers become symbols or string literals, struct padding must be zero.
A symbol nothing declares gets a type guessed from its words; those are listed as notes to look at.

The file's `extern` line is replaced by the definition, config/splat.yaml gets a `.data` entry for the
file, and the build must still be byte-identical (`uv run tools/configure.py && uv run ninja`).
"""
import argparse
import json
from pathlib import Path
import re
import struct
import subprocess

import clayout
from common import BASEROM, ROOT
from merge_tu import ENTRY_RE, c_literal, decl_name, header_decls, norm, top_level_items
from split import splat_yaml_path

VRAM = 0x80010000
SNAPSHOT = ROOT / "build" / "data_syms.json"
FUNC_DEF_RE = re.compile(r"^(?!static inline)([\w \*]+?\b(\w+)\s*\([^;{]*\))\s*\{", re.M)


def snapshot():
    if not SNAPSHOT.is_file():
        import tu_report

        r = tu_report.analyse(8)
        names = [f["name"] for f in r["funcs"]]
        data = [{"addr": d["addr"], "size": d["size"], "name": d["name"], "users": [names[u] for u in d["users"]]} for d in r["data"]]
        ro = [{"addr": x["addr"], "size": x["size"], "kind": x["kind"], "label": x.get("label"),
               "users": [names[u] for u in x.get("users", [])]} for x in r["ro"]]
        SNAPSHOT.write_text(json.dumps({"funcs": names, "data": data, "ro": ro}, indent=1))
    return json.loads(SNAPSHOT.read_text())


def source_files(funcs):
    """Files of src/ in code order with the functions each defines."""
    owner = {}
    for path in (ROOT / "src").rglob("*.c"):
        for m in FUNC_DEF_RE.finditer(path.read_text(encoding="utf-8")):
            owner.setdefault(m.group(2), path.stem)
    order, of = [], {}
    for name in funcs:
        stem = owner.get(name)
        if stem is None:
            continue
        of[name] = stem
        if stem not in order:
            order.append(stem)
    return order, of


def plan(snap):
    """Assign each data symbol to a file, non-decreasing in link order. Between two files there is a
    slot for a data-only file, which takes tables that are used but sit out of code order."""
    order, of = source_files(snap["funcs"])
    syms = snap["data"]
    slots = []
    for stem in order:
        slots += [None, stem]
    slots.append(None)
    n, m = len(syms), len(slots)
    INF = 10**9
    rom = (BASEROM / "MAIN.BIN").read_bytes()
    strings = {x["addr"] for x in snap["ro"] if x["kind"] == "str"}
    entries = [(int(e.group(2), 16) + VRAM, e.group(3), e.group(4)) for e in map(ENTRY_RE.match, splat_yaml_path().read_text().splitlines()) if e]

    def rodata_owner(addr):
        prev = None
        for off, kind, name in entries:
            if off > addr:
                break
            prev = (kind, name)
        return prev[1] if prev and prev[0] == ".rodata" else None

    cost = [[0] * m for _ in range(n)]
    for i, s in enumerate(syms):
        users = {of[u] for u in s["users"] if u in of}
        words = struct.unpack(f"<{s['size'] // 4}I", rom[s["addr"] - VRAM : s["addr"] - VRAM + s["size"] // 4 * 4]) if s["addr"] % 4 == 0 else ()
        homes = {rodata_owner(w) for w in words if w in strings} - {None}
        for f, stem in enumerate(slots):
            if len(homes) == 1:
                cost[i][f] = 0 if stem in homes else 100
            elif stem is None:
                cost[i][f] = 2 if users else 1
            else:
                cost[i][f] = 0 if stem in users else (1 if not users else 5)
    best = [[INF] * m for _ in range(n)]
    back = [[0] * m for _ in range(n)]
    best[0] = cost[0][:]
    for i in range(1, n):
        run, arg = INF, 0
        for f in range(m):
            if best[i - 1][f] < run:
                run, arg = best[i - 1][f], f
            stay = best[i - 1][f]
            if stay <= run:
                best[i][f], back[i][f] = stay + cost[i][f], f
            else:
                best[i][f], back[i][f] = run + cost[i][f], arg
    f = min(range(m), key=lambda k: best[n - 1][k])
    assign = [0] * n
    for i in range(n - 1, -1, -1):
        assign[i] = f
        f = back[i][f]
    runs, prev = {}, None
    for s, f in zip(syms, assign):
        stem = slots[f]
        if stem is None:
            stem = prev if prev and prev.startswith("data_") and runs[prev][-1]["slot"] == f else f"data_{s['addr']:08X}"
        runs.setdefault(stem, []).append(dict(s, slot=f))
        prev = stem
    names = list(runs)
    for k, stem in enumerate(names):
        if not stem.startswith("data_") or k == 0 or names[k - 1].startswith("data_"):
            continue
        home = runs[names[k - 1]]
        lo, hi = home[0]["addr"], home[-1]["addr"] + home[-1]["size"]
        words = []
        for s in runs[stem]:
            if s["addr"] % 4 == 0:
                words += struct.unpack(f"<{s['size'] // 4}I", rom[s["addr"] - VRAM : s["addr"] - VRAM + s["size"] // 4 * 4])
        if words and all(w == 0 or lo <= w < hi for w in words) and any(words):
            home += runs.pop(stem)
    return runs


TYPE_NAME_RE = re.compile(r"\b[A-Za-z_]\w*\b")


class View:
    """The declarations one source file has: parsed types plus the text of its own typedefs and externs."""

    cache = {}

    def __init__(self, stem):
        self.stem = stem
        self.path = ROOT / "src" / f"{stem}.c"
        self.decls = clayout.Decls(self.path)
        self.text = self.path.read_text(encoding="utf-8")
        self.externs, self.types, self.funcs = {}, {}, []
        for kind, item in top_level_items(self.text):
            if kind == "decl":
                what, name = decl_name(item)
                if what == "extern":
                    self.externs[name] = norm(item)
                elif what == "type":
                    self.types[name] = item
            elif kind == "func":
                m = re.search(r"\b(\w+)\s*\([^()]*\)\s*$", item[: item.index("{")])
                if m and not item.lstrip().startswith("static inline"):
                    self.funcs.append((m.group(1), item))

    @classmethod
    def of(cls, stem):
        if stem not in cls.cache:
            cls.cache[stem] = cls(stem)
        return cls.cache[stem]

    def extern_text(self, name):
        return self.externs.get(name) or header_decls()[1].get(name)

    def closure(self, text, seen=None):
        """Names of this file's own typedefs that `text` needs, in file order."""
        seen = set() if seen is None else seen
        for word in TYPE_NAME_RE.findall(text):
            if word in self.types and word not in seen:
                seen.add(word)
                self.closure(self.types[word], seen)
        return [n for n in self.types if n in seen]


class Emitter:
    def __init__(self, stem, snap):
        self.stem = stem
        self.path = ROOT / "src" / f"{stem}.c"
        self.own = View.of(stem) if self.path.is_file() else None
        self.rom = (BASEROM / "MAIN.BIN").read_bytes()
        self.snap = snap
        self.strings = {x["addr"]: x for x in snap["ro"] if x["kind"] == "str"}
        self.data_at = {d["addr"]: d for d in snap["data"]}
        self.file_of = source_files(snap["funcs"])[1]
        self.symbols = {}
        for line in (ROOT / "build" / "good.map").read_text().splitlines():
            m = re.match(r"^\s+0x([0-9a-f]{8,16})\s+(\w+)(?: = .*)?$", line)
            if m:
                addr = int(m.group(1), 16) & 0xFFFFFFFF
                old = self.symbols.get(addr)
                if old is None or (old.startswith("D_") and not m.group(2).startswith("D_")):
                    self.symbols[addr] = m.group(2)
        for d in snap["data"]:
            self.symbols.setdefault(d["addr"], d["name"])
        self.func_names = set(snap["funcs"])
        self.notes = []
        self.refs = []
        self.used_strings = []
        self.used_shared = []
        self.shared = {}
        lo, hi = snap["data"][0]["addr"] - VRAM, snap["data"][-1]["addr"] + snap["data"][-1]["size"] - VRAM
        self.pointed = {}
        for (word,) in struct.iter_unpack("<I", self.rom[lo:hi]):
            if word in self.strings:
                self.pointed[word] = self.pointed.get(word, 0) + 1
        self.inside = []
        self.emitted = {}
        self.view = self.own

    def bytes_at(self, addr, size):
        return self.rom[addr - VRAM : addr - VRAM + size]

    def pointer(self, value, pointee, raw_int=False):
        cast = "(u32)" if raw_int else ""
        if value == 0:
            return "0" if raw_int else "NULL"
        if value in self.strings:
            raw = self.rom[value - VRAM : self.rom.index(b"\0", value - VRAM)]
            self.used_strings.append(value)
            return cast + c_literal(raw)
        name = self.symbols.get(value)
        if name is None and value in self.strings and self.strings[value]["label"]:
            name = self.strings[value]["label"]
        if name is None or not (0x80010000 <= value < 0x80200000):
            return None
        if name in self.func_names:
            self.refs.append((name, self.view))
            return cast + name
        for view in (self.view, self.own):
            t = view.decls.externs.get(name) if view else None
            if t is not None and view.extern_text(name):
                self.refs.append((name, view))
                return cast + (name if t[0] == "array" else f"&{name}")
        if name in self.emitted:
            return cast + (name if self.emitted[name] else f"&{name}")
        if value in self.data_at:
            for user in self.data_at[value]["users"]:
                view = View.of(self.file_of[user])
                t = view.decls.externs.get(name)
                if t is not None and view.extern_text(name):
                    self.refs.append((name, view))
                    return cast + (name if t[0] == "array" else f"&{name}")
        return None

    def address(self, value, t):
        """An address kept in an integer field, as a cast of the string or symbol it points at."""
        if value not in self.strings and value not in self.data_at and self.symbols.get(value) not in self.func_names:
            return None
        text = self.pointer(value, ("void",))
        if text is None:
            return None
        self.notes.append(f"integer field holds the address {text[:30]}: its type should be a pointer")
        return f"({'s32' if t[2] else 'u32'}){text}"

    def number(self, value, size, signed, hexa):
        if signed and value >= 1 << (size * 8 - 1):
            value -= 1 << (size * 8)
        if hexa and not signed and value > 9:
            return f"0x{value:0{size * 2}X}"
        return str(value)

    def init(self, t, data, where, hexa=None):
        k = t[0]
        if k == "int":
            value = int.from_bytes(data[: t[1]], "little")
            if t[1] == 4 and 0x80010000 <= value < 0x80200000:
                text = self.address(value, t)
                if text:
                    return text
            return self.number(value, t[1], t[2], hexa if hexa is not None else True)
        if k == "ptr":
            value = int.from_bytes(data[:4], "little")
            text = self.pointer(value, t[1])
            if text is None:
                self.notes.append(f"{where}: pointer {value:#010x} has no declared symbol, written as a number")
                return f"(void *)0x{value:08X}"
            return text
        if k == "array":
            elem = t[1]
            size = clayout.sizeof(elem)
            count = t[2] if t[2] is not None else len(data) // size
            if elem[0] == "int" and elem[1] == 1 and len(elem) > 3:
                raw = bytes(data[: count * size])
                body = raw.rstrip(b"\0")
                if body and b"\0" not in body and all(b >= 0x20 for b in body):
                    return c_literal(body)
            if elem[0] == "int":
                vals = [int.from_bytes(data[i * size : (i + 1) * size], "little") for i in range(count)]
                hexa = (not elem[2]) and any(v > 9 for v in vals)
                out = []
                for v in vals:
                    text = self.address(v, elem) if size == 4 and 0x80010000 <= v < 0x80200000 else None
                    out.append(text or self.number(v, size, elem[2], hexa))
                return out
            return [self.init(elem, data[i * size : (i + 1) * size], f"{where}[{i}]") for i in range(count)]
        if k == "struct":
            covered = bytearray(len(data))
            parts = []
            for name, ft, off in t[2]:
                size = clayout.sizeof(ft)
                covered[off : off + size] = b"\1" * size
                parts.append(self.init(ft, data[off : off + size], f"{where}.{name}"))
            for i, c in enumerate(covered):
                if not c and data[i]:
                    raise ValueError(f"{where}: padding byte at +{i:#x} is not zero")
            return parts
        if k == "union":
            name, ft, _ = t[2][0]
            size = clayout.sizeof(ft)
            if any(data[size:]):
                raise ValueError(f"{where}: union bytes after its first member are not zero")
            return [self.init(ft, data[:size], f"{where}.{name}")]
        raise ValueError(f"{where}: cannot initialise {k}")

    def render(self, value, indent=0, width=100):
        pad = " " * indent
        if isinstance(value, str):
            return value
        flat = [self.render(v, indent + 4, width) if not isinstance(v, str) else v for v in value]
        one = "{ " + ", ".join(flat) + " }"
        if "\n" not in one and len(one) + indent <= width and not any(isinstance(v, list) and any(isinstance(w, list) for w in v) for v in value):
            return one
        if all(isinstance(v, str) for v in value):
            lines, cur = [], ""
            for item in flat:
                piece = item + ","
                if cur and len(cur) + 1 + len(piece) + indent + 4 > width:
                    lines.append(cur)
                    cur = piece
                else:
                    cur = piece if not cur else cur + " " + piece
            if cur:
                lines.append(cur)
            return "{\n" + "".join(f"{pad}    {l}\n" for l in lines) + pad + "}"
        return "{\n" + "".join(f"{pad}    {f},\n" for f in flat) + pad + "}"

    def guess(self, sym):
        """Type and initializer for a symbol no declaration covers."""
        addr, size = sym["addr"], sym["size"]
        data = self.bytes_at(addr, size)
        name = sym["name"]
        if addr % 4 == 0 and size % 4 == 0:
            words = struct.unpack(f"<{size // 4}I", data)
            ptrs = [self.pointer(w, ("void",)) for w in words]
            if all(p is not None for p in ptrs) and any(w for w in words):
                if all(w == 0 or w in self.strings for w in words):
                    return f"char *{name}[]", ptrs
                if all(w == 0 or self.symbols.get(w) in self.func_names for w in words):
                    return f"void (*{name}[])()", ptrs
                return f"void *{name}[]", ptrs
            vals = []
            for w in words:
                p = self.pointer(w, ("void",), raw_int=True) if 0x80010000 <= w < 0x80200000 and w % 4 == 0 else None
                vals.append(p if p is not None else self.number(w, 4, True, False))
            if any(0x80010000 <= w < 0x80200000 and w % 4 == 0 for w in words):
                return f"u32 {name}[]", [v if not v.lstrip("-").isdigit() or int(v) >= 0 else f"0x{int(v) & 0xFFFFFFFF:08X}" for v in vals]
            if size == 4:
                return f"s32 {name}", vals[0]
            return f"s32 {name}[]", vals
        if addr % 2 == 0 and size % 2 == 0:
            words = struct.unpack(f"<{size // 2}h", data)
            if size == 2:
                return f"s16 {name}", str(words[0])
            return f"s16 {name}[]", [str(w) for w in words]
        if size == 1:
            return f"u8 {name}", str(data[0])
        return f"u8 {name}[]", [str(b) for b in data]

    def choose_view(self, sym):
        """The file whose declaration of the symbol is used: this file first, then the symbol's users."""
        stems = [self.stem] if self.own else []
        for user in sym.get("users", []):
            stem = self.file_of.get(user)
            if stem and stem not in stems:
                stems.append(stem)
        best = None
        for stem in stems:
            view = View.of(stem)
            t = view.decls.externs.get(sym["name"])
            if t is None or t[0] == "unknown" or not view.extern_text(sym["name"]):
                continue
            if stem == self.stem:
                return view
            size = clayout.sizeof(t)
            score = (size is not None and size == sym["size"], size is None, size or 0)
            if best is None or score > best[0]:
                best = (score, view)
        return best[1] if best else None

    def definitions(self, run):
        """[{name, text, view, strings}] for the run's symbols, in address order."""
        out, end = [], run[0]["addr"]
        stop = run[-1]["addr"] + run[-1]["size"]
        for idx, sym in enumerate(run):
            addr, name = sym["addr"], sym["name"]
            if addr < end:
                self.notes.append(f"{name} lies inside the previous definition")
                self.inside.append(sym)
                continue
            if addr > end:
                raise ValueError(f"gap before {name}")
            self.used_strings, self.used_shared = [], []
            view = self.choose_view(sym)
            self.view = view or self.own
            if view is None:
                head, value = self.guess(sym)
                self.notes.append(f"{name} is declared by none of its users: guessed `{head}`")
                out.append({"name": name, "text": f"{head} = {self.render(value)};", "view": None, "strings": self.used_strings, "shared": self.used_shared})
                self.emitted[name] = "[" in head
                end = addr + sym["size"]
                continue
            t = view.decls.externs[name]
            size = clayout.sizeof(t)
            extent = sym["size"]
            if size is None:
                elem = clayout.sizeof(t[1])
                size = extent // elem * elem
                self.notes.append(f"{name}[] has no declared length: {size // elem} elements up to the next symbol")
            if size > extent:
                k = idx + 1
                while k < len(run) and run[k]["addr"] < addr + size:
                    k += 1
                extent = (run[k]["addr"] if k < len(run) else stop) - addr
                if size > extent:
                    raise ValueError(f"{name}: its type ({size:#x} bytes) runs past the end of this file's data")
            data = self.bytes_at(addr, size)
            head = re.sub(r"^extern\s+", "", view.extern_text(name)).rstrip(";").strip()
            value = self.init(t, data, name)
            out.append({"name": name, "text": f"{head} = {self.render(value)};", "view": view, "strings": self.used_strings, "shared": self.used_shared})
            self.emitted[name] = t[0] == "array"
            end = addr + size
            tail = self.bytes_at(end, addr + extent - end)
            if tail and (any(tail) or len(tail) >= 4):
                rest = {"addr": end, "size": len(tail), "name": f"D_{end:08X}"}
                self.used_strings, self.used_shared = [], []
                head, value = self.guess(rest)
                self.notes.append(f"{len(tail)} bytes after {name} belong to no declaration: guessed `{head}`")
                out.append({"name": rest["name"], "text": f"{head} = {self.render(value)};", "view": None, "strings": self.used_strings, "shared": self.used_shared})
            end = addr + extent
        return out

    def borrowed(self, defs):
        """Typedefs, externs and prototypes this file lacks for the definitions: (text block, names)."""
        have_types = set(self.own.types) | set(header_decls()[0]) if self.own else set(header_decls()[0])
        types, externs, protos, defined = [], [], [], {d["name"] for d in defs}

        def need_types(view, text):
            for name in view.closure(text):
                body = view.types[name]
                if name in have_types:
                    known = (self.own.types.get(name) if self.own else None) or dict(types).get(name)
                    if known is not None and norm(known) != norm(body):
                        raise ValueError(f"type {name} of {view.stem} differs from the one this file has")
                    continue
                have_types.add(name)
                types.append((name, body))

        for d in defs:
            if d["view"] is not None and d["view"] is not self.own:
                need_types(d["view"], d["view"].extern_text(d["name"]))
        declared = set(self.own.decls.externs) | self.own.decls.funcs if self.own else set()
        own_text = self.own.text if self.own else ""
        seen = set()
        for i, (name, view) in enumerate(self.refs):
            if name in seen:
                continue
            seen.add(name)
            if name in self.func_names:
                if name in declared and re.search(rf"\b{name}\s*\([^;{{]*\)\s*;", own_text):
                    continue
                m = re.search(rf"^([\w \*]+?\b{name}\s*\([^;{{]*\))\s*\{{", own_text, re.M)
                protos.append(m.group(1) + ";" if m else (f"void {name}();" if name not in declared else None))
                continue
            if name in declared:
                continue
            text = view.extern_text(name)
            need_types(view, text)
            externs.append(text)
        return types, externs, [p for p in protos if p]

    def positions(self, defs):
        """Index of the function each definition goes in front of, so that the string literals of its
        initializer come out where the ROM has them."""
        funcs = [n for n, _ in self.own.funcs] if self.own else []
        if not funcs:
            return [0] * len(defs)
        ro = sorted((x for x in self.snap["ro"]), key=lambda x: x["addr"])
        pos, cur = [], 0
        for d in defs:
            if d["strings"]:
                first = min(d["strings"])
                later = [funcs.index(u) for x in ro if x["addr"] > first for u in x["users"] if u in funcs]
                cur = max(cur, min(later) if later else len(funcs))
            pos.append(cur)
        return pos

    def apply(self, run):
        defs = self.definitions(run)
        done = set()
        for d in defs:
            for value in d["shared"]:
                if value not in done:
                    done.add(value)
                    d["text"] = self.shared[value][1] + "\n\n" + d["text"]
        types, externs, protos = self.borrowed(defs)
        names = {d["name"] for d in defs}
        head = "".join(t + "\n\n" for _, t in types) + "".join(e + "\n" for e in externs) + "".join(p + "\n" for p in protos)
        if self.own is None:
            body = "\n\n".join(d["text"] for d in defs)
            return '#include "game.h"\n\n' + head + ("\n" if externs or protos else "") + body + "\n"
        text = self.own.text
        pos = self.positions(defs)
        funcs = self.own.funcs

        def without_externs(keep):
            out = []
            for line in text.split("\n"):
                m = re.match(r"^extern\b.*?\b(\w+)\s*(\[[^;]*)?(\)\s*\(.*\))?;\s*$", line)
                if not (m and m.group(1) in names and m.group(1) not in keep):
                    out.append(line)
            return "\n".join(out)

        def anchor(src, k):
            if k >= len(funcs):
                return len(src)
            return src.index(funcs[k][1])

        keep, earlier = set(), set()
        for d in defs:
            for other in names - earlier - {d["name"]}:
                if re.search(rf"\b{other}\b", d["text"]):
                    keep.add(other)
            earlier.add(d["name"])
        bare = without_externs(set())
        for d, k in zip(defs, pos):
            if re.search(rf"\b{d['name']}\b", bare[: anchor(bare, k)]):
                keep.add(d["name"])
        text = without_externs(keep)
        for k in sorted(set(pos), reverse=True):
            block = "\n\n".join(d["text"] for d, q in zip(defs, pos) if q == k) + "\n\n"
            if k == min(pos):
                block = head + ("\n" if head else "") + block
            at = anchor(text, k)
            text = text[:at].rstrip("\n") + "\n\n" + block + text[at:]
        for name, _ in self.shared.values():
            text = re.sub(rf"^extern (?:char|u8) {name}\[\];", f"extern const char {name}[];", text, flags=re.M)
        return re.sub(r"\n{3,}", "\n\n", text).rstrip("\n") + "\n"


def rewrite_yaml(stem, start, end):
    path = splat_yaml_path()
    lines = path.read_text(encoding="utf-8").splitlines()
    s_off, e_off = start - VRAM, end - VRAM
    entries = [(i, ENTRY_RE.match(l)) for i, l in enumerate(lines)]
    entries = [(i, int(m.group(2), 16), m.group(3), m.group(4), m.group(1)) for i, m in entries if m]
    for k, (i, off, kind, name, indent) in enumerate(entries):
        nxt = entries[k + 1][1] if k + 1 < len(entries) else None
        if kind == "data" and off <= s_off and (nxt is None or s_off < nxt):
            if nxt is not None and e_off > nxt:
                raise SystemExit(f"data run {s_off:#x}-{e_off:#x} crosses the entry at {nxt:#x}")
            new = [] if off == s_off else [lines[i]]
            new.append(f"{indent}- [{s_off:#x}, .data, {stem}]")
            if nxt is None or e_off < nxt:
                new.append(f"{indent}- [{e_off:#x}, data, data_{e_off:06x}]")
            lines[i : i + 1] = new
            return path, "\n".join(lines) + "\n"
    raise SystemExit(f"no data entry of config/splat.yaml holds {s_off:#x}")


def build_ok():
    subprocess.run(["uv", "run", "tools/configure.py"], cwd=ROOT, capture_output=True)
    out = subprocess.run(["uv", "run", "ninja"], cwd=ROOT, capture_output=True, text=True)
    ok = "OK MAIN.BIN" in out.stdout
    if ok:
        (ROOT / "build" / "good.map").write_bytes((ROOT / "build" / "MAIN.BIN.map").read_bytes())
    return ok, out.stdout + out.stderr


def move(stem, run, dry=False, keep_bad=False):
    View.cache.clear()
    em = Emitter(stem, snapshot())
    try:
        text = em.apply(run)
    except ValueError as err:
        print(f"{stem}: {err}")
        return False
    start, end = run[0]["addr"], run[-1]["addr"] + run[-1]["size"]
    for note in em.notes:
        print(f"  note: {note}")
    if dry:
        print(text)
        return True
    ypath, ytext = rewrite_yaml(stem, start, end)
    spath = ROOT / "config" / "symbols.txt"
    old_s = spath.read_text(encoding="utf-8")
    extra = [f"{x['name']} = 0x{x['addr']:08x};" for x in em.inside if not re.search(rf"^{x['name']} = ", old_s, re.M)]
    if extra:
        title = "// Data symbols inside a larger C definition"
        spath.write_text(old_s.rstrip("\n") + "\n" + ("" if title in old_s else f"\n{title}\n") + "\n".join(extra) + "\n", encoding="utf-8")
    old_c = em.path.read_text(encoding="utf-8") if em.path.is_file() else None
    old_y = ypath.read_text(encoding="utf-8")
    em.path.write_text(text, encoding="utf-8")
    ypath.write_text(ytext, encoding="utf-8")
    ok, log = build_ok()
    if ok:
        print(f"{stem}: {len(run)} symbols {start:08X}-{end:08X} OK")
        return True
    print(f"{stem}: build differs")
    print("\n".join(l for l in log.splitlines() if "error" in l or ".c:" in l or "MISMATCH" in l)[:1500])
    if not keep_bad:
        if old_c is None:
            em.path.unlink()
        else:
            em.path.write_text(old_c, encoding="utf-8")
        ypath.write_text(old_y, encoding="utf-8")
        spath.write_text(old_s, encoding="utf-8")
    return False


def named_like_yaml(runs):
    """Use the names config/splat.yaml already gives to data that is in C (data-only files get renamed)."""
    spans = []
    for line in splat_yaml_path().read_text().splitlines():
        m = ENTRY_RE.match(line)
        if m and m.group(3) in (".data", "data"):
            spans.append((int(m.group(2), 16) + VRAM, m.group(3), m.group(4)))
    spans.sort()
    out = {}
    for stem, run in runs.items():
        for s in run:
            owner = next(((k, n) for a, k, n in reversed(spans) if a <= s["addr"]), None)
            name = owner[1] if owner and owner[0] == ".data" else stem
            out.setdefault(name, []).append(s)
    return out


def moved_files():
    return {m.group(4) for m in map(ENTRY_RE.match, splat_yaml_path().read_text().splitlines()) if m and m.group(3) == ".data"}


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("name", nargs="?")
    ap.add_argument("--plan", action="store_true")
    ap.add_argument("--all", action="store_true")
    ap.add_argument("--dry-run", action="store_true")
    ap.add_argument("--keep", action="store_true", help="leave a failing result in place for inspection")
    ap.add_argument("--undo", action="store_true", help="give the file's data back to the disassembly (file from git HEAD)")
    args = ap.parse_args()
    runs = named_like_yaml(plan(snapshot()))
    done = moved_files()
    if args.plan:
        for stem, run in runs.items():
            flag = "done" if stem in done else ""
            print(f"{stem:18} {run[0]['addr']:08X}-{run[-1]['addr'] + run[-1]['size']:08X} {len(run):3} symbols {flag}")
        return
    if args.all:
        for stem, run in runs.items():
            if stem not in done:
                move(stem, run)
        build_ok()
        return
    if args.undo:
        ypath = splat_yaml_path()
        lines = ypath.read_text(encoding="utf-8").splitlines()
        for i, line in enumerate(lines):
            m = ENTRY_RE.match(line)
            if m and m.group(3) == ".data" and m.group(4) == args.name:
                lines[i] = f"{m.group(1)}- [{m.group(2)}, data, data_{int(m.group(2), 16):06x}]"
        ypath.write_text("\n".join(lines) + "\n", encoding="utf-8")
        path = ROOT / "src" / f"{args.name}.c"
        if not any((m := ENTRY_RE.match(l)) and m.group(3) == "c" and m.group(4) == args.name for l in lines):
            path.unlink(missing_ok=True)
        else:
            subprocess.run(["git", "checkout", "HEAD", "--", str(path)], cwd=ROOT, check=True)
        print("OK" if build_ok()[0] else "build differs")
        return
    if args.name not in runs:
        raise SystemExit(f"{args.name} owns no data in the plan")
    move(args.name, runs[args.name], dry=args.dry_run, keep_bad=args.keep)


if __name__ == "__main__":
    main()
