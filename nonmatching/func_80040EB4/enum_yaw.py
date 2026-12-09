"""Enumerate spellings of func_80040EB4's inner yaw block and score each one against the target.

Run from the repo root:
    uv run python nonmatching/func_80040EB4/enum_yaw.py --c build/match/func_80040EB4/cur.c -j16

Dimensions: sine variable, how dx<<12 is formed, how c is formed, negation form, position of the sine
division, c store spelling, store order, and a later reuse that keeps the sine variable live.
Each result also records whether our code has the target's double `negu rX,rX` shape.
"""

import argparse
from concurrent.futures import ThreadPoolExecutor
import itertools
import os
from pathlib import Path
import subprocess
import sys
import threading

sys.path.insert(0, str(Path(__file__).resolve().parents[2] / "tools"))
from common import BUILD, ROOT, TOOLCHAINS, objdiff_path, require_local  # noqa: E402
from match import find_function_asm, localize_jump_tables  # noqa: E402
from split import split  # noqa: E402
from variants import score  # noqa: E402

INNER = """        if (flat != 0) {
            len = flat;
            flat = cam->vrx - cam->vpx;
            s = flat << 12;
            flat = cam->vrz - cam->vpz;
            c = (flat << 12) / len;
            s = -s / len;
            *mp = D_80179788;
            mp->m[0][0] = mp->m[2][2] = c;
            mp->m[0][2] = s;
            mp->m[2][0] = -s;
            func_800608DC(&cam->mat, mp);
        }
"""
TAIL = "        cam->ang.vx = func_8006201C(-y, func_8005FE4C(x * x + z * z)) & 0xFFF;\n"
DECL = "    s32 c;\n"

DX = {
    "flat": (["flat = cam->vrx - cam->vpx;", "SV = flat << 12;"], "SV / len", "-SV / len"),
    "flat2": (["flat = cam->vrx - cam->vpx;", "SV = flat;"], "(SV << 12) / len", "-(SV << 12) / len"),
    "direct": (["SV = (cam->vrx - cam->vpx) << 12;"], "SV / len", "-SV / len"),
}
CF = {
    "one": ["flat = cam->vrz - cam->vpz;", "c = (flat << 12) / len;"],
    "two": ["flat = cam->vrz - cam->vpz;", "c = flat << 12;", "c /= len;"],
}


def negs(div, negdiv):
    return {
        "N1": ([f"SV = {div};"], ["SV = -SV;", "mp->m[0][2] = SV;", "SV = -SV;", "mp->m[2][0] = SV;"]),
        "N2": ([f"SV = {div};"], ["mp->m[0][2] = SV = -SV;", "mp->m[2][0] = SV = -SV;"]),
        "N3": ([f"SV = -({div});"], ["mp->m[0][2] = SV;", "SV = -SV;", "mp->m[2][0] = SV;"]),
        "N4": ([f"SV = {negdiv};"], ["mp->m[0][2] = SV;", "mp->m[2][0] = -SV;"]),
        "N5": ([f"SV = {div};"], ["mp->m[0][2] = -SV;", "mp->m[2][0] = SV;"]),
        "N6": ([f"SV = {div};", "SV = -SV;"], ["mp->m[0][2] = SV;", "mp->m[2][0] = -SV;"]),
        "N7": ([f"SV = {div};"], ["mp->m[0][2] = SV = -SV;", "mp->m[2][0] = -SV;"]),
        "N8": ([f"SV = -({div});"], ["mp->m[0][2] = SV;", "mp->m[2][0] = SV = -SV;"]),
        "N9": ([f"SV = {negdiv};"], ["mp->m[0][2] = SV;", "SV = -SV;", "mp->m[2][0] = SV;"]),
    }


CST = {"chain": ["mp->m[0][0] = mp->m[2][2] = c;"], "split": ["mp->m[2][2] = c;", "mp->m[0][0] = c;"]}
TAILS = {
    "none": None,
    "A": "        SV = func_8006201C(-y, func_8005FE4C(x * x + z * z));\n        cam->ang.vx = SV & 0xFFF;\n",
    "B": "        SV = func_8005FE4C(x * x + z * z);\n        cam->ang.vx = func_8006201C(-y, SV) & 0xFFF;\n",
    "C": "        SV = func_8006201C(-y, func_8005FE4C(x * x + z * z)) & 0xFFF;\n        cam->ang.vx = SV;\n",
}


