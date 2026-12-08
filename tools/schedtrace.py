#!/usr/bin/env python3
"""Trace instruction-ORDER mismatches back to the GCC 2.7.2 pass that caused them.

For every instruction that sits in a different place than in the target, this
finds the RTL insn behind it (cc1 -dp), follows that insn through the pass dumps
(cc1 -da) and reports which pass put it where it is:

  source   order already present when RTL was generated (statement/expression order)
  cse/loop/combine   moved before the first scheduling pass
  sched1   first scheduling pass (before register allocation)
  reload   register allocation / reload
  sched2   second scheduling pass (after register allocation)
  dbr      delay-slot filling

For sched1/sched2 it also prints the scheduler's own log for the decision: each
insn's priority (length of the dependency chain that follows it inside the
basic block) and the ready list it was picked from. GCC 2.7.2 schedules each
block BACKWARDS: T-1 is the last slot of the block, and the first insn of the
"now" list is the one placed in that slot.

Usage: uv run tools/schedtrace.py <addr|name> --c build/match/<func>/draft.c
       --moves   also list every insn our own sched1/sched2/dbr displaced
"""
import argparse
from bisect import bisect_right
from collections import defaultdict
import json
from pathlib import Path
import re
import subprocess
import sys

from common import BUILD, ROOT, TOOLCHAINS, compiler_dir, maspsx_script, objdiff_path, require_local, target_compiler
from compile import compile_c
from match import find_function_asm, localize_jump_tables
from regtrace import BRANCH_OPS, REG_SET, align, disasm, norm, shape
from split import split

STAGES = [
    ("rtl", "source"),
    ("jump", "jump"),
    ("cse", "cse"),
    ("loop", "loop"),
    ("cse2", "cse2"),
    ("flow", "flow"),
    ("combine", "combine"),
    ("sched", "sched1"),
    ("lreg", "local-alloc"),
    ("greg", "reload"),
    ("sched2", "sched2"),
    ("jump2", "jump2"),
    ("dbr", "dbr"),
]
INSN_HEAD = re.compile(r"\((insn|jump_insn|call_insn|code_label)(?:/\w)* (\d+) ")
LINE_NOTE = re.compile(r'\(note (\d+) \d+ \d+ \("([^"]*)"\) (\d+)\)')
DEBUG_LINE = re.compile(r"^\s*\.(def|loc|file|bb|eb|begin|bend|stabs|stabn|stabd)\b|^\$?L[MB]\w*:\s*$|^\$Lb\d+:\s*$|^\$Le\d+:\s*$")
DP_NOTE = re.compile(r"^\s*(?!\.)(\S.*?)\s+# (\d+) (\S+)\s*$")
MARK = "__schedtrace_"


def function_section(text, name):
    parts = re.split(r"^;; Function (\S+)\s*$", text, flags=re.M)
    for i in range(1, len(parts) - 1, 2):
        if parts[i] == name:
            return parts[i + 1]
    return ""


def load_stage(base, ext, name):
    path = Path(f"{base}.{ext}")
    if not path.is_file():
        return None
    return function_section(path.read_text(errors="replace"), name)


def stage_order(section):
    """uid -> position, in the order the insns appear in this dump."""
    order, kinds = {}, {}
    for i, m in enumerate(INSN_HEAD.finditer(section)):
        uid = int(m.group(2))
        if uid not in order:
            order[uid] = i
            kinds[uid] = m.group(1)
    return order, kinds


def line_map(section):
    """uid -> C line, from the line notes of the first RTL dump (needs -g)."""
    lines, cur = {}, None
    for m in re.finditer(r'\(note \d+ \d+ \d+ \("[^"]*"\) (\d+)\)|' + INSN_HEAD.pattern, section):
        if m.group(1):
            cur = int(m.group(1))
        elif m.group(3):
            lines[int(m.group(3))] = cur
    return lines


def rtl_text(section, uid, width=96):
    m = re.search(rf"\((?:insn|jump_insn|call_insn)(?:/\w)* {uid} \d+ \d+ ", section)
    if not m:
        return ""
    depth, i = 1, m.end()
    start = i
    while i < len(section) and depth:
        c = section[i]
        depth += c == "("
        depth -= c == ")"
        i += 1
        if depth == 1 and i > start and section[i - 1] == ")":
            break
    body = re.sub(r"\s+", " ", section[start:i]).strip()
    return body if len(body) <= width else body[: width - 3] + "..."


