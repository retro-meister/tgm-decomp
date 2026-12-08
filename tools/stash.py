"""Save a stalled function's best draft and notes into tracked nonmatching/<func>/ so it can be revisited later."""

import argparse
import json
from pathlib import Path
import re
import shutil
import subprocess
import sys

from common import BUILD, ROOT

NONMATCHING = ROOT / "nonmatching"


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("func", help="Function name, e.g. func_80020F30")
    ap.add_argument("--c", type=Path, help="Draft to save (default: build/match/<func>/draft.c)")
    ap.add_argument("--note", help="Blocker summary (default: build/match/<func>/notes.md if present)")
    args = ap.parse_args()

    work = BUILD / "match" / args.func
    src = args.c or work / "draft.c"
    if not src.is_file():
        raise ValueError(f"Draft not found: {src}")
    res = subprocess.run([sys.executable, str(ROOT / "tools" / "match.py"), args.func, "--c", str(src)], cwd=ROOT, capture_output=True, text=True)
    m = re.search(r"^(MATCH|MISMATCH) \S+ ([0-9.]+)%", res.stdout, re.M)
    pct = float(m.group(2)) if m else None

    dst = NONMATCHING / args.func
    dst.mkdir(parents=True, exist_ok=True)
    shutil.copyfile(src, dst / "draft.c")
    for extra in sorted(work.glob("draft_*.c")) + sorted(work.glob("alt_*.c")):
        shutil.copyfile(extra, dst / extra.name)
    notes = args.note
    if notes is None and (work / "notes.md").is_file():
        notes = (work / "notes.md").read_text(encoding="utf-8")
    (dst / "notes.md").write_text(f"# {args.func}\n\nBest: {pct}%\n\n{(notes or 'No notes.').strip()}\n", encoding="utf-8")
    (dst / "status.json").write_text(json.dumps({"name": args.func, "percent": pct}) + "\n", encoding="utf-8")
    print(f"Stashed {args.func} at {pct}% -> {dst.relative_to(ROOT)}")


if __name__ == "__main__":
    try:
        main()
    except (OSError, ValueError) as err:
        raise SystemExit(f"stash failed: {err}")
