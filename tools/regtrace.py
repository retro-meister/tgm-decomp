"""Explain register-allocation mismatches between a C draft and the target function.

Compiles the draft with GCC 2.7.2 RTL dumps plus -ggdb stabs (which do not change codegen), aligns our
instructions against the target, and reports:
  * register substitutions in otherwise-identical code (ours -> target),
  * which C variable / GCC pseudo lives in each register,
  * GCC's global-allocation order and per-pseudo stats (refs, live length, calls crossed, priority),
so you can see *why* a variable won a register and what to change.
"""

import argparse
from collections import Counter, defaultdict
import difflib
import json
from pathlib import Path
import re
import subprocess
import sys

from common import BUILD, ROOT, TOOLCHAINS, compiler_dir, objdiff_path, require_local, target_compiler
from compile import compile_c
from match import find_function_asm
from split import split

REG_NAMES = (
    ["zero", "at", "v0", "v1", "a0", "a1", "a2", "a3"]
    + [f"t{i}" for i in range(8)]
    + [f"s{i}" for i in range(8)]
    + ["t8", "t9", "k0", "k1", "gp", "sp", "s8", "ra"]
)
REG_SET = set(REG_NAMES) | {"fp"}
CALLEE_SAVED = {f"s{i}" for i in range(8)} | {"s8", "fp"}
BRANCH_OPS = re.compile(r"^(b\w*|j|jal|bal)$")
OBJDUMP_LINE = re.compile(r"^\s*([0-9a-f]+):\s+(\S+)\s*(.*)$")
LREG_STAT = re.compile(r"^Register (\d+) used (\d+) times across (\d+) insns(.*)$")
STAB = re.compile(r'^\s*\.stabs\s+"([^":]*):([^"]*)",(\d+),\d+,(\d+),(\S+)')


def regname(n):
    return REG_NAMES[n] if 0 <= n < len(REG_NAMES) else f"r{n}"


def norm(r):
    return "s8" if r == "fp" else r


def floor_log2(n):
    return n.bit_length() - 1 if n > 0 else -1


# ---------- disassembly + alignment ----------

def disasm(objdump, obj, name):
    out = subprocess.run([objdump, "-d", "--no-show-raw-insn", str(obj)], capture_output=True, text=True, check=True).stdout
    insns, cur = [], None
    for line in out.splitlines():
        m = re.match(r"^[0-9a-f]+ <(.+)>:$", line)
        if m:
            cur = m.group(1)
            continue
        if cur != name:
            continue
        m = OBJDUMP_LINE.match(line)
        if not m:
            continue
        off, op, args = int(m.group(1), 16), m.group(2), m.group(3).split("#")[0].strip()
        ops = [o for o in re.split(r"[,()\s]+", args) if o]
        insns.append((off, op, ops))
    return insns


def shape(insn):
    _, op, ops = insn
    toks = []
    for i, o in enumerate(ops):
        if o in REG_SET:
            toks.append("R")
        elif BRANCH_OPS.match(op) and i == len(ops) - 1:
            toks.append("L")
        else:
            toks.append(o)
    return op + " " + ",".join(toks)


def align(ours, target):
    sm = difflib.SequenceMatcher(a=[shape(i) for i in ours], b=[shape(i) for i in target], autojunk=False)
    pairs, hunks = [], []
    for tag, a0, a1, b0, b1 in sm.get_opcodes():
        if tag == "equal":
            pairs.extend(zip(ours[a0:a1], target[b0:b1]))
        else:
            hunks.append((tag, ours[a0:a1], target[b0:b1]))
    return pairs, hunks


# ---------- compiler outputs ----------

def stabs_vars(local, src, func):
    """Return [(name, kind, location, line)] for the function's params/locals from -ggdb stabs."""
    cdir = compiler_dir(target_compiler("MAIN.BIN", local))
    pp = subprocess.run([str(cdir / "cpp"), *TOOLCHAINS["cpp_flags"], str(src)], cwd=ROOT, capture_output=True, check=True).stdout
    asm = subprocess.run(
        [str(cdir / "cc1"), *TOOLCHAINS["compiler_flags"], "-ggdb"], input=pp, cwd=ROOT, capture_output=True, check=True
    ).stdout.decode("utf-8", errors="replace")
    out, inside = [], False
    for line in asm.splitlines():
        m = STAB.match(line)
        if not m:
            continue
        name, desc, typ, lineno, val = m.group(1), m.group(2), int(m.group(3)), int(m.group(4)), m.group(5)
        if desc[:1] in ("F", "f"):
            inside = name == func
            continue
        if not inside or not name:
            continue
        code = desc[:1]
        if typ == 64:  # N_RSYM: register variable / register param
            kind = "param" if code == "P" else "local"
            out.append((name, kind, regname(int(val)), lineno))
        elif typ == 160:  # N_PSYM: stack param home
            out.append((name, "param", f"stack+{val}", lineno))
        elif typ == 128 and not code.isalpha():  # N_LSYM local on stack
            out.append((name, "local", f"stack+{val}", lineno))
    # a param can get both a stack-home and a register stab; keep the register one
    best = {}
    for v in out:
        key = (v[0], v[3])
        if key not in best or best[key][2].startswith("stack"):
            best[key] = v
    return list(best.values())