def parse_sched_log(section):
    """Per-insn scheduler facts: block, priority, slot (T) and the ready list it was picked from."""
    info, block, last = {}, None, None
    for line in section.splitlines():
        if not line.startswith(";;"):
            continue
        m = re.search(r"basic block number (\d+) from (\d+) to (\d+)", line)
        if m:
            block = int(m.group(1))
            continue
        m = re.match(r";; insn\[\s*(\d+)\]: priority =\s*(\d+), ref_count =\s*(\d+)", line)
        if m:
            info.setdefault(int(m.group(1)), {}).update(block=block, priority=int(m.group(2)), refs=int(m.group(3)))
            continue
        m = re.match(r";; ready list at T-(\d+):(.*), now(.*)$", line)
        if m:
            t = int(m.group(1))
            cands = [(int(u), p) for u, p in re.findall(r"(\d+) \(([0-9a-f]+)\)", m.group(2))]
            now = [int(x) for x in m.group(3).split()]
            if now:
                d = info.setdefault(now[0], {})
                d.update(slot=t, ready=cands, now=now)
                d.setdefault("block", block)
                last = (t, cands, now[0])
            continue
        m = re.match(r";; insn (\d+) has a greater potential hazard, now(.*)$", line)
        if m and last:
            t, cands, loser = last
            for key in ("slot", "ready", "now"):
                info.get(loser, {}).pop(key, None)
            now = [int(x) for x in m.group(2).split()]
            d = info.setdefault(now[0], {})
            d.update(slot=t, ready=cands, now=now, hazard_over=loser)
            d.setdefault("block", block)
            last = (t, cands, now[0])
            continue
        m = re.match(r";; launching (\d+) before (\d+) with (.*) at T-(\d+)", line)
        if m:
            info.setdefault(int(m.group(1)), {}).update(launched_before=int(m.group(2)), stalls=m.group(3))
    return info


def text_bytes(objcopy, obj, tmp):
    subprocess.run([objcopy, "-O", "binary", "-j", ".text", str(obj), str(tmp)], check=True)
    return tmp.read_bytes()


