import re
import subprocess
import sys
import time
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOTDIR = Path("/Users/retro/repos/tgmj-decomp")
sys.path.insert(0, str(ROOTDIR / "tools"))

from common import BUILD, ROOT, TOOLCHAINS, objdiff_path, require_local
from match import find_function_asm, localize_jump_tables
from split import split
from variants import score

FUNC = "func_80011550"
POOL = "i j k n count piece speed steps y rot saved key bonus col row first hit".split()
MODE = sys.argv[3] if len(sys.argv) > 3 else "case"
THREADS = int(sys.argv[2]) if len(sys.argv) > 2 else 16


def regions(text):
    lines = text.split("\n")
    start = next(i for i, l in enumerate(lines) if l.startswith("void " + FUNC))
    body0 = next(i for i in range(start, len(lines)) if lines[i].strip() == "" and i > start + 3)
    bounds = [body0]
    for i in range(body0, len(lines)):
        if re.match(r"^    (case [^:]+|default):", lines[i]):
            bounds.append(i)
    bounds.append(len(lines) - 1)
    out = []
    for a, b in zip(bounds, bounds[1:]):
        out.append((sum(len(l) + 1 for l in lines[:a]), sum(len(l) + 1 for l in lines[:b])))
    return out


def loop_regions(text):
    lines = text.split("\n")
    offs = [0]
    for l in lines:
        offs.append(offs[-1] + len(l) + 1)
    out = []
    for i, l in enumerate(lines):
        m = re.match(r"^(\s*)for \((\w+) = ", l)
        if not m or not l.rstrip().endswith("{"):
            continue
        ind, v = m.group(1), m.group(2)
        end = next((k for k in range(i + 1, len(lines)) if lines[k] == ind + "}"), None)
        if end is None:
            continue
        rest = text[offs[end + 1]:]
        nxt = re.search(r"\b%s\b" % v, rest)
        if nxt and not re.match(r"\s*=[^=]", rest[nxt.end():nxt.end() + 4]):
            continue
        out.append((offs[i], offs[end + 1]))
    return out


def renameable(seg):
    res = []
    for v in POOL:
        m = re.search(r"\b%s\b" % v, seg)
        if not m:
            continue
        tail = seg[m.end():m.end() + 4]
        if re.match(r"\s*=[^=]", tail):
            res.append(v)
    return res


def used(seg):
    return {v for v in POOL if re.search(r"\b%s\b" % v, seg)}


def rename(seg, mapping):
    toks = {v: "@@%d@@" % i for i, v in enumerate(mapping)}
    for v, t in toks.items():
        seg = re.sub(r"\b%s\b" % v, t, seg)
    for v, t in toks.items():
        seg = seg.replace(t, mapping[v])
    return seg


def candidates(text, reg):
    a, b = reg
    seg = text[a:b]
    ren = renameable(seg)
    use = used(seg)
    out = []
    for v in ren:
        for x in POOL:
            if x == v:
                continue
            if x in use:
                if x not in ren:
                    continue
                mp = {v: x, x: v}
            else:
                if MODE == "loop":
                    nxt = re.search(r"\b%s\b" % x, text[b:])
                    if nxt and not re.match(r"\s*=[^=]", text[b + nxt.end():b + nxt.end() + 4]):
                        continue
                mp = {v: x}
            out.append((f"{v}->{x}", text[:a] + rename(seg, mp) + text[b:]))
    return out


def main():
    draft = Path(sys.argv[1])
    text = draft.read_text()
    local = require_local()
    folder = split("MAIN.BIN")
    name, _addr, asm_text = find_function_asm(folder, FUNC)
    work = BUILD / "match" / name
    bdir = work / "brute"
    bdir.mkdir(parents=True, exist_ok=True)
    target_s, target_o = work / f"{name}.target.s", work / f"{name}.target.o"
    target_s.write_text(localize_jump_tables(folder, asm_text), encoding="utf-8")
    subprocess.run([local["binutils"]["as"], *TOOLCHAINS["as_flags"], "-I", "include", "-o", str(target_o), str(target_s)], cwd=ROOT, check=True)
    od = objdiff_path()
    counter = [0]

    def run(job):
        label, t = job
        counter[0] += 1
        src = bdir / f"c{counter[0] % 64}_{abs(hash(label)) % 100000}.c"
        src.write_text(t)
        s = score(od, target_o, src, src.with_suffix(".o"), name)
        try:
            src.unlink(); src.with_suffix(".o").unlink()
        except OSError:
            pass
        return label, s, t

    best = score(od, target_o, draft, bdir / "base.o", name)
    print(f"base {best}", flush=True)
    improved = True
    sweep = 0
    while improved:
        improved = False
        sweep += 1
        allreg = lambda t: (regions(t) if MODE == "case" else loop_regions(t))
        nreg = len(allreg(text))
        for ri in range(nreg):
            reg = allreg(text)[ri]
            cands = candidates(text, reg)
            if not cands:
                continue
            t0 = time.time()
            with ThreadPoolExecutor(max_workers=THREADS) as ex:
                res = [r for r in ex.map(run, cands) if r[1] is not None]
            if not res:
                continue
            lab, s, t = max(res, key=lambda r: r[1])
            head = text[reg[0]:reg[1]].strip().split("\n")[0][:30]
            print(f"sweep {sweep} region {ri} [{head}] {len(cands)} cands {time.time()-t0:.0f}s best {lab} {s}", flush=True)
            if s > best + 1e-9:
                best = s
                text = t
                improved = True
                (work / "brute_best.c").write_text(text)
                print(f"  ** accepted {lab} -> {best}", flush=True)
    print(f"done best {best}")


if __name__ == "__main__":
    main()
