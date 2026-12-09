"""Score alternative spellings of draft snippets against the target function.

Each variant replaces one exact snippet of the draft with an alternative, compiles it, and reports the
objdiff match %, so you can test many hypotheses in one run instead of editing and re-running by hand.

Inline (one snippet, many alternatives):
    uv run tools/variants.py 0x80019938 --c draft.c --find 'x = a / b;' --alt 'x = a; x /= b;' --alt 'x = (s16)(a / b);'

From a file (many snippets), blocks separated by lines of '====', find/alternatives separated by '----':
    x = a / b;
    ----
    x = a; x /= b;
    ----
    x = (s16)(a / b);
    ====
    for (i = 0; i < 4; i++) {
    ----
    for (i = 3; i >= 0; i--) {

--combine also tries every combination of one alternative per snippet (capped by --max).
--keep-best writes the best-scoring variant to build/match/<func>/variant_best.c.
"""

import argparse
from concurrent.futures import ThreadPoolExecutor
import itertools
import json
import os
from pathlib import Path
import re
import subprocess

from common import BUILD, ROOT, TOOLCHAINS, objdiff_path, require_local
from compile import compile_c
from match import find_function_asm, localize_jump_tables
from split import split


def parse_file(path):
    groups = []
    for block in re.split(r"^====+\s*$", Path(path).read_text(encoding="utf-8"), flags=re.M):
        parts = [p.strip("\n") for p in re.split(r"^----+\s*$", block, flags=re.M)]
        parts = [p for p in parts if p.strip()]
        if len(parts) >= 2:
            groups.append((parts[0], parts[1:]))
    return groups


def score(od, target_o, src, obj, name):
    try:
        compile_c(src, obj, canon=True)
    except subprocess.CalledProcessError:
        return None
    res = subprocess.run([str(od), "diff", "-1", str(target_o), "-2", str(obj), "-o", "-", name], cwd=ROOT, capture_output=True, text=True)
    if res.returncode != 0:
        return None
    sym = next((s for s in json.loads(res.stdout).get("left", {}).get("symbols", []) if s.get("name") == name), None)
    return sym.get("match_percent", 0.0) if sym else 0.0


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("func", help="Function name or hex VRAM")
    ap.add_argument("--c", type=Path, required=True, help="Base C draft")
    ap.add_argument("--find", help="Exact snippet in the draft to replace")
    ap.add_argument("--alt", action="append", default=[], help="Alternative for --find (repeatable)")
    ap.add_argument("--file", type=Path, help="Variants file (see format above)")
    ap.add_argument("--combine", action="store_true", help="Also try combinations across snippets")
    ap.add_argument("--max", type=int, default=200, help="Max variants to compile (default 200)")
    ap.add_argument("-j", "--threads", type=int, default=min(4, os.cpu_count() or 4))
    ap.add_argument("--keep-best", action="store_true", help="Write the best variant to variant_best.c")
    args = ap.parse_args()

    groups = []
    if args.find:
        if not args.alt:
            raise ValueError("--find needs at least one --alt")
        groups.append((args.find, args.alt))
    if args.file:
        groups.extend(parse_file(args.file))
    if not groups:
        raise ValueError("No variants given (use --find/--alt or --file)")

    base = args.c.read_text(encoding="utf-8")
    for find, _ in groups:
        n = base.count(find)
        if n != 1:
            raise ValueError(f"Snippet must occur exactly once in the draft (found {n}): {find[:60]!r}")

    local = require_local()
    folder = split("MAIN.BIN")
    name, _addr, asm_text = find_function_asm(folder, args.func)
    work = BUILD / "match" / name
    vdir = work / "variants"
    vdir.mkdir(parents=True, exist_ok=True)
    target_s, target_o = work / f"{name}.target.s", work / f"{name}.target.o"
    target_s.write_text(localize_jump_tables(folder, asm_text), encoding="utf-8")
    subprocess.run([local["binutils"]["as"], *TOOLCHAINS["as_flags"], "-I", "include", "-o", str(target_o), str(target_s)], cwd=ROOT, check=True)

    jobs = [("base", base)]
    for gi, (find, alts) in enumerate(groups):
        for ai, alt in enumerate(alts):
            jobs.append((f"s{gi + 1}.a{ai + 1}", base.replace(find, alt)))
    if args.combine and len(groups) > 1:
        choices = [[None, *range(len(alts))] for _, alts in groups]
        for combo in itertools.product(*choices):
            if sum(c is not None for c in combo) < 2:
                continue
            text = base
            for (find, alts), c in zip(groups, combo):
                if c is not None:
                    text = text.replace(find, alts[c])
            label = "+".join(f"s{gi + 1}.a{c + 1}" for gi, c in enumerate(combo) if c is not None)
            jobs.append((label, text))
    if len(jobs) > args.max:
        print(f"Capping {len(jobs)} variants to --max {args.max}")
        jobs = jobs[: args.max]

    od = objdiff_path()

    def run(job):
        label, text = job
        src = vdir / f"{label.replace('+', '_')}.c"
        src.write_text(text, encoding="utf-8")
        return label, score(od, target_o, src, src.with_suffix(".o"), name), src

    with ThreadPoolExecutor(max_workers=max(1, args.threads)) as ex:
        results = list(ex.map(run, jobs))

    base_pct = results[0][1]
    print(f"{name}: base {base_pct if base_pct is not None else 'compile error'}%  ({len(results) - 1} variants)")
    for gi, (find, alts) in enumerate(groups):
        print(f"  s{gi + 1}: {find.strip().splitlines()[0][:70]}")
        for ai, alt in enumerate(alts):
            print(f"     a{ai + 1}: {alt.strip().splitlines()[0][:70]}")
    ranked = sorted(results[1:], key=lambda r: -1 if r[1] is None else r[1], reverse=True)
    print(f"\n  {'variant':<28} {'match%':>8} {'delta':>8}")
    for label, pct, _ in ranked:
        if pct is None:
            print(f"  {label:<28} {'ERROR':>8}")
        else:
            delta = pct - (base_pct or 0.0)
            print(f"  {label:<28} {pct:>8.4f} {delta:>+8.4f}{'  MATCH' if pct == 100.0 else ''}")
    best = ranked[0] if ranked else None
    if best and best[1] is not None and args.keep_best and best[1] > (base_pct or 0.0):
        out = work / "variant_best.c"
        out.write_text(best[2].read_text(encoding="utf-8"), encoding="utf-8")
        print(f"\nBest variant {best[0]} ({best[1]:.2f}%) written to {out.relative_to(ROOT)}")


if __name__ == "__main__":
    try:
        main()
    except (OSError, ValueError, subprocess.CalledProcessError) as err:
        raise SystemExit(f"variants failed: {err}")