def trace_compile(local, src, work, name):
    """Compile with -g -dp -da, plant a marker label in front of every RTL insn's
    assembly and return ({offset: uid}, dump base, text bytes)."""
    cdir = compiler_dir(target_compiler("MAIN.BIN", local))
    base = work / "sched"
    pp = subprocess.run([str(cdir / "cpp"), *TOOLCHAINS["cpp_flags"], str(src)], cwd=ROOT, capture_output=True, check=True).stdout
    cc1 = subprocess.run(
        [str(cdir / "cc1"), *TOOLCHAINS["compiler_flags"], "-g", "-dp", "-da", "-dumpbase", str(base)],
        input=pp, cwd=ROOT, capture_output=True,
    )
    if cc1.returncode != 0:
        sys.stderr.write(cc1.stderr.decode("utf-8", errors="replace"))
        raise SystemExit("schedtrace: cc1 failed")
    plain = "\n".join(l for l in cc1.stdout.decode("utf-8", errors="replace").splitlines() if not DEBUG_LINE.match(l)) + "\n"
    mas = subprocess.run([sys.executable, str(maspsx_script()), *TOOLCHAINS["maspsx"]["flags"]], input=plain.encode(), cwd=ROOT, capture_output=True)
    if mas.returncode != 0:
        sys.stderr.write(mas.stderr.decode("utf-8", errors="replace"))
        raise SystemExit("schedtrace: maspsx failed")
    # cc1's own instruction list for this function: (uid, pattern, mnemonic)
    cc1_insns, inside = [], False
    for line in plain.splitlines():
        if re.match(r"^\s*\.ent\s+" + re.escape(name) + r"\b", line):
            inside = True
        elif re.match(r"^\s*\.end\s+" + re.escape(name) + r"\b", line):
            inside = False
        m = DP_NOTE.match(line)
        if m and inside:
            cc1_insns.append((int(m.group(2)), m.group(3), m.group(1).split()[0]))
    index_of = {}
    for i, (uid, _, _) in enumerate(cc1_insns):
        index_of.setdefault(uid, i)
    # maspsx keeps cc1's "# <uid> <pattern>" comments, so the markers go in after it.
    # It drops the comment when it rewrites an instruction (move -> addu ..,$zero); those
    # are recovered from cc1's sequence.
    out, inside, seq, marks, nxt = [], False, 0, [], 0
    for line in mas.stdout.decode("utf-8", errors="replace").splitlines():
        if re.match(r"^\s*\.ent\s+" + re.escape(name) + r"\b", line):
            inside = True
        elif re.match(r"^\s*\.end\s+" + re.escape(name) + r"\b", line):
            inside = False
        m = DP_NOTE.match(line)
        body = line.strip()
        uid = pat = None
        if m and inside and not body.startswith("nop"):
            uid, pat = int(m.group(2)), m.group(3)
            nxt = index_of.get(uid, nxt - 1) + 1
        elif inside and body and "#" not in body and not body.startswith((".", "$", "nop")) and not body.endswith(":") and nxt < len(cc1_insns):
            if cc1_insns[nxt][2] == "move" and "$zero" in body:
                uid, pat = cc1_insns[nxt][0], cc1_insns[nxt][1]
                nxt += 1
        if uid is not None:
            out.append(f"{MARK}{seq}_{uid}:")
            marks.append((uid, pat))
            seq += 1
        out.append(line)
    mas_out = ("\n".join(out) + "\n").encode()
    obj = work / f"{name}.sched.o"
    as_ = subprocess.run(
        [local["binutils"]["as"], *TOOLCHAINS["as_flags"], "-I", "include", "-o", str(obj), "-"], input=mas_out, cwd=ROOT, capture_output=True
    )
    if as_.returncode != 0:
        sys.stderr.write(as_.stderr.decode("utf-8", errors="replace"))
        raise SystemExit("schedtrace: assembling the instrumented output failed")
    syms = subprocess.run([local["binutils"]["objdump"], "-t", str(obj)], capture_output=True, text=True, check=True).stdout
    func_addr, offs = 0, []
    for line in syms.splitlines():
        f = line.split()
        if len(f) < 4:
            continue
        if f[-1] == name:
            func_addr = int(f[0], 16)
        elif f[-1].startswith(MARK):
            _, uid = f[-1][len(MARK):].split("_")
            offs.append((int(f[0], 16), int(uid)))
    offs.sort()
    return offs, func_addr, base, text_bytes(local["binutils"]["objcopy"], obj, work / "sched.text.bin"), dict(marks)


def fmt(insn):
    return f"{insn[1]} {','.join(insn[2])}".strip()


def exact(insn):
    _, op, ops = insn
    if BRANCH_OPS.match(op) and ops:
        ops = ops[:-1] + ["L"]
    return op + " " + ",".join(norm(o) if o in REG_SET else o for o in ops)


