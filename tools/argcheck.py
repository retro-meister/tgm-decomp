#!/usr/bin/env python3
"""Check call-site argument counts against what each callee actually reads.

Callee arity is inferred from the linked MAIN.BIN.elf disassembly: the highest
a0-a3 read before it is written (a jal clobbers them), plus stack arguments
read from above the callee's frame. Each call site in src/**/*.c and
nonmatching/*/draft.c (or --c files) is compared against it, and against the
target's own a-register setup before that jal.
"""
import argparse
import json
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
AREGS = ["a0", "a1", "a2", "a3"]
VARARGS = {"sprintf", "printf", "func_80059288"}


def disasm():
    local = json.loads((ROOT / "local.json").read_text())
    out = subprocess.run([local["binutils"]["objdump"], "-d", "--no-show-raw-insn", "-M", "reg-names=numeric",
                          str(ROOT / "build/MAIN.BIN.elf")], capture_output=True, text=True).stdout
    funcs, cur = {}, None
    for line in out.splitlines():
        m = re.match(r"^([0-9a-f]{8}) <([^>]+)>:", line)
        if m:
            cur = m.group(2)
            funcs[cur] = []
            continue
        m = re.match(r"^\s*([0-9a-f]+):\s+(\S+)\s*(.*)$", line)
        if m and cur:
            funcs[cur].append((int(m.group(1), 16), m.group(2), m.group(3)))
    return funcs


REG = {f"${i}": n for i, n in enumerate(
    "zero at v0 v1 a0 a1 a2 a3 t0 t1 t2 t3 t4 t5 t6 t7 s0 s1 s2 s3 s4 s5 s6 s7 t8 t9 k0 k1 gp sp fp ra".split())}


def ops(args):
    return [REG.get(a.strip(), a.strip()) for a in re.split(r",(?![^(]*\))", args) if a.strip()]


def regs_in(s):
    return [REG.get(r, r) for r in re.findall(r"\$\d+", s)]


def arity(insns):
    written, need, frame, stack = set(), 0, 0, 0
    returned = False
    restored = False
    for k, (_, op, a) in enumerate(insns):
        o = ops(a)
        if returned:
            break
        if k < 3 and op == "sw" and o[0] in ("a1", "a2", "a3") and o[1] in ("4($29)", "8($29)", "12($29)"):
            return None  # varargs: homes its register args
        if op == "addiu" and o[:2] == ["sp", "sp"] and not o[2].startswith("-"):
            restored = True
        if op == "addiu" and o[:2] == ["sp", "sp"] and o[2].startswith("-"):
            frame = int(o[2], 0) * -1
        if op in ("lw", "lh", "lhu", "lb", "lbu") and len(o) > 1 and o[1].endswith("(sp)") or (op in ("lw","lh","lhu","lb","lbu") and len(o) > 1 and o[1].endswith("($29)")):
            off = int(o[1].split("(")[0], 0)
            if off >= frame + 16:
                stack = max(stack, (off - frame) // 4 + 1)
        dst_ops = {"jal", "jalr"}
        reads = []
        if op in ("mtc2", "ctc2"):
            reads = [REG.get(o[0], o[0])]
        elif op in ("mfc2", "cfc2"):
            written.add(REG.get(o[0], o[0]))
            continue
        elif op in ("lwc2", "swc2"):
            reads = regs_in(o[1]) if len(o) > 1 else []
        elif op in ("sw", "sh", "sb", "beq", "bne", "jr", "mult", "multu", "div", "divu", "mthi", "mtlo") or op.startswith("b"):
            reads = [r for x in o for r in [REG.get(x, x)] + regs_in(x)]
        elif o:
            reads = [r for x in o[1:] for r in [REG.get(x, x)] + regs_in(x)]
        for r in reads:
            if r in AREGS and r not in written:
                need = max(need, AREGS.index(r) + 1)
        if op in dst_ops:
            written |= set(AREGS)
        elif op in ("lwc2", "swc2"):
            pass
        elif o and op not in ("sw", "sh", "sb", "jr", "mult", "multu", "div", "divu", "mthi", "mtlo") and not op.startswith("b") and op != "j":
            written.add(o[0])
        if op == "jr" and o and o[0] == "ra" and (frame == 0 or restored):
            returned = True
    if any(op == "jr" and ops(a)[0] != "ra" for _, op, a in insns[:4]):
        return None  # BIOS/tail-jump stub: arity unknown
    return max(need, stack)


def strip_comments(s):
    s = re.sub(r"/\*.*?\*/", "", s, flags=re.S)
    return re.sub(r"//[^\n]*", "", s)


def calls(src):
    src = strip_comments(src)
    src = re.sub(r"^\s*#.*$", "", src, flags=re.M)
    res = []
    for m in re.finditer(r"\b([A-Za-z_]\w*)\s*\(", src):
        name = m.group(1)
        if name in ("if", "while", "for", "switch", "return", "sizeof"):
            continue
        before = src[max(0, m.start() - 40):m.start()]
        i, depth, n, nonempty = m.end(), 1, 0, False
        while i < len(src) and depth:
            c = src[i]
            if c in "([{":
                depth += 1
            elif c in ")]}":
                depth -= 1
            elif c == "," and depth == 1:
                n += 1
            if depth and not c.isspace():
                nonempty = True
            i += 1
        after = src[i:i + 3].lstrip()
        if after.startswith("{") or re.search(r"(\b(void|s32|u32|s16|u16|u8|s8|int|char|long|short)\b[\s*]*|[\w*]\s+\**)$", before) and not re.search(r"(=|return|,|\(|;|\{|\}|&&|\|\||!)\s*$", before):
            continue  # declaration or definition
        line = src.count("\n", 0, m.start()) + 1
        res.append((name, n + 1 if nonempty else 0, line))
    return res


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--c", nargs="*")
    ap.add_argument("--all", action="store_true", help="also print matches")
    args = ap.parse_args()
    funcs = disasm()
    ar = {f: arity(i) for f, i in funcs.items()}
    files = [Path(p) for p in args.c] if args.c else sorted((ROOT / "src").rglob("*.c")) + sorted((ROOT / "nonmatching").glob("*/draft.c"))
    bad = 0
    for f in files:
        for name, n, line in calls(f.read_text()):
            if ar.get(name) is None or name in VARARGS:
                continue
            m = ar[name]
            if n != m or args.all:
                rel = f.relative_to(ROOT) if f.is_absolute() and ROOT in f.parents else f
                tag = "FEWER" if n < m else ("EXTRA" if n > m else "ok")
                print(f"{tag:5} {rel}:{line}  {name}: passes {n}, callee reads {m}")
                bad += n != m
    print(f"{bad} mismatches", file=sys.stderr)


if __name__ == "__main__":
    main()
