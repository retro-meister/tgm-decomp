"""Remove declarations a matched C file does not need: unused externs/prototypes and ones already in include/game.h.

Only whole single-line declarations are removed, so code generation cannot change; re-run ninja to verify the SHA.
    uv run tools/tidy.py [src/func_X.c ...] [--check]
"""

import argparse
from pathlib import Path
import re

from common import ROOT

DECL = re.compile(r"^(?:extern\s+[^;(]*?\b(\w+)\s*(?:\[[^\]]*\])*\s*;|extern\s+[^;]*?\(\s*\*\s*(\w+)\s*(?:\[[^\]]*\])*\s*\)\s*\([^;]*\)\s*;|[\w\s\*]+?\b(\w+)\s*\([^;{]*\)\s*;)\s*$")


def norm(line):
    return re.sub(r"\s+", " ", line.strip())


def tidy(path, header_decls):
    lines = path.read_text(encoding="utf-8").splitlines()
    uses_header = any('#include "game.h"' in l for l in lines)
    out, removed = [], []
    for i, line in enumerate(lines):
        m = DECL.match(line)
        if m and not line.startswith((" ", "\t")):
            name = m.group(1) or m.group(2) or m.group(3)
            rest = "\n".join(lines[:i] + lines[i + 1:])
            if not re.search(rf"\b{re.escape(name)}\b", rest):
                removed.append(name)
                continue
            if uses_header and norm(line) in header_decls:
                removed.append(name)
                continue
        out.append(line)
    text = re.sub(r"\n{3,}", "\n\n", "\n".join(out)).rstrip("\n") + "\n"
    return text, removed


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("files", nargs="*", type=Path)
    ap.add_argument("--check", action="store_true", help="Report only")
    args = ap.parse_args()
    header_decls = set()
    for h in (ROOT / "include").glob("*.h"):
        header_decls |= {norm(l) for l in h.read_text(encoding="utf-8").splitlines() if l.startswith("extern ") or re.match(r"^[\w\s\*]+\(.*\);$", l)}
    files = args.files or sorted((ROOT / "src").rglob("*.c"))
    total = 0
    for f in files:
        text, removed = tidy(f, header_decls)
        if removed:
            total += len(removed)
            print(f"{f.name}: {', '.join(removed)}")
            if not args.check:
                f.write_text(text, encoding="utf-8")
    print(f"{total} declarations {'removable' if args.check else 'removed'}")


if __name__ == "__main__":
    main()
