#!/usr/bin/env python3
"""Define the game's .bss variables in C.

Usage: uv run tools/bss_tu.py [--dry-run]

Every `D_xxxxxxxx` in the .bss range that a C file names gets one definition: the `extern` of the file that
declares the largest view loses its `extern` (an incomplete array gets the length that fits up to the next
symbol), or, when only include/game.h declares it, the first file that uses it gets the definition.
A symbol that falls inside an earlier variable becomes an alias of it (`D_b = D_a + off`).

config/bss-layout.txt then lists the variables in link order with the unknown space between them:

    gap 0x8          space the game's C does not name (SDK variables, alignment, unreferenced variables)
    var D_8012B048   a variable defined in C; its size comes from its type
    alias D_800EE138 D_800E8370 0x5dc8

tools/compile.py puts each uninitialised variable in its own `.bss.<name>` section and tools/configure.py
writes that order into the linker script, so the addresses come from the sizes of the C types: a wrong
type moves everything after it and the build no longer matches. The addresses are read once from
build/split/undefined_syms.txt and config/symbols.txt; after that those files no longer define them.
"""
import argparse
import bisect
import re
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import clayout
from common import ROOT

BSS_START, BSS_END = 0x800E8370, 0x801C5CA8
LAYOUT = ROOT / "config" / "bss-layout.txt"


def addresses():
    addr = {}
    for f in (ROOT / "build/split/undefined_syms.txt", ROOT / "config/symbols.txt"):
        for line in f.read_text(encoding="utf-8").splitlines():
            m = re.match(r"\s*(\w+)\s*=\s*(0x[0-9a-fA-F]+);", line)
            if m and "ignore:true" not in line:
                addr[m.group(1)] = int(m.group(2), 16)
    return {n: a for n, a in addr.items() if BSS_START <= a < BSS_END}


def extern_line(text, name):
    m = re.search(rf"^extern ([^\n;]*\b{name}\b[^\n;]*);[^\n]*$", text, re.M)
    return m


def view(decls, name):
    t = decls.externs.get(name)
    if not t or t[0] == "unknown":
        return None
    size = clayout.sizeof(t)
    elem = clayout.sizeof(t[1]) if t[0] == "array" and t[2] is None else None
    return size, elem


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--dry-run", action="store_true")
    args = ap.parse_args()
    bss = addresses()
    every = sorted(set(bss.values()))
    files = sorted((ROOT / "src").rglob("*.c"))
    order = {}
    for line in (ROOT / "config/splat.yaml").read_text(encoding="utf-8").splitlines():
        m = re.match(r"\s*- \[(0x[0-9a-fA-F]+), c, (\w+)\]", line)
        if m:
            order[m.group(2)] = int(m.group(1), 16)
    files.sort(key=lambda p: order.get(p.stem, 1 << 30))
    header = (ROOT / "include/game.h").read_text(encoding="utf-8")
    texts = {p: p.read_text(encoding="utf-8") for p in files}
    views = {}
    for p in files:
        d = clayout.Decls(p)
        for n in bss:
            if re.search(rf"\b{n}\b", texts[p]):
                try:
                    v = view(d, n)
                except (ValueError, KeyError, TypeError):
                    v = None
                if v:
                    views.setdefault(n, []).append((p, v[0], v[1], bool(extern_line(texts[p], n))))
    layout, end, base = [], BSS_START, None
    done = 0
    for n, a in sorted(bss.items(), key=lambda x: x[1]):
        if n not in views:
            continue
        if a < end:
            layout.append(f"alias {n} {base[0]} {a - base[1]:#x}")
            continue
        nxt = every[bisect.bisect_right(every, a)] if a < every[-1] else BSS_END
        cands = []
        for p, size, elem, local in views[n]:
            if size is None:
                if not elem:
                    continue
                size = (nxt - a) // elem * elem
                if size == 0:
                    continue
            cands.append((size, local, p, elem))
        if not cands:
            print(f"skip {n}: no sized declaration")
            continue
        size = max(c[0] for c in cands)
        best = [c for c in cands if c[0] == size]
        best.sort(key=lambda c: (not c[1], files.index(c[2])))
        _, local, p, elem = best[0]
        text = texts[p]
        m = extern_line(text, n) if local else extern_line(header, n)
        if not m:
            print(f"skip {n}: no extern line")
            continue
        decl = m.group(1)
        if elem and re.search(rf"\b{n}\[\]", decl):
            decl = re.sub(rf"\b{n}\[\]", f"{n}[{size // elem}]", decl, count=1)
        if local:
            text = text[: m.start()] + decl + ";" + text[m.end():]
        else:
            incs = list(re.finditer(r"^#include [^\n]*\n", text, re.M))
            at = incs[-1].end()
            text = text[:at] + decl + ";\n" + text[at:]
        texts[p] = text
        if a > end:
            layout.append(f"gap {a - end:#x}")
        layout.append(f"var {n}")
        end, base = a + size, (n, a)
        done += 1
    if end < BSS_END:
        layout.append(f"gap {BSS_END - end:#x}")
    print(f"{done} variables, {sum(1 for x in layout if x.startswith('alias'))} aliases")
    if args.dry_run:
        print("\n".join(layout[:60]))
        return
    for p, text in texts.items():
        if text != p.read_text(encoding="utf-8"):
            p.write_text(text, encoding="utf-8")
    LAYOUT.write_text("\n".join(layout) + "\n", encoding="utf-8")


if __name__ == "__main__":
    main()
