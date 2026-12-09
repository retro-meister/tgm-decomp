#!/usr/bin/env python3
"""Try wrapping each statement (or if/for/while/switch block) of a draft in `do { } while (0)`.

A do-while(0) emits loop notes that act as a scheduling and cse barrier, which has fixed several
near-misses (func_8001B3B8, func_80011550, func_80040EB4). This compiles every single-wrap variant
in parallel and ranks them by objdiff match %.

    uv run tools/dowrap.py 0x8001B3B8 --c draft.c [-j 16] [--top 15] [--keep-best]
"""
import argparse
import os
import re
import subprocess
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

from common import BUILD, TOOLCHAINS, objdiff_path, require_local
from match import find_function_asm, localize_jump_tables
from split import split
from variants import score

STMT = re.compile(r"^(\s+)(?!else\b|case\b|default\b|return\b|break\b|continue\b|\}|\{|#)(\S.*)$")


def block_end(lines, i):
    depth = 0
    for j in range(i, len(lines)):
        depth += lines[j].count("{") - lines[j].count("}")
        if depth <= 0 and j > i or (depth == 0 and lines[j].rstrip().endswith(";")):
            nxt = lines[j + 1].strip() if j + 1 < len(lines) else ""
            if depth == 0 and (nxt.startswith("else") or lines[j].strip().startswith("} else")):
                continue
            if depth == 0:
                return j
    return None


def candidates(text, func):
    lines = text.split("\n")
    start = next(i for i, l in enumerate(lines) if re.match(r"^\S.*\b" + func + r"\s*\(", l) and not l.rstrip().endswith(";"))
    out = []
    for i in range(start + 1, len(lines)):
        if lines[i].startswith("}"):
            break
        m = STMT.match(lines[i])
        if not m:
            continue
        body = m.group(2)
        if re.match(r"^(s8|u8|s16|u16|s32|u32|int|long|char|short|unsigned|signed|void|[A-Z]\w*)\b[\w\s\*]*[;=,\[]", body) and not re.match(r"^\w+\s*(=|\[|->|\.)", body):
            continue  # declaration
        if body.endswith(";") and not re.match(r"^(if|for|while|switch|do)\b", body):
            j = i
        elif body.endswith("{") or re.match(r"^(if|for|while|switch)\b", body):
            j = block_end(lines, i)
            if j is None:
                continue
        else:
            continue
        ind = m.group(1)
        new = lines[:i] + [ind + "do {"] + lines[i:j + 1] + [ind + "} while (0);"] + lines[j + 1:]
        out.append((i + 1, j + 1, body[:60], "\n".join(new)))
    return out


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("func")
    ap.add_argument("--c", type=Path, required=True)
    ap.add_argument("-j", "--threads", type=int, default=os.cpu_count() or 4)
    ap.add_argument("--top", type=int, default=15)
    ap.add_argument("--keep-best", action="store_true")
    args = ap.parse_args()

    local = require_local()
    folder = split("MAIN.BIN")
    name, _addr, asm_text = find_function_asm(folder, args.func)
    work = BUILD / "match" / name
    vdir = work / "dowrap"
    vdir.mkdir(parents=True, exist_ok=True)
    target_s, target_o = work / f"{name}.target.s", work / f"{name}.target.o"
    target_s.write_text(localize_jump_tables(folder, asm_text), encoding="utf-8")
    subprocess.run([local["binutils"]["as"], *TOOLCHAINS["as_flags"], "-I", "include", "-o", str(target_o), str(target_s)], check=True)
    od = objdiff_path()

    base = args.c.read_text(encoding="utf-8")
    jobs = [(0, 0, "base", base)] + candidates(base, name)

    def run(job):
        a, b, label, text = job
        src = vdir / f"w{a}_{b}.c"
        src.write_text(text, encoding="utf-8")
        return a, b, label, score(od, target_o, src, src.with_suffix(".o"), name), src

    with ThreadPoolExecutor(max_workers=args.threads) as ex:
        res = list(ex.map(run, jobs))
    base_pct = res[0][3]
    print(f"{name}: base {base_pct}%  ({len(res) - 1} wraps)")
    ranked = sorted((r for r in res[1:] if r[3] is not None), key=lambda r: -r[3])
    for a, b, label, pct, src in ranked[: args.top]:
        print(f"  {pct:9.4f} {pct - base_pct:+8.4f}  lines {a}-{b}: {label}")
    if args.keep_best and ranked and ranked[0][3] > base_pct:
        (work / "dowrap_best.c").write_text(ranked[0][4].read_text())
        print(f"best -> {work / 'dowrap_best.c'}")


if __name__ == "__main__":
    main()
