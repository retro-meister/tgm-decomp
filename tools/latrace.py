#!/usr/bin/env python3
"""Show GCC 2.7.2 local-alloc decisions (per basic block) for a C file.

Uses the instrumented cc1 from tools/cc1trace/build.sh (lalloc-trace.patch).
For every block with local quantities it prints the qty allocation order and,
per qty: its pseudos, birth/death (insn index in block), refs, priority
(QTY_CMP_PRI), suggestion count and the hard register chosen.

Blocks with 2 or 3 qtys are ordered by local-alloc.c's hand-written sort,
which compares qty NUMBERS (birth order) rather than qty_order[] entries;
4+ qtys go through qsort by priority. Use --block N to show one block, and
--rtl to keep the rtl dumps (rtl.lreg maps pseudos to insns).

  uv run tools/latrace.py build/match/func_X/draft.c [--block N] [--grep REG]
"""
import argparse
import os
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))
from compile import TOOLCHAINS, compiler_dir, require_local, target_compiler  # noqa: E402

REGNAMES = ["zero", "at", "v0", "v1", "a0", "a1", "a2", "a3"] + \
    [f"t{i}" for i in range(8)] + [f"s{i}" for i in range(8)] + \
    ["t8", "t9", "k0", "k1", "gp", "sp", "fp", "ra"]


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("c")
    ap.add_argument("--block", type=int, action="append")
    ap.add_argument("--grep", help="only blocks whose qtys contain this pseudo number")
    ap.add_argument("--rtl", help="dump rtl with this basename (e.g. build/x/rtl)")
    args = ap.parse_args()

    cc1 = Path(os.environ["LATRACE_CC1"]) if os.environ.get("LATRACE_CC1") else ROOT / ".tools/cc1trace/cc1"
    if not cc1.exists():
        sys.exit("missing .tools/cc1trace/cc1: run tools/cc1trace/build.sh")
    local = require_local()
    cdir = compiler_dir(target_compiler("MAIN.BIN", local))
    cpp = subprocess.run([str(cdir / "cpp"), *TOOLCHAINS["cpp_flags"], args.c],
                         cwd=ROOT, capture_output=True, check=True)
    flags = list(TOOLCHAINS["compiler_flags"])
    if args.rtl:
        Path(args.rtl).parent.mkdir(parents=True, exist_ok=True)
        flags += ["-da", "-dumpbase", args.rtl]
    env = dict(os.environ, LATRACE="1")
    p = subprocess.run([str(cc1), *flags, "-o", "/dev/null"], input=cpp.stdout,
                       cwd=ROOT, capture_output=True, env=env)
    out = p.stderr.decode(errors="replace")
    if p.returncode:
        sys.exit(out)

    blocks = re.split(r"(?=;; LATRACE block)", out)
    for blk in blocks:
        m = re.match(r";; LATRACE block (\d+)", blk)
        if not m:
            continue
        if args.block and int(m.group(1)) not in args.block:
            continue
        if args.grep and not re.search(rf"regs:[^\n]*\b{args.grep}\b", blk):
            continue
        blk = re.sub(r"phys=(-?\d+)",
                     lambda mm: "phys=" + (REGNAMES[int(mm.group(1))] if 0 <= int(mm.group(1)) < 32 else mm.group(1)),
                     blk)
        sys.stdout.write(blk)


if __name__ == "__main__":
    main()
