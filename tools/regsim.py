"""Replay and perturb GCC 2.7.2's global register allocator (global.c) for one function.

Compiles the draft with the instrumented cc1 (tools/cc1trace/build.sh), reads the ";; RA" lines that
regalloc-trace.patch adds to the greg dump (each allocno's refs, live length, calls crossed, conflicts,
hard-reg conflicts, pruned preferences, class), and re-runs global_alloc's ordering, prune_preferences and
find_reg in Python. It checks the replay against the compiler's own register dispositions, then
searches single perturbations that give the registers you want:

    uv run tools/regsim.py 0x80047EF0 --c build/match/func_80047EF0/draft.c
        replay only: priority order, preferences and each allocno's pick, with C variable names
    uv run tools/regsim.py 0x80047EF0 --c draft.c --want y2=s7 [--want 87=s7 ...] [--keep]
        search: change one allocno's refs/live length (its priority), add or remove one conflict edge,
        or add or remove one preferred hard reg, and list the changes that give every wanted register.
        --keep also requires every other global allocno to keep its register.

Wanted registers are `pseudo=reg` or `var=reg` (C variable from -ggdb stabs; a reg name like s7 or a
number). Local-alloc is not re-run: a perturbation that would change block-local allocation is not
modelled. Translate a hit back to C: more refs = use the variable more often (or in a loop), a shorter
live length = narrow its scope or move its first set later, an extra preference = a copy to/from a value
in that register, a removed conflict = make the two lifetimes not overlap.
"""

import argparse
from dataclasses import dataclass, field, replace
import math
from pathlib import Path
import re
import subprocess
import sys

sys.path.insert(0, str(Path(__file__).resolve().parent))
from common import BUILD, ROOT, TOOLCHAINS, compiler_dir, require_local, target_compiler  # noqa: E402
from match import find_function_asm  # noqa: E402
from regtrace import regname, stabs_vars  # noqa: E402
from split import split  # noqa: E402

TRACE_CC1 = ROOT / ".tools" / "cc1trace" / "cc1"
NREGS = 76
NAMES = {regname(i): i for i in range(32)}
NAMES.update({"fp": 30, "s8": 30})


def parse_set(text):
    return frozenset(int(x) for x in text.split(",") if x) if text else frozenset()


@dataclass
class Allocno:
    reg: int
    rank: int
    refs: int
    live: int
    size: int
    calls: int
    skip: bool
    regs: list
    conf: set
    hard: frozenset
    pref: frozenset
    copy: frozenset
    full: frozenset
    someone: frozenset
    cls: frozenset
    alt: frozenset
    extra: dict = field(default_factory=dict)


def floor_log2(n):
    return int(math.floor(math.log2(n))) if n > 0 else -1


def priority(a):
    return int(floor_log2(a.refs) * a.refs / a.live * 10000 * a.size) if a.live else 0


def parse_greg(text):
    glob = {}
    m = re.search(r"^;; RA-GLOBAL (.*)$", text, re.M)
    if not m:
        raise SystemExit("No ;; RA lines: rebuild the trace compiler with tools/cc1trace/build.sh")
    for k, v in re.findall(r"(\w+):(\S*)", m.group(1)):
        glob[k] = int(v) if k == "caller_saves" else parse_set(v)
    local = {int(r): (int(a), int(b)) for r, a, b in re.findall(r"^;; RA-LOCAL (\d+) refs:(\d+) live:(-?\d+)", text, re.M)}
    allocnos = []
    for line in re.findall(r"^;; RA (\d+ rank.*)$", text, re.M):
        kv = dict(re.findall(r"(\w+):(\S*)", line))
        allocnos.append(Allocno(
            reg=int(line.split()[0]), rank=int(kv["rank"]), refs=int(kv["refs"]), live=int(kv["live"]),
            size=int(kv["size"]), calls=int(kv["calls"]), skip=kv["skip"] == "1",
            regs=[int(x) for x in re.findall(r"\d+", kv["regs"])], conf={int(x) for x in kv["conf"].split(",") if x},
            hard=parse_set(kv["hard"]), pref=parse_set(kv["pref"]), copy=parse_set(kv["copy"]),
            full=parse_set(kv["full"]), someone=parse_set(kv["someone"]), cls=parse_set(kv["class"]), alt=parse_set(kv["alt"]),
        ))
    disp = {}
    m = re.search(r";; Register dispositions:\n(.*?)\n\n", text, re.S)
    if m:
        disp = {int(p): int(h) for p, h in re.findall(r"(\d+) in (\d+)", m.group(1))}
    uservars = {int(n) for n in re.findall(r"\(reg/v:\w+ (\d+)\)", text)}
    return glob, local, allocnos, disp, uservars