def parse_rtl(rtl_base):
    lreg = Path(f"{rtl_base}.lreg").read_text(errors="replace")
    greg = Path(f"{rtl_base}.greg").read_text(errors="replace")
    stats = {}
    for line in lreg.splitlines():
        m = LREG_STAT.match(line)
        if m:
            rest = m.group(4)
            calls = re.search(r"crosses (\d+) calls?", rest)
            blk = re.search(r"in block (\d+)", rest)
            stats[int(m.group(1))] = {
                "refs": int(m.group(2)),
                "live": int(m.group(3)),
                "calls": int(calls.group(1)) if calls else 0,
                "block": int(blk.group(1)) if blk else None,
                "pointer": "pointer" in rest,
            }
    uservars = {int(n) for n in re.findall(r"\(reg/v:\w+ (\d+)\)", lreg)}
    order = []
    m = re.search(r";; \d+ regs to allocate:([^\n]*)", greg)
    if m:
        order = [int(x) for x in m.group(1).split()]
    prefs = {int(a): [regname(int(x)) for x in b.split()] for a, b in re.findall(r";; (\d+) preferences:([^\n]*)", greg)}
    disp = {}
    m = re.search(r";; Register dispositions:\n(.*?)\n\n", greg, re.S)
    if m:
        for p, h in re.findall(r"(\d+) in (\d+)", m.group(1)):
            disp[int(p)] = regname(int(h))
    for p, s in stats.items():
        s["prio"] = int(floor_log2(s["refs"]) * s["refs"] / max(s["live"], 1) * 10000)
    return stats, uservars, order, prefs, disp


# ---------- report ----------