BARRIERS = ["none", "before_stores", "before_negs", "wrap_stores", "wrap_negs", "after_divs"]


def apply_barrier(seq, bar, divs, stores, cs):
    if bar == "none":
        return seq
    if isinstance(bar, tuple):
        out = []
        for k, x in enumerate(seq):
            if k in bar:
                out.append("do { } while (0);")
            out.append(x)
        if len(seq) in bar:
            out.append("do { } while (0);")
        return out
    if bar == "before_stores":
        k = min(seq.index(x) for x in cs + stores)
        return seq[:k] + ["do { } while (0);"] + seq[k:]
    if bar == "before_negs":
        k = seq.index(stores[0])
        return seq[:k] + ["do { } while (0);"] + seq[k:]
    if bar == "wrap_negs":
        k = seq.index(stores[0])
        j = seq.index(stores[-1])
        if seq[k:j + 1] != stores:
            return None
        return seq[:k] + ["do {"] + ["    " + x for x in stores] + ["} while (0);"] + seq[j + 1:]
    if bar == "wrap_stores":
        k = min(seq.index(x) for x in cs + stores)
        j = max(seq.index(x) for x in cs + stores)
        return seq[:k] + ["do {"] + ["    " + x for x in seq[k:j + 1]] + ["} while (0);"] + seq[j + 1:]
    if bar == "after_divs":
        k = max(seq.index(x) for x in divs) + 1
        return seq[:k] + ["do { } while (0);"] + seq[k:]
    return None


def build_seq(sv, dx, cf, ng, pos, cst, order):
    dxs, div, negdiv = DX[dx]
    divs, stores = negs(div, negdiv)[ng]
    pre = ["len = flat;"] + dxs
    body = list(CF[cf])
    copy = ["*mp = D_80179788;"]
    cs = list(CST[cst])
    seq_tail = cs + stores if order == "cfirst" else stores + cs
    if pos == 1:
        return pre + body + divs + copy + seq_tail
    return pre + body + copy + divs + seq_tail