def simulate(glob, local_refs, allocnos, trace=False):
    """Return ({pseudo: hardreg or None}, [log lines]) following global_alloc/find_reg."""
    by_reg = {a.reg: a for a in allocnos}
    order = sorted(allocnos, key=lambda a: (-priority(a), a.reg))
    # prune_preferences: regs_someone_prefers from lower-priority conflicting allocnos
    someone = {}
    for i, a in enumerate(order):
        s = set()
        for b in order[i + 1:]:
            if b.reg in a.conf:
                t = set(b.full)
                if b.size <= a.size:
                    t -= a.full
                s |= t
        someone[a.reg] = frozenset(s)
    hard = {a.reg: set(a.hard) for a in allocnos}
    used_so_far = set(glob["used_so_far"])
    lrefs = dict(local_refs)
    result, log = {}, []

    def find_reg(a, cls, accept_cc, losers=frozenset(), retrying=False):
        if accept_cc:
            used1 = set(glob["call_fixed"])
        elif a.calls == 0:
            used1 = set(glob["fixed"])
        else:
            used1 = set(glob["call_used"])
        used1 |= glob["no_global"] | losers
        used1 |= set(range(NREGS)) - cls
        used2 = set(used1)
        used1 |= hard[a.reg]
        best, pass_used = -1, None
        for p in (0, 1):
            used = set(used1) if p == 1 else used1 | (set(range(NREGS)) - used_so_far) | someone[a.reg]
            for r in range(NREGS):
                if r in used or (a.size > 1 and r % 2):
                    continue
                if all(r + k not in used for k in range(a.size)):
                    best, pass_used = r, used
                    break
            if best >= 0:
                break
        why = f"pass {p}" if best >= 0 else "none"
        if best >= 0:
            cp = [r for r in sorted(a.copy) if r not in pass_used]
            pf = [r for r in sorted(a.pref) if r not in pass_used]
            if cp:
                best, why = cp[0], f"copy-pref (pass {p} gave {regname(best)})"
            elif pf:
                best, why = pf[0], f"pref (pass {p} gave {regname(best)})"
        if best < 0 and glob.get("caller_saves") and not accept_cc and a.calls and 4 * a.calls < a.refs:
            r = find_reg(a, cls, True, losers, retrying)
            if r is not None:
                return r
        if best < 0 and not retrying and a.size == 1:
            for r in range(NREGS - 1, -1, -1):
                lr = lrefs.get(r, (0, 1))
                if lr[0] and r not in used2 and lr[0] / lr[1] < a.refs / a.live:
                    best, why = r, "evicts local-alloc"
                    break
        if best < 0:
            return None
        return best, why

    for a in order:
        if a.skip:
            continue
        got = find_reg(a, a.cls, False)
        if got is None and a.alt:
            got = find_reg(a, a.alt, False)
        if got is None:
            result[a.reg] = None
            log.append((a, None, "no reg (spilled to stack)", someone[a.reg]))
            continue
        r, why = got
        result[a.reg] = r
        log.append((a, r, why, someone[a.reg]))
        for k in range(a.size):
            used_so_far.add(r + k)
            lrefs[r + k] = (0, 1)
        for b in a.conf:
            if b in hard:
                hard[b].update(range(r, r + a.size))
    return result, log