def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("func", help="Function name or hex VRAM")
    ap.add_argument("--c", type=Path, required=True, help="C draft to analyse")
    ap.add_argument("--all", action="store_true", help="List every pseudo, not only ones involved in mismatches")
    ap.add_argument("--hunks", type=int, default=6, help="Max structural (non-register) diff hunks to print")
    args = ap.parse_args()

    local = require_local()
    folder = split("MAIN.BIN")
    name, addr, asm_text = find_function_asm(folder, args.func)
    work = BUILD / "match" / name
    work.mkdir(parents=True, exist_ok=True)
    target_s, target_o, base_o = work / f"{name}.target.s", work / f"{name}.target.o", work / f"{name}.base.o"
    target_s.write_text(asm_text, encoding="utf-8")
    subprocess.run([local["binutils"]["as"], *TOOLCHAINS["as_flags"], "-I", "include", "-o", str(target_o), str(target_s)], cwd=ROOT, check=True)
    rtl_base = work / "rtl"
    compile_c(args.c, base_o, dump_rtl=rtl_base)

    od = subprocess.run([str(objdiff_path()), "diff", "-1", str(target_o), "-2", str(base_o), "-o", "-", name], cwd=ROOT, capture_output=True, text=True)
    pct = 0.0
    if od.returncode == 0:
        sym = next((s for s in json.loads(od.stdout).get("left", {}).get("symbols", []) if s.get("name") == name), None)
        pct = sym.get("match_percent", 0.0) if sym else 0.0

    objdump = local["binutils"]["objdump"]
    ours, target = disasm(objdump, base_o, name), disasm(objdump, target_o, name)
    pairs, hunks = align(ours, target)
    subs = Counter()
    where = defaultdict(list)
    def is_frame_save(i):
        return i[1] in ("sw", "lw") and len(i[2]) == 3 and i[2][2] == "sp" and norm(i[2][0]) in CALLEE_SAVED | {"ra"}

    for o, t in pairs:
        if is_frame_save(o) and is_frame_save(t):
            continue
        for a, b in zip(o[2], t[2]):
            if a in REG_SET and b in REG_SET and norm(a) != norm(b):
                subs[(norm(a), norm(b))] += 1
                where[(norm(a), norm(b))].append(t[0])

    vars_ = stabs_vars(local, args.c, name)
    stats, uservars, order, prefs, disp = parse_rtl(rtl_base)
    by_reg = defaultdict(list)
    for v in vars_:
        by_reg[v[2]].append(v)
    pseudos_in = defaultdict(list)
    for p, h in disp.items():
        pseudos_in[h].append(p)
    rank = {p: i for i, p in enumerate(order)}

    def var_label(reg):
        vs = by_reg.get(reg, [])
        return ", ".join(f"{v[0]}" for v in vs) or "-"

    print(f"{name} @ {addr:#010x}: {pct:.2f}%  ours={len(ours)} insns, target={len(target)} insns, "
          f"aligned={len(pairs)}, structural hunks={len(hunks)}")
    if pct == 100.0:
        print("Already matching.")
        return

    print("\n== Register substitutions in aligned code (ours -> target) ==")
    if not subs:
        print("  none: remaining differences are structural (see hunks below)")
    involved = set()
    for (a, b), n in subs.most_common():
        involved.update((a, b))
        first = ", ".join(f"{x:#x}" for x in where[(a, b)][:4])
        print(f"  {a:>4} -> {b:<4} x{n:<3} ours {a} holds: {var_label(a):<24} target-offsets {first}")
    # detect swap cycles
    m = {}
    for (a, b), n in subs.most_common():
        m.setdefault(a, b)
    cycles, seen = [], set()
    for a in m:
        if a in seen:
            continue
        chain, x = [a], m.get(a)
        while x and x not in chain and x in m:
            chain.append(x)
            x = m.get(x)
        if x == a and len(chain) > 1:
            cycles.append(chain)
            seen.update(chain)
    for c in cycles:
        print(f"  swap cycle: {' -> '.join(c + [c[0]])}")

    print("\n== C variables (from -ggdb stabs) ==")
    for v in sorted(vars_, key=lambda v: (v[1] != "param", v[3])):
        mark = " *" if v[2] in involved else ""
        print(f"  {v[1]:<5} {v[0]:<16} line {v[3]:<4} -> {v[2]}{mark}")

    print("\n== GCC pseudos holding mismatched regs (rank = global-alloc order, highest priority first) ==")
    print(f"  {'pseudo':>6} {'hard':>4} {'rank':>4} {'prio':>7} {'refs':>4} {'live':>5} {'calls':>5}  var/notes")
    rows = []
    for p, s in stats.items():
        h = disp.get(p, "-")
        if not args.all and h not in involved:
            continue
        rows.append((rank.get(p, 10**6), p, h, s))
    for r, p, h, s in sorted(rows, key=lambda x: (x[0], -x[3]["prio"])):
        notes = []
        if p in uservars:
            notes.append(var_label(h) if by_reg.get(h) else "uservar")
        else:
            notes.append("temp")
        if p not in rank:
            notes.append("local-alloc" + (f" (block {s['block']})" if s["block"] is not None else ""))
        elif s["block"] is not None:
            notes.append(f"single-block {s['block']}")
        if s["pointer"]:
            notes.append("ptr")
        if p in prefs:
            notes.append("prefers " + "/".join(prefs[p]))
        rk = str(r) if r < 10**6 else "-"
        print(f"  {p:>6} {h:>4} {rk:>4} {s['prio']:>7} {s['refs']:>4} {s['live']:>5} {s['calls']:>5}  {'; '.join(notes)}")

    if hunks:
        print(f"\n== Structural hunks (non-register differences), first {min(args.hunks, len(hunks))} of {len(hunks)} ==")
        for tag, a, b in hunks[: args.hunks]:
            off = f"{b[0][0]:#x}" if b else (f"~ours {a[0][0]:#x}" if a else "?")
            print(f"  [{tag} @ target {off}]")
            for i in a[:6]:
                print(f"    ours   {i[1]} {','.join(i[2])}")
            for i in b[:6]:
                print(f"    target {i[1]} {','.join(i[2])}")

    print("\nHints: GCC 2.7.2 global-alloc ranks pseudos by prio = floor_log2(refs)*refs/live*10000 (ties: lower pseudo")
    print("number, i.e. created earlier, first) and gives each the first free hard reg, honouring copy preferences.")
    print("Pseudos that cross calls can only take callee-saved s0-s8, so their rank largely decides s-reg order.")
    print("To push a variable to a later s-reg: fewer refs / longer live range / introduce it later (or merge it with")
    print("another variable). To pull it earlier: the reverse. Turning a temp into a named variable (or back) and")
    print("reordering statements also changes pseudo numbering and live ranges. 'ours X holds' lists every C")
    print("variable that shares hard reg X, so read it as candidates.")

if __name__ == "__main__":
    try:
        main()
    except (OSError, ValueError, subprocess.CalledProcessError) as err:
        raise SystemExit(f"regtrace failed: {err}")