def build(base, sv, dx, cf, ng, pos, cst, order, tail, bar="none"):
    dxs, div, negdiv = DX[dx]
    divs, stores = negs(div, negdiv)[ng]
    pre = ["len = flat;"] + dxs
    body = list(CF[cf])
    copy = ["*mp = D_80179788;"]
    cs = list(CST[cst])
    seq_tail = cs + stores if order == "cfirst" else stores + cs
    if pos == 0:
        seq = pre + divs + body + copy + seq_tail
    elif pos == 1:
        seq = pre + body + divs + copy + seq_tail
    elif pos == 2:
        seq = pre + body + copy + divs + seq_tail
    else:
        if order != "cfirst":
            return None
        seq = pre + body + copy + cs + divs + stores
    if dx == "direct" and pos == 0 and False:
        return None
    seq = apply_barrier(seq, bar, divs, stores, cs)
    if seq is None:
        return None
    lines = ["        if (flat != 0) {"] + ["            " + l.replace("SV", sv) for l in seq]
    lines += ["            func_800608DC(&cam->mat, mp);", "        }"]
    text = base.replace(INNER, "\n".join(lines) + "\n")
    if TAILS[tail]:
        text = text.replace(TAIL, TAILS[tail].replace("SV", sv))
    if sv == "t":
        text = text.replace(DECL, DECL + "    s32 t;\n")
    return text


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--c", type=Path, required=True)
    ap.add_argument("-j", "--threads", type=int, default=os.cpu_count() or 8)
    ap.add_argument("--top", type=int, default=25)
    ap.add_argument("--mode", default="gaps", choices=["gaps", "named"])
    args = ap.parse_args()
    base = args.c.read_text(encoding="utf-8")
    assert base.count(INNER) == 1 and base.count(TAIL) == 1 and base.count(DECL) == 1

    local = require_local()
    folder = split("MAIN.BIN")
    name, _addr, asm_text = find_function_asm(folder, "0x80040EB4")
    work = BUILD / "match" / name
    vdir = work / "enum"
    vdir.mkdir(parents=True, exist_ok=True)
    target_s, target_o = work / f"{name}.target.s", work / f"{name}.target.o"
    target_s.write_text(localize_jump_tables(folder, asm_text), encoding="utf-8")
    subprocess.run([local["binutils"]["as"], *TOOLCHAINS["as_flags"], "-I", "include", "-o", str(target_o), str(target_s)], cwd=ROOT, check=True)
    od = objdiff_path()
    objdump = local["binutils"].get("objdump") or "objdump"

    jobs = []
    if args.mode == "gaps":
        for sv, ng, pos, tail in itertools.product(["s", "t"], ["N1", "N2", "N3", "N8", "N4", "N9"], [1, 2], ["none", "A"]):
            n = len(build_seq(sv, "flat", "one", ng, pos, "chain", "cfirst")) + 1
            for r in range(1, 4):
                for gaps in itertools.combinations(range(3, n), r):
                    text = build(base, sv, "flat", "one", ng, pos, "chain", "cfirst", tail, gaps)
                    if text is not None:
                        jobs.append((f"{sv}-{ng}-{pos}-{tail}-g{'.'.join(map(str, gaps))}", text))
    else:
        for combo in itertools.product(["s", "t"], DX, ["one"], [f"N{i}" for i in range(1, 10)], [1, 2, 3], ["chain"], ["cfirst", "sfirst"], TAILS, BARRIERS[1:]):
            text = build(base, *combo)
            if text is not None:
                jobs.append(("-".join(map(str, combo)), text))
    print(f"{len(jobs)} variants, {args.threads} threads", flush=True)

    done = [0]
    lock = threading.Lock()

    def run(job):
        label, text = job
        src = vdir / f"{label}.c"
        src.write_text(text, encoding="utf-8")
        obj = src.with_suffix(".o")
        pct = score(od, target_o, src, obj, name)
        dbl = False
        if pct is not None:
            dis = subprocess.run([objdump, "-d", "--no-show-raw-insn", str(obj)], capture_output=True, text=True).stdout
            ins = [l.split("\t")[1:] for l in dis.splitlines() if l.count("\t") >= 2]
            for k, it in enumerate(ins):
                if len(it) >= 2 and it[0] == "negu" and len(set(it[1].split(","))) == 1:
                    r = it[1].split(",")[0]
                    win = ins[k + 1 : k + 6]
                    if any(w[0] == "sh" and w[1].startswith(r + ",") for w in win) and any(
                        w[0] == "negu" and w[1] == f"{r},{r}" for w in win
                    ):
                        dbl = True
            obj.unlink(missing_ok=True)
            src.unlink(missing_ok=True)
        with lock:
            done[0] += 1
            if done[0] % 250 == 0:
                print(f"  {done[0]}/{len(jobs)}", flush=True)
        return label, pct, dbl, text

    with ThreadPoolExecutor(max_workers=args.threads) as ex:
        results = list(ex.map(run, jobs))

    ok = [r for r in results if r[1] is not None]
    ok.sort(key=lambda r: r[1], reverse=True)
    print(f"\n{len(ok)} compiled, {len(results) - len(ok)} errors")
    print("\nTop overall (sv-dx-cf-neg-pos-cst-order-tail):")
    for label, pct, dbl, _ in ok[: args.top]:
        print(f"  {pct:7.3f}  {'DBLNEG' if dbl else '      '}  {label}")
    dbls = [r for r in ok if r[2]]
    print(f"\nTop with the double negu shape ({len(dbls)} total):")
    for label, pct, dbl, _ in dbls[: args.top]:
        print(f"  {pct:7.3f}  {label}")
    for tag, lst in (("best", ok), ("best_dblneg", dbls)):
        if lst:
            (work / f"enum_{tag}.c").write_text(lst[0][3], encoding="utf-8")
    if ok and ok[0][1] == 100.0:
        print("\nMATCH found: build/match/func_80040EB4/enum_best.c")


if __name__ == "__main__":
    main()