def merge(allocnos, regs):
    """One allocno for several pseudos: refs and live lengths add, conflicts and preferences union."""
    by = {a.reg: a for a in allocnos}
    parts = [by[r] for r in regs]
    keep = parts[0]
    m = replace(keep, refs=sum(a.refs for a in parts), live=sum(a.live for a in parts),
                calls=sum(a.calls for a in parts), conf=set().union(*(a.conf for a in parts)) - set(regs),
                hard=frozenset().union(*(a.hard for a in parts)), pref=frozenset().union(*(a.pref for a in parts)),
                copy=frozenset().union(*(a.copy for a in parts)), full=frozenset().union(*(a.full for a in parts)))
    out = []
    for a in allocnos:
        if a.reg in regs[1:]:
            continue
        if a.reg == keep.reg:
            out.append(m)
            continue
        conf = a.conf
        if conf & set(regs[1:]):
            conf = (conf - set(regs[1:])) | {keep.reg}
        out.append(replace(a, conf=conf))
    return out


def fmt_regs(s):
    return ",".join(regname(r) if r < 32 else str(r) for r in sorted(s) if r < 32) or "-"


def perturbations(allocnos, focus):
    """Yield (description, new allocno list)."""
    by = {a.reg: a for a in allocnos}
    for a in allocnos:
        for d in (1, 2, 3, 4, 6, 8, -1, -2, -3):
            if a.refs + d > 0:
                yield f"refs {a.reg} {a.refs}->{a.refs + d}", [replace(x, refs=x.refs + d) if x is a else x for x in allocnos]
        for f in (0.5, 0.67, 0.8, 0.9, 1.1, 1.25, 1.5, 2.0):
            nl = max(1, round(a.live * f))
            if nl != a.live:
                yield f"live {a.reg} {a.live}->{nl}", [replace(x, live=nl) if x is a else x for x in allocnos]
    for p in focus:
        if p not in by:
            continue
        for b in allocnos:
            if b.reg == p:
                continue
            if b.reg in by[p].conf:
                desc = f"drop conflict {p}-{b.reg}"
                yield desc, [replace(x, conf=x.conf - {b.reg if x.reg == p else p}) if x.reg in (p, b.reg) else x for x in allocnos]
            else:
                desc = f"add conflict {p}-{b.reg}"
                yield desc, [replace(x, conf=x.conf | {b.reg if x.reg == p else p}) if x.reg in (p, b.reg) else x for x in allocnos]
    for a in allocnos:
        for r in sorted(a.cls):
            if r >= 32:
                continue
            if r in a.full:
                yield f"drop pref {a.reg}:{regname(r)}", [replace(x, full=x.full - {r}, pref=x.pref - {r}, copy=x.copy - {r}) if x is a else x for x in allocnos]
            else:
                yield f"add pref {a.reg}:{regname(r)}", [replace(x, full=x.full | {r}, pref=x.pref | {r}) if x is a else x for x in allocnos]


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("func")
    ap.add_argument("--c", type=Path, required=True)
    ap.add_argument("--want", action="append", default=[], help="pseudo=reg or var=reg (repeatable)")
    ap.add_argument("--keep", action="store_true", help="other global allocnos must keep their registers")
    ap.add_argument("--top", type=int, default=30)
    ap.add_argument("--merge", action="append", default=[], help="A+B: model pseudos A and B as one variable (repeatable)")
    args = ap.parse_args()
    if not TRACE_CC1.is_file():
        raise SystemExit("Missing .tools/cc1trace/cc1: run tools/cc1trace/build.sh")

    local = require_local()
    name, _addr, _asm = find_function_asm(split("MAIN.BIN"), args.func)
    work = BUILD / "match" / name
    work.mkdir(parents=True, exist_ok=True)
    cdir = compiler_dir(target_compiler("MAIN.BIN", local))
    pp = subprocess.run([str(cdir / "cpp"), *TOOLCHAINS["cpp_flags"], str(args.c)], cwd=ROOT, capture_output=True, check=True).stdout
    base = work / "regsim"
    subprocess.run([str(TRACE_CC1), *TOOLCHAINS["compiler_flags"], "-dl", "-dg", "-dumpbase", str(base)], input=pp, cwd=ROOT,
                   capture_output=True, check=True)
    text = Path(f"{base}.greg").read_text(errors="replace")
    func_text = text.split(f";; Function {name}\n", 1)[-1].split("\n;; Function ", 1)[0]
    glob, local_refs, allocnos, disp, _ = parse_greg(func_text)
    for spec in args.merge:
        allocnos = merge(allocnos, [int(x) for x in spec.split("+")])
    uservars = {int(n) for n in re.findall(r"\(reg/v:\w+ (\d+)\)", Path(f"{base}.lreg").read_text(errors="replace"))}

    names = {}
    for vname, _kind, loc, _line in stabs_vars(local, args.c, name):
        for p in uservars:
            if p in disp and regname(disp[p]) == loc:
                names.setdefault(p, set()).add(vname)
    label = {p: f"{p}({'/'.join(sorted(v))})" if (v := names.get(p)) and len(v) <= 3 else str(p) for p in disp}

    def lab(p):
        return label.get(p, str(p))

    spilled = {int(x) for x in re.findall(r"Spilling reg (\d+)\.", func_text)}
    moved = {int(p): int(h) for p, h in re.findall(r"Register (\d+) now in (\d+)\.", func_text)}
    to_stack = {int(p) for p in re.findall(r"Register (\d+) now on stack", func_text)}

    def after_reload(p, r):
        if r is not None and r in spilled:
            if p in moved:
                return moved[p]
            if p in to_stack:
                return None
        return r

    result, log = simulate(glob, local_refs, allocnos)
    result = {p: after_reload(p, r) for p, r in result.items()}
    log = [(a, r, why if after_reload(a.reg, r) == r else f"{why}, reload spilled {regname(r) if r < 32 else 'r%d' % r}", sm)
           for a, r, why, sm in log]
    log = [(a, after_reload(a.reg, r), why, sm) for a, r, why, sm in log]
    agree = sum(1 for a in allocnos if not a.skip and result.get(a.reg) == disp.get(a.reg))
    total = sum(1 for a in allocnos if not a.skip)
    print(f"{name}: replay agrees with cc1 on {agree}/{total} global allocnos")
    print(f"\n  {'rank':>4} {'pseudo':<22} {'prio':>7} {'refs':>4} {'live':>5} {'calls':>5}  {'got':<5} {'cc1':<5} why; prefs / avoided because a conflicting lower allocno prefers")
    for a, r, why, someone in log:
        actual = disp.get(a.reg)
        mark = "" if r == actual else "  <-- replay differs"
        prefs = fmt_regs(a.full)
        print(f"  {a.rank:>4} {lab(a.reg):<22} {priority(a):>7} {a.refs:>4} {a.live:>5} {a.calls:>5}  "
              f"{regname(r) if r is not None else 'stack':<5} {regname(actual) if actual is not None else 'stack':<5} "
              f"{why}; prefs {prefs} / someone {fmt_regs(someone)}{mark}")

    if not args.want:
        return
    want = {}
    for w in args.want:
        k, v = w.split("=")
        reg = NAMES[v] if v in NAMES else int(v)
        if k.isdigit():
            want[int(k)] = reg
        else:
            ps = [p for p, vs in names.items() if k in vs and any(a.reg == p for a in allocnos)]
            if not ps:
                raise SystemExit(f"No global allocno found for variable {k!r}")
            for p in ps:
                want[p] = reg
    print(f"\nWanted: {', '.join(f'{lab(p)}={regname(r)}' for p, r in want.items())}")
    if all(result.get(p) == r for p, r in want.items()):
        print("  replay already gives these registers")
    hits = []
    for desc, alt in perturbations(allocnos, list(want)):
        res, _ = simulate(glob, local_refs, alt)
        res = {p: after_reload(p, r) for p, r in res.items()}
        if all(res.get(p) == r for p, r in want.items()):
            changed = [p for p in res if p not in want and res.get(p) != result.get(p)]
            if args.keep and changed:
                continue
            hits.append((len(changed), desc, changed, res))
    hits.sort(key=lambda h: h[0])
    print(f"  {len(hits)} single perturbations give them" + (" with every other allocno unchanged" if args.keep else ""))
    for n, desc, changed, res in hits[: args.top]:
        words = re.sub(r"\b(\d{2,})\b", lambda m: lab(int(m.group(1))) if int(m.group(1)) in label else m.group(1), desc)
        side = ", ".join(f"{lab(p)} {regname(result[p]) if result.get(p) is not None else 'stack'}->{regname(res[p]) if res[p] is not None else 'stack'}" for p in changed[:6])
        print(f"   {words:<44} {n} other changes{': ' + side if side else ''}")


if __name__ == "__main__":
    main()