def find_moves(ours, target, window):
    """Pair up instructions that exist on both sides but in different places.
    Returns (aligned index pairs, [(ours_idx, target_idx)] moved, unmatched ours, unmatched target)."""
    import difflib

    sm = difflib.SequenceMatcher(a=[shape(i) for i in ours], b=[shape(i) for i in target], autojunk=False)
    aligned, free_o, free_t = [], [], []
    for tag, a0, a1, b0, b1 in sm.get_opcodes():
        if tag == "equal":
            aligned.extend(zip(range(a0, a1), range(b0, b1)))
        else:
            free_o.extend(range(a0, a1))
            free_t.extend(range(b0, b1))
    a_pos = [a for a, _ in aligned]
    b_pos = [b for _, b in aligned]

    def expected_target(oi):
        k = bisect_right(a_pos, oi)
        return b_pos[k - 1] + 1 if k else 0

    moved, used = [], set()
    for key in (exact, shape):
        for oi in list(free_o):
            want = expected_target(oi)
            best = None
            for ti in free_t:
                if ti in used or key(ours[oi]) != key(target[ti]):
                    continue
                d = abs(ti - want)
                if d <= window and (best is None or d < best[0]):
                    best = (d, ti)
            if best:
                used.add(best[1])
                moved.append((oi, best[1]))
                free_o.remove(oi)
        free_t = [t for t in free_t if t not in used]
    return aligned, sorted(moved), free_o, free_t


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("func", help="Function name or hex VRAM")
    ap.add_argument("--c", type=Path, required=True, help="C draft to analyse")
    ap.add_argument("--moves", action="store_true", help="Also list every insn our own sched1/sched2/dbr displaced")
    ap.add_argument("--window", type=int, default=24, help="How far (in instructions) a moved instruction may be from its target slot")
    ap.add_argument("--max", type=int, default=12, help="Max moved instructions to explain")
    args = ap.parse_args()

    local = require_local()
    folder = split("MAIN.BIN")
    name, addr, asm_text = find_function_asm(folder, args.func)
    work = BUILD / "match" / name
    work.mkdir(parents=True, exist_ok=True)
    target_s, target_o, base_o = work / f"{name}.target.s", work / f"{name}.target.o", work / f"{name}.base.o"
    target_s.write_text(localize_jump_tables(folder, asm_text), encoding="utf-8")
    subprocess.run([local["binutils"]["as"], *TOOLCHAINS["as_flags"], "-I", "include", "-o", str(target_o), str(target_s)], cwd=ROOT, check=True)
    compile_c(args.c, base_o, canon=True)

    od = subprocess.run([str(objdiff_path()), "diff", "-1", str(target_o), "-2", str(base_o), "-o", "-", name], cwd=ROOT, capture_output=True, text=True)
    pct = 0.0
    if od.returncode == 0:
        sym = next((s for s in json.loads(od.stdout).get("left", {}).get("symbols", []) if s.get("name") == name), None)
        pct = sym.get("match_percent", 0.0) if sym else 0.0

    objdump = local["binutils"]["objdump"]
    ours, target = disasm(objdump, base_o, name), disasm(objdump, target_o, name)
    offs, func_addr, base, traced_text, patterns = trace_compile(local, args.c, work, name)
    plain_text = text_bytes(local["binutils"]["objcopy"], base_o, work / "base.text.bin")
    mapping_ok = traced_text == plain_text
    our_base = ours[0][0] if ours else 0
    mark_offs = [o - func_addr for o, _ in offs]
    mark_uids = [u for _, u in offs]

    def uid_at(insn):
        off = insn[0] - our_base
        k = bisect_right(mark_offs, off)
        if not k:
            return None
        uid = mark_uids[k - 1]
        end = mark_offs[k] if k < len(mark_offs) else (ours[-1][0] - our_base + 4)
        if uid in slots and off > mark_offs[k - 1] and off == end - 4:
            return slots[uid]
        return uid

    sections = {ext: load_stage(base, ext, name) for ext, _ in STAGES}
    orders = {ext: stage_order(sec)[0] for ext, sec in sections.items() if sec}
    lines = line_map(sections.get("rtl") or "")
    slots = {int(a): int(b) for a, b in re.findall(r"\(sequence\[\s*\((?:jump_insn|call_insn|insn)(?:/\w)* (\d+) .*?\n\s*\((?:insn|jump_insn|call_insn)(?:/\w)* (\d+) ", sections.get("dbr") or "", re.S)}
    for ext, _ in STAGES:
        sec = sections.get(ext)
        if not sec:
            continue
        seq = sorted(orders[ext], key=orders[ext].get)
        nxt = None
        for uid in reversed(seq):
            if lines.get(uid) is None and nxt is not None:
                lines[uid] = nxt
            nxt = lines.get(uid, nxt)
    sched_log = {"sched": parse_sched_log(sections.get("sched") or ""), "sched2": parse_sched_log(sections.get("sched2") or "")}
    src_lines = args.c.read_text(errors="replace").splitlines()

    def src(uid):
        ln = lines.get(uid)
        if not ln or ln > len(src_lines):
            return "line ?"
        return f"line {ln}: {src_lines[ln - 1].strip()[:70]}"

    def trail(u_a, u_b):
        """Order of two insns at every pass where both exist: list of (label, a_before_b)."""
        out = []
        for ext, label in STAGES:
            o = orders.get(ext)
            if o and u_a in o and u_b in o:
                out.append((ext, label, o[u_a] < o[u_b]))
        return out

    def explain_sched(ext, late, early):
        """`late` ended up after `early` in this scheduling pass; say why from the log."""
        log = sched_log[ext]
        a, b = log.get(late, {}), log.get(early, {})
        msgs = []
        if a.get("block") is not None and b.get("block") is not None and a["block"] != b["block"]:
            return [f"different basic blocks ({a['block']} vs {b['block']}): not a scheduler decision"]
        if "priority" in a and "priority" in b:
            msgs.append(f"priority: insn {late} = {a['priority']}, insn {early} = {b['priority']}  (higher = longer chain still to run after it, so it goes earlier)")
        if "slot" in a:
            cands = dict(a.get("ready", []))
            ready = " ".join(f"{u}({p})" for u, p in a.get("ready", []))
            msgs.append(f"insn {late} took slot T-{a['slot']} of block {a.get('block')}; ready list then: {ready}")
            if a.get("hazard_over") is not None:
                msgs.append(f"insn {late} was moved ahead of insn {a['hazard_over']} in the ready list for a 'greater potential hazard': it occupies an R3000 function unit (memory load/store, multiply/divide) longer, so the scheduler places it first regardless of the tie")
            if early in cands:
                if a.get("priority") == b.get("priority"):
                    msgs.append(f"insn {early} was also ready with EQUAL priority: tie broken by original insn order -> swap the source order of the two statements/operands")
                else:
                    msgs.append(f"insn {early} was also ready but lost on priority -> change the length of the dependency chain after one of them")
            else:
                msgs.append(f"insn {early} was NOT ready yet: something placed between them depends on insn {late}, or insn {early} must precede an insn not placed yet (a true dependency, not a tie)")
        elif "launched_before" in a:
            msgs.append(f"insn {late} was launched directly before insn {a['launched_before']} ({a.get('stalls')}): it became ready only once that insn was placed")
        return msgs

    print(f"{name} @ {addr:#010x}: {pct:.2f}%  ours={len(ours)} insns, target={len(target)} insns")
    if not mapping_ok:
        print("WARNING: the instrumented build differs from the normal build; insn mapping below may be off.")
    if pct == 100.0:
        print("Already matching.")
        return

    aligned, moved, free_o, free_t = find_moves(ours, target, args.window)
    print(f"aligned={len(aligned)}  moved={len(moved)}  only-ours={len(free_o)}  only-target={len(free_t)}")
    if not moved:
        print("\nNo instruction is merely in a different place: the remaining differences are not ordering.")
        print("Use tools/regtrace.py (registers/stack) or match.py --sbs (structure).")
    a_by_o = dict(aligned)
    blame_count = defaultdict(int)

    print("\n== Moved instructions (same instruction, different place) ==")
    for oi, ti in moved[: args.max]:
        m_insn, uid = ours[oi], uid_at(ours[oi])
        before = [(o, t) for o, t in aligned if o < oi and t > ti]
        after = [(o, t) for o, t in aligned if o > oi and t < ti]
        crossed = before or after
        direction = "EARLIER" if after else "LATER"
        n = len(crossed)
        print(f"\n  ours+{m_insn[0] - our_base:#05x}  {fmt(m_insn):<28} target has it {n} insn(s) {direction}   [target+{target[ti][0] - target[0][0]:#05x}]")
        print(f"      insn {uid} {{{patterns.get(uid, '?')}}}  {src(uid)}")
        if not crossed:
            print("      (no aligned instruction is crossed: it moves together with unmatched code)")
            continue
        # the nearest crossed instruction that comes from a different RTL insn
        cand = sorted(crossed, key=lambda p: abs(p[0] - oi))
        pick = next((p for p in cand if uid_at(ours[p[0]]) != uid), None)
        if pick is None:
            print("      every crossed instruction belongs to the same RTL insn: this is the order inside one")
            print("      expanded pattern (assembler macro / maspsx), not a compiler ordering decision.")
            blame_count["expansion"] += 1
            continue
        x_insn, x_uid = ours[pick[0]], uid_at(ours[pick[0]])
        print(f"      crosses ours+{x_insn[0] - our_base:#05x}  {fmt(x_insn):<28} insn {x_uid} {{{patterns.get(x_uid, '?')}}}  {src(x_uid)}")
        tr = trail(uid, x_uid)
        if not tr:
            print("      (the two insns never coexist in a dump: one was created late, e.g. by reload)")
            continue
        ours_m_first = tr[-1][2]
        print("      order by pass (M = moved insn, X = crossed insn): " + "  ".join(f"{lab}:{'M<X' if f else 'X<M'}" for _, lab, f in tr))
        flips = [(tr[i][0], tr[i][1]) for i in range(1, len(tr)) if tr[i][2] != tr[i - 1][2]]
        if tr[0][2] == ours_m_first and not flips and tr[0][0] != "rtl":
            verdict = f"created in {tr[0][1]}"
            print(f"      -> one of the two only exists from pass '{tr[0][1]}' on and was emitted in this order.")
            print("         loop: a hoisted or strength-reduced value; reload/sched2: prologue, spill or reload insn.")
            print("         Usually a symptom, not a cause: check frame, saved registers and spills with tools/regtrace.py,")
            print("         or change how the loop variable / hoisted expression is written.")
        elif tr[0][2] == ours_m_first and not flips:
            verdict = "source"
            print("      -> our order comes straight from RTL generation; no pass moved them. The target's source had these")
            print("         two operations in the other order (or a pass moved them there): reorder the statements /")
            print("         operands, or change which value is computed into a temporary first.")
        else:
            last_ext, last_lab = flips[-1] if flips else (tr[0][0], tr[0][1])
            verdict = last_lab
            wanted = "target order" if tr[0][2] != ours_m_first else "our order"
            print(f"      -> they were in {wanted} after RTL generation; pass '{last_lab}' put them in the final (non-target) order.")
            if last_ext in ("sched", "sched2"):
                late, early = (x_uid, uid) if ours_m_first else (uid, x_uid)
                for msg in explain_sched(last_ext, late, early):
                    print(f"         {msg}")
            elif last_ext == "dbr":
                print("         delay-slot filling: one of the two was pulled into (or pushed out of) a branch/call delay slot.")
                print("         Check which insn the target has in the slot; the filler must be the insn right before the")
                print("         branch (or from the branch target / fall-through) and independent of the branch condition.")
            elif last_ext == "greg":
                print("         reload inserted or moved it (spill/reload or a reg-reg copy): see regtrace.py's stack/spill report.")
            if len(flips) > 1:
                print(f"         (order flipped {len(flips)} times: " + ", ".join(l for _, l in flips) + ")")
        blame_count[verdict] += 1
        for ext, lab in (("sched", "sched1"), ("sched2", "sched2")):
            bits = []
            for u, tag in ((uid, "M"), (x_uid, "X")):
                d = sched_log[ext].get(u)
                if d and "priority" in d:
                    bits.append(f"{tag} insn {u} block {d.get('block')} prio {d['priority']}" + (f" slot T-{d['slot']}" if "slot" in d else ""))
            if bits:
                print(f"         {lab}: " + " | ".join(bits))
    if len(moved) > args.max:
        print(f"\n  ... {len(moved) - args.max} more (raise --max)")
    if blame_count:
        print("\n== Summary: which pass is responsible ==")
        for k, v in sorted(blame_count.items(), key=lambda kv: -kv[1]):
            print(f"  {k:<10} {v}")

    if args.moves:
        print("\n== Insns our own passes displaced (relative order changed against the previous dump) ==")
        for prev, cur, label in (("combine", "sched", "sched1"), ("greg", "sched2", "sched2"), ("jump2", "dbr", "dbr")):
            a, b = orders.get(prev), orders.get(cur)
            if not a or not b:
                continue
            common = [u for u in sorted(b, key=b.get) if u in a]
            ranks = [a[u] for u in common]
            # longest increasing subsequence = insns that kept their relative order
            tails, link, idx = [], [None] * len(ranks), []
            for i, r in enumerate(ranks):
                k = bisect_right([ranks[j] for j in idx], r)
                link[i] = idx[k - 1] if k else None
                if k == len(idx):
                    idx.append(i)
                else:
                    idx[k] = i
            keep, i = set(), idx[-1] if idx else None
            while i is not None:
                keep.add(i)
                i = link[i]
            disp = [common[i] for i in range(len(common)) if i not in keep]
            print(f"  {label}: {len(disp)} of {len(common)} insns displaced")
            for u in disp[:40]:
                d = sched_log.get(cur, {}).get(u, {})
                extra = f" block {d.get('block')} prio {d.get('priority')}" if "priority" in d else ""
                print(f"    insn {u:<5}{extra:<20} {src(u)}")
                print(f"        {rtl_text(sections[cur], u)}")


if __name__ == "__main__":
    try:
        main()
    except (OSError, ValueError, subprocess.CalledProcessError) as err:
        raise SystemExit(f"schedtrace failed: {err}")
