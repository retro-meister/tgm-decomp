#!/usr/bin/env python3
"""Rename symbols across the project.

    uv run tools/rename.py names.txt [--dry-run]

names.txt has one `old new` pair per line (# starts a comment). Every whole
word `old` is replaced in the C sources, headers, the port, config files and
docs. config/match-log.jsonl keeps the old names: it is history, and the
tools key it by address.

config/symbols.txt must name every renamed address, because splat writes
the hand-written assembly with those names: an entry is renamed in place,
or added with the address from the current link map (build/MAIN.BIN.map),
so run ninja once before renaming. Afterwards run
`uv run tools/configure.py && uv run ninja`: the names change no bytes, so
the checksum proves the rename.
"""
import argparse
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent

PATTERNS = [
    "src/*.c",
    "include/*.h",
    "asm/*.s",
    "config/symbol-offsets.txt",
    "port/src/*.c",
    "port/src/*.h",
    "config/symbols.txt",
    "config/bss-layout.txt",
    "config/splat.yaml",
    "docs/*.md",
    "AGENTS.md",
    "nonmatching/**/*",
]

IDENT = re.compile(r"^[A-Za-z_][A-Za-z0-9_]*$")


def load_names(path):
    names = {}
    for n, line in enumerate(Path(path).read_text(encoding="utf-8").splitlines(), 1):
        line = line.split("#", 1)[0].strip()
        if not line:
            continue
        parts = line.split()
        if len(parts) != 2 or not all(IDENT.match(p) for p in parts):
            sys.exit(f"{path}:{n}: expected `old new`")
        old, new = parts
        if old in names:
            sys.exit(f"{path}:{n}: {old} renamed twice")
        names[old] = new
    news = list(names.values())
    if len(set(news)) != len(news):
        sys.exit("two symbols get the same new name")
    return names


def map_addresses():
    path = ROOT / "build" / "MAIN.BIN.map"
    if not path.is_file():
        sys.exit("build/MAIN.BIN.map is missing: run `uv run ninja` first")
    addrs = {}
    pat = re.compile(r"^\s+0x([0-9a-fA-F]{8,16})\s+([A-Za-z_][A-Za-z0-9_]*)\s*(?:=.*)?$")
    for line in path.read_text(encoding="utf-8", errors="replace").splitlines():
        m = pat.match(line)
        if m:
            addrs.setdefault(m.group(2), int(m.group(1), 16) & 0xFFFFFFFF)
    return addrs


def project_files():
    seen = set()
    for pat in PATTERNS:
        for p in sorted(ROOT.glob(pat)):
            if p.is_file() and p not in seen:
                seen.add(p)
                yield p


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    ap.add_argument("names")
    ap.add_argument("--dry-run", action="store_true")
    args = ap.parse_args()

    names = load_names(args.names)
    files = list(project_files())
    texts = {p: p.read_text(encoding="utf-8") for p in files}

    word = re.compile(r"\b(" + "|".join(map(re.escape, sorted(names, key=len, reverse=True))) + r")\b")
    for new in names.values():
        clash = [p for p, t in texts.items() if re.search(r"\b" + re.escape(new) + r"\b", t)]
        if clash:
            sys.exit(f"{new} is already used in {clash[0].relative_to(ROOT)}")
    unused = [old for old in names if not any(re.search(r"\b" + old + r"\b", t) for t in texts.values())]
    if unused:
        sys.exit("not found anywhere: " + ", ".join(unused))

    sym_path = ROOT / "config" / "symbols.txt"
    sym_text = texts[sym_path]
    listed = set(re.findall(r"^\s*([A-Za-z_][A-Za-z0-9_]*)\s*=", sym_text, re.M))
    missing = [old for old in names if old not in listed]
    added = []
    if missing:
        addrs = map_addresses()
        for old in missing:
            if old in addrs:
                added.append((addrs[old], old))
            else:
                print(f"{old} is not in the link map (file-local), no symbols.txt entry")

    changed = 0
    for p, text in texts.items():
        new_text = word.sub(lambda m: names[m.group(1)], text)
        if p == sym_path and added:
            new_text = new_text.rstrip("\n") + "\n\n// Named symbols (tools/rename.py)\n"
            for addr, old in sorted(added):
                kind = " // type:func" if old.startswith("func_") else ""
                new_text += f"{names[old]} = 0x{addr:08x};{kind}\n"
        if new_text != text:
            changed += 1
            if not args.dry_run:
                p.write_text(new_text, encoding="utf-8")
            print(f"{'would change' if args.dry_run else 'changed'} {p.relative_to(ROOT)}")
    print(f"{len(names)} names, {changed} files, {len(added)} added to config/symbols.txt")


if __name__ == "__main__":
    main()
