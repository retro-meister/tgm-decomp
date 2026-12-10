"""List matched functions that look like siblings of a function: shared callees and shared globals.

Usage: uv run tools/siblings.py <func_name or C file> [-n 5]
A high score with many shared callees usually means the same code was written twice (e.g. two demo modes),
so fixes and spellings from the matched sibling often port directly.
"""
import argparse
import re
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
CALL_RE = re.compile(r"\b(func_[0-9A-F]{8}|sprintf|memcpy|strcpy|memset)\s*\(")
GLOBAL_RE = re.compile(r"\bD_[0-9A-F]{8}\b")


def features(text, own=None):
    calls = set(CALL_RE.findall(text)) - {own}
    return calls, set(GLOBAL_RE.findall(text))


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("func", help="function name (uses nonmatching/<name>/draft.c or build/match/<name>/draft.c) or a C file")
    ap.add_argument("-n", type=int, default=5)
    args = ap.parse_args()
    p = Path(args.func)
    if p.suffix == ".c" and p.exists():
        name, text = p.stem, p.read_text()
    else:
        name = args.func
        for cand in (ROOT / "nonmatching" / name / "draft.c", ROOT / "build" / "match" / name / "draft.c", ROOT / "src" / f"{name}.c"):
            if cand.exists():
                text = cand.read_text()
                break
        else:
            raise SystemExit(f"no source found for {name}")
    calls, globs = features(text, name)
    rows = []
    for src in (ROOT / "src").rglob("*.c"):
        if src.stem == name:
            continue
        c, g = features(src.read_text(), src.stem)
        jc = len(calls & c) / max(1, len(calls | c))
        jg = len(globs & g) / max(1, len(globs | g))
        rows.append((0.6 * jc + 0.4 * jg, src.relative_to(ROOT / "src").with_suffix("").as_posix(), len(calls & c), len(globs & g)))
    rows.sort(reverse=True)
    print(f"{name}: {len(calls)} callees, {len(globs)} globals")
    for score, sib, nc, ng in rows[: args.n]:
        print(f"  {sib:<24} score {score:.2f}  shared callees {nc:>3}  shared globals {ng:>3}")


if __name__ == "__main__":
    main()
