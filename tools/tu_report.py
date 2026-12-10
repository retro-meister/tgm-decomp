"""Propose original translation-unit (TU) boundaries for the game code of MAIN.BIN from evidence.

Usage: uv run tools/tu_report.py [--out build/tu-map.md] [--json build/tu_report.json] [--window 8]

How GCC 2.7.2 lays out a TU (checked with our cc1):
  * string literals go to .rodata just before the first function that uses them, and identical literals
    are emitted once per TU;
  * a switch jump table goes to .rodata after its function's strings, behind `.align 3`. The PsyQ linker
    only aligns sections to 4, so every jump table of one TU has the same address modulo 8;
  * file-scope const data and the strings of a pointer table go to .rodata where they are defined;
  * the linker keeps the objects in one order for .text, .rodata and .data.

That gives hard evidence:
  JOIN   a string used by two functions puts both (and everything between) in one TU;
  JOIN   rodata that sits after rodata of a later function (an inversion) puts that range in one TU;
  JOIN   the first part of .bss follows the code order, so it is per-object .bss (file statics): a static
         used by two functions, or sitting after a static of a later function, puts that range in one TU;
  JOIN   an alignment pad before a jump table means the table is not the first rodata of its TU;
  SPLIT  two copies of one string literal belong to two TUs;
  SPLIT  two jump tables with different address modulo 8 belong to two TUs;
  SPLIT  hand-written assembly files.
and soft evidence (same TU likely): .data/.bss symbols used only by a tight run of functions, functions
called only by their neighbours, and data address order. Weak evidence: functions whose callers all sit
within a few windows (--weak).
"""
import argparse
from collections import defaultdict
import json
from pathlib import Path
import re

from common import BASEROM, ROOT
from split import load_splat_config, split

VRAM = 0x80010000
INSN_RE = re.compile(r"/\*\s*[0-9A-Fa-f]+\s+([0-9A-Fa-f]{8})\s+([0-9A-Fa-f]{8})\s*\*/\s*(.+?)\s*$")
DATA_RE = re.compile(r"/\*\s*[0-9A-Fa-f]+\s+([0-9A-Fa-f]{8})(?:\s+[0-9A-Fa-f]+)?\s*\*/\s*(.+?)\s*$")
LO_RE = re.compile(r"%lo\(([A-Za-z_][A-Za-z0-9_]*)(?:\s*([+-])\s*(0x[0-9A-Fa-f]+|\d+))?\)")
JAL_RE = re.compile(r"^(?:jal|j)\s+([A-Za-z_][A-Za-z0-9_]*)\b")
WORD_SYM_RE = re.compile(r"\.word\s+([A-Za-z_][A-Za-z0-9_.]*)")
ADDR_NAME_RE = re.compile(r"^(?:D|jtbl|func)_([0-9A-F]{8})$")
SYM_RE = re.compile(r"^\s*([A-Za-z_][A-Za-z0-9_]*)\s*=\s*(0x[0-9a-fA-F]+)\s*;")


class Layout:
    def __init__(self):
        cfg = load_splat_config()
        main = next(s for s in cfg["segments"] if isinstance(s, dict) and s.get("name") == "main")
        self.subs = [s for s in main["subsegments"] if isinstance(s, list) and len(s) >= 3]
        self.end = next(s[0] for s in cfg["segments"] if isinstance(s, list))
        self.bss_size = main["bss_size"]
        named = {s[2]: s[0] for s in self.subs}
        self.game_text = (VRAM + 0xC4, VRAM + named["sdk"])
        first_ro = min(s[0] for s in self.subs if s[1] in (".rodata", "rodata"))
        self.rodata = (VRAM + first_ro, VRAM + named["rodata_sdk"])
        data0 = min(s[0] for s in self.subs if s[1] in (".data", "data") and s[0] > named["rodata_sdk"])
        self.data = (VRAM + data0, VRAM + min(s[0] for s in self.subs if s[1] == "bin"))
        self.sdk_data = (VRAM + named["data_sdk"], VRAM + self.end)
        self.bss = (VRAM + self.end, VRAM + self.end + self.bss_size)
        self.asm_files = [s[2] for s in self.subs if s[1] == "asm" and s[2] not in ("crt0", "sdk")]
        self.carved = {VRAM + s[0]: s[2] for s in self.subs if s[1] == ".rodata"}

    def region(self, addr):
        for name in ("game_text", "rodata", "data", "sdk_data", "bss"):
            lo, hi = getattr(self, name)
            if lo <= addr < hi:
                return name
        return None


def load_symbols(folder):
    syms = {}
    for path in (folder / "undefined_syms.txt", ROOT / "config" / "symbols.txt"):
        for line in path.read_text(encoding="utf-8", errors="replace").splitlines():
            m = SYM_RE.match(line)
            if m:
                syms[m.group(1)] = int(m.group(2), 16)
    return syms


def parse_text(folder, syms):
    """Every function of the split disassembly: address, size, callees and the addresses it references."""
    funcs = []
    for path in sorted(p for p in (folder / "asm").rglob("*.s") if not {"data", "matchings"} & set(p.relative_to(folder / "asm").parts[:-1])):
        cur = None
        for line in path.read_text(encoding="utf-8").splitlines():
            s = line.strip()
            if s.startswith("glabel "):
                cur = {"name": s.split()[1], "file": path.relative_to(folder / "asm").with_suffix("").as_posix(), "addr": None, "words": [], "calls": [], "refs": []}
            elif s.startswith("endlabel") and cur:
                if cur["addr"] is not None:
                    funcs.append(cur)
                cur = None
            elif cur:
                m = INSN_RE.search(line)
                if not m:
                    continue
                addr, raw, insn = int(m.group(1), 16), m.group(2), m.group(3)
                if cur["addr"] is None:
                    cur["addr"] = addr
                cur["words"].append(int.from_bytes(bytes.fromhex(raw), "little"))
                j = JAL_RE.match(insn)
                if j and not j.group(1).startswith("."):
                    cur["calls"].append(j.group(1))
                for name, sign, off in LO_RE.findall(insn):
                    cur["refs"].append((name, int(off, 0) * (-1 if sign == "-" else 1) if off else 0))
    funcs.sort(key=lambda f: f["addr"])
    for f in funcs:
        syms[f["name"]] = f["addr"]
        f["size"] = len(f["words"]) * 4
    return funcs


def parse_data(folder, syms):
    """Labels of the .rodata/.data disassembly with the symbols their words point at."""
    items = []
    for path in sorted((folder / "asm" / "data").rglob("*.s")):
        cur = None
        for line in path.read_text(encoding="utf-8").splitlines():
            s = line.strip()
            if s.startswith("dlabel "):
                cur = {"name": s.split()[1], "addr": None, "ptrs": [], "file": path.name}
                items.append(cur)
            elif s.startswith("enddlabel"):
                cur = None
            elif cur:
                m = DATA_RE.search(line)
                if not m:
                    continue
                if cur["addr"] is None:
                    cur["addr"] = int(m.group(1), 16)
                w = WORD_SYM_RE.search(m.group(2))
                if w and not w.group(1).startswith("0x"):
                    cur["ptrs"].append(w.group(1))
    items = sorted((i for i in items if i["addr"] is not None), key=lambda i: i["addr"])
    for it in items:
        syms[it["name"]] = it["addr"]
    return items


def sym_addr(syms, name):
    if name in syms:
        return syms[name]
    m = ADDR_NAME_RE.match(name)
    return int(m.group(1), 16) if m else None


def is_text_char(b):
    return b in (9, 10, 13) or 0x20 <= b < 0x7F or b >= 0x80


def split_strings(blob):
    """Split bytes into NUL-terminated strings padded to 4, or return None if it isn't string data.

    The original assembler left stale bytes in some alignment pads after the NUL; an ASCII string keeps
    them as its `pad` (the bytes from the NUL to the next multiple of 4)."""
    out, pos = [], 0
    while pos < len(blob):
        if out and not any(blob[pos:]):
            out.append((pos, len(blob) - pos, None))
            break
        end = blob.find(b"\0", pos)
        if end == pos == 0:
            out.append((0, 4, b""))
            pos = 4
            continue
        if end == pos and pos % 4 == 0 and out:
            out.append((pos, 4, b""))
            pos += 4
            continue
        if end <= pos or not all(is_text_char(b) for b in blob[pos:end]):
            return None
        nxt = (end + 4) & ~3
        if any(blob[end:nxt]) and not all(b == 0 or 0x20 <= b < 0x7F for b in blob[end:nxt]):
            return None
        out.append((pos, nxt - pos, blob[pos:end]))
        pos = nxt
    return out


def show(raw):
    try:
        text = raw.decode("ascii")
    except UnicodeDecodeError:
        text = raw.decode("shift_jis", errors="replace")
    text = text.replace("\n", "\\n").replace("|", "\\|")
    return '"' + (text if len(text) <= 34 else text[:31] + "...") + '"'


def rodata_items(lay, labels, rom):
    """Cut game .rodata into strings, jump tables, alignment pads and other const data."""
    lo, hi = lay.rodata
    starts = [l for l in labels if lo <= l["addr"] < hi]
    out = []
    for i, lab in enumerate(starts):
        end = starts[i + 1]["addr"] if i + 1 < len(starts) else hi
        blob = rom[lab["addr"] - VRAM : end - VRAM]
        base = {"label": lab["name"], "ptrs": lab["ptrs"]}
        if lab["name"].startswith("jtbl_"):
            n = len(blob)
            while n > 4 and not any(blob[n - 4 : n]):
                n -= 4
            out.append({**base, "addr": lab["addr"], "size": n, "kind": "jtbl", "text": f"{n // 4} cases"})
            if n < len(blob):
                out.append({"label": None, "ptrs": [], "addr": lab["addr"] + n, "size": len(blob) - n, "kind": "pad", "text": ""})
            continue
        strs = split_strings(blob)
        if strs is None:
            n = len(blob)
            while n > 4 and not any(blob[n - 4 : n]):
                n -= 4
            out.append({**base, "addr": lab["addr"], "size": n, "kind": "const", "text": f"{n} bytes"})
            if n < len(blob):
                out.append({"label": None, "ptrs": [], "addr": lab["addr"] + n, "size": len(blob) - n, "kind": "pad", "text": ""})
            continue
        for k, (pos, size, raw) in enumerate(strs):
            if raw is None:
                out.append({"label": None, "ptrs": [], "addr": lab["addr"] + pos, "size": size, "kind": "pad", "text": ""})
                continue
            out.append({"label": lab["name"] if k == 0 else None, "ptrs": [], "addr": lab["addr"] + pos, "size": size,
                        "kind": "str", "text": show(raw), "raw": raw,
                        "garbage": blob[pos + len(raw) + 1 : pos + size] if any(blob[pos + len(raw) : pos + size]) else b""})
    return out


def text_padding(f):
    """Zero words after the last `jr $ra` and its delay slot."""
    words = f["words"]
    last = max((i for i, w in enumerate(words) if w == 0x03E00008), default=None)
    if last is None:
        return 0
    tail = words[last + 2 :]
    return len(tail) * 4 if tail and not any(tail) else 0


class Joins:
    def __init__(self, n):
        self.n = n
        self.cover = [[] for _ in range(max(0, n - 1))]

    def add(self, lo, hi, why):
        for gap in range(lo, hi):
            self.cover[gap].append(why)


def analyse(window, weak_factor=3):
    folder = split("MAIN.BIN")
    lay = Layout()
    rom = (BASEROM / "MAIN.BIN").read_bytes()
    syms = load_symbols(folder)
    all_funcs = parse_text(folder, syms)
    labels = parse_data(folder, syms)
    funcs = [f for f in all_funcs if lay.game_text[0] <= f["addr"] < lay.game_text[1]]
    sdk = [f for f in all_funcs if f["addr"] >= lay.game_text[1]]
    index = {f["name"]: i for i, f in enumerate(funcs)}
    n = len(funcs)

    label_addrs = sorted(l["addr"] for l in labels)
    game_refs = defaultdict(set)
    sdk_refs = defaultdict(set)
    for group, table in ((funcs, game_refs), (sdk, sdk_refs)):
        for i, f in enumerate(group):
            for name, off in f["refs"]:
                base = sym_addr(syms, name)
                if base is not None:
                    table[base + off].add(i)
                    table[("sym", base)].add(i)

    ro = rodata_items(lay, labels, rom)

    def users_in(table, lo, hi):
        found = set()
        for a in range(lo, hi):
            if a in table:
                found |= table[a]
        return found

    def words(lo, hi):
        for a in range(lo, hi, 4):
            yield a, int.from_bytes(rom[a - VRAM : a - VRAM + 4], "little")

    def ro_at(addr):
        return next((it for it in ro if it["addr"] <= addr < it["addr"] + it["size"]), None)

    for it in ro:
        it["users"] = users_in(game_refs, it["addr"], it["addr"] + it["size"])
        it["sdk_users"] = len(users_in(sdk_refs, it["addr"], it["addr"] + it["size"]))
        it["via"], it["via_users"], it["flags"] = [], set(), []
    for _ in range(3):
        for it in ro:
            if it["kind"] != "const":
                continue
            for _, v in words(it["addr"], it["addr"] + it["size"]):
                dst = ro_at(v) if lay.rodata[0] <= v < lay.rodata[1] else None
                if dst is not None and dst is not it and not it["users"] <= dst["users"]:
                    dst["users"] |= it["users"]
                    dst["flags"].append(f"owned by table {it['addr']:08X}")
    for it in ro:
        it["users"] = sorted(it["users"])

    hard = Joins(n)
    soft = Joins(n)
    weak = Joins(n)
    splits = defaultdict(list)

    for f in funcs:
        f["pad"] = text_padding(f)
    asm_idx = [i for i, f in enumerate(funcs) if f["file"] in lay.asm_files]
    for i in range(n - 1):
        if funcs[i]["file"] != funcs[i + 1]["file"] and (i in asm_idx or i + 1 in asm_idx):
            splits[i].append("hand-written asm file")

    for k, it in enumerate(ro):
        if it["kind"] == "jtbl" and k >= 2 and ro[k - 1]["kind"] == "pad" and ro[k - 2]["users"] and it["users"]:
            a, b = ro[k - 2]["users"][-1], it["users"][0]
            if a < b:
                hard.add(a, b, f"alignment pad before jump table {it['addr']:08X} of {funcs[b]['name']}")
                it["flags"].append(f"JOIN pad (with {funcs[a]['name']})")

    run_max, run_item = -1, None
    for it in ro:
        if it["kind"] == "pad" or not it["users"]:
            continue
        lo_u, hi_u = it["users"][0], it["users"][-1]
        if hi_u > lo_u:
            hard.add(lo_u, hi_u, f"{it['kind']} {it['addr']:08X} shared by {funcs[lo_u]['name']}..{funcs[hi_u]['name']}")
            it["flags"].append("JOIN shared")
        if lo_u < run_max:
            hard.add(lo_u, run_max, f"rodata {it['addr']:08X} of {funcs[lo_u]['name']} sits after {run_item['addr']:08X} of {funcs[run_max]['name']}")
            it["flags"].append(f"JOIN inversion (after {funcs[run_max]['name']})")
        if hi_u > run_max:
            run_max, run_item = hi_u, it

    def split_between(a, b, why):
        """a, b: rodata items in address order, each with users; the boundary lies between their users."""
        left, right = a["users"][-1], b["users"][0]
        if left < right:
            splits[(left, right)].append(why)
            return True
        return False

    conflicts = []
    seen = {}
    for it in ro:
        if it["kind"] == "str" and it["users"]:
            prev = seen.get(it["raw"])
            if prev is not None:
                why = f"string {it['text']} twice: {prev['addr']:08X} and {it['addr']:08X}"
                it["flags"].append(f"SPLIT duplicate of {prev['addr']:08X}")
                if not split_between(prev, it, why):
                    conflicts.append(why + " but the users overlap")
            seen[it["raw"]] = it
    prev = None
    for it in ro:
        if it["kind"] == "jtbl" and it["users"]:
            it["mod8"] = it["addr"] % 8
            if prev is not None and prev["mod8"] != it["mod8"]:
                why = f"jump tables {prev['addr']:08X} (mod 8 = {prev['mod8']}) and {it['addr']:08X} (mod 8 = {it['mod8']})"
                it["flags"].append("SPLIT mod-8 change")
                if not split_between(prev, it, why):
                    conflicts.append(why + " but the users overlap")
            prev = it

    def symbol_table(region):
        lo, hi = getattr(lay, region)
        rows = []
        addrs = sorted(k[1] for k in set(game_refs) | set(sdk_refs) if isinstance(k, tuple) and lo <= k[1] < hi)
        addrs = sorted(set(addrs) | {a for a in label_addrs if lo <= a < hi})
        for k, a in enumerate(addrs):
            end = addrs[k + 1] if k + 1 < len(addrs) else hi
            rows.append({"addr": a, "size": end - a, "users": sorted(users_in(game_refs, a, end)),
                         "sdk_users": len(users_in(sdk_refs, a, end)),
                         "name": next((nm for nm, ad in syms.items() if ad == a and not nm.startswith("func_")), f"D_{a:08X}")})
        return rows

    names_by_addr = {}
    for nm, ad in syms.items():
        names_by_addr.setdefault(ad, nm)
    data = symbol_table("data")
    bss = symbol_table("bss")
    for r in data:
        r["points"] = []
        for _, v in words(r["addr"], r["addr"] + r["size"]):
            dst = ro_at(v) if lay.rodata[0] <= v < lay.rodata[1] else None
            if dst is not None:
                r["points"].append(dst)
                if names_by_addr.get(r["addr"], r["name"]) not in dst["via"]:
                    dst["via"].append(names_by_addr.get(r["addr"], r["name"]))
                dst["via_users"] |= set(r["users"])
    for region, rows in (("data", data), ("bss", bss)):
        for r in rows:
            r["name"] = names_by_addr.get(r["addr"], r["name"])
            u = r["users"]
            r["static"] = bool(u) and not r["sdk_users"] and u[-1] - u[0] <= window and (len(u) > 1 or region == "data")
            if r["static"] and len(u) > 1:
                soft.add(u[0], u[-1], f".{region} {r['name']} used only by {funcs[u[0]]['name']}..{funcs[u[-1]]['name']}")

    run_max, run_row, static_end = -1, None, lay.bss[1]
    used = [r for r in bss if r["users"]]
    for k, r in enumerate(used):
        ahead = used[k : k + 10]
        if r["users"][0] < run_max - 3 * window and sum(1 for x in ahead if x["users"][0] < run_max - 3 * window) > len(ahead) // 2:
            static_end = r["addr"]
            break
        run_max = max(run_max, r["users"][-1])
    run_max = -1
    for r in bss:
        r["lcomm"] = r["addr"] < static_end
        if not r["lcomm"] or not r["users"]:
            continue
        lo_u, hi_u = r["users"][0], r["users"][-1]
        if hi_u > lo_u:
            hard.add(lo_u, hi_u, f"static .bss {r['name']} shared by {funcs[lo_u]['name']}..{funcs[hi_u]['name']}")
        if lo_u < run_max:
            hard.add(lo_u, run_max, f"static .bss {r['name']} of {funcs[lo_u]['name']} sits after {run_row['name']} of {funcs[run_max]['name']}")
        if hi_u > run_max:
            run_max, run_row = hi_u, r

    for region, rows in (("data", data),):
        cands = [r for r in rows if r["static"]]
        for k, r in enumerate(cands):
            for prev in cands[max(0, k - 12) : k]:
                lo_u, hi_u = r["users"][0], prev["users"][-1]
                if lo_u < hi_u <= lo_u + 3 * window:
                    soft.add(lo_u, hi_u, f".{region} order: {r['name']} of {funcs[lo_u]['name']} sits after {prev['name']} of {funcs[hi_u]['name']}")

    callers = defaultdict(set)
    for i, f in enumerate(funcs):
        for c in f["calls"]:
            if c in index and index[c] != i:
                callers[index[c]].add(i)
    fn_ptr_users = defaultdict(set)
    for lab in labels:
        for p in lab["ptrs"]:
            if p in index:
                fn_ptr_users[index[p]].add(lab["name"])
    for i, f in enumerate(funcs):
        f["callers"] = sorted(callers[i])
        f["addr_taken"] = bool(fn_ptr_users[i]) or bool(game_refs.get(f["addr"])) or bool(sdk_refs.get(f["addr"]))
        if f["callers"] and not f["addr_taken"]:
            lo_c, hi_c = min(f["callers"][0], i), max(f["callers"][-1], i)
            if hi_c - lo_c <= window:
                soft.add(lo_c, hi_c, f"{f['name']} called only by neighbours")
            elif hi_c - lo_c <= weak_factor * window:
                weak.add(lo_c, hi_c, f"{f['name']} called only within {funcs[lo_c]['name']}..{funcs[hi_c]['name']}")

    hard_split_gaps = set()
    for key, why in splits.items():
        if isinstance(key, int):
            hard_split_gaps.add(key)
    range_splits = [(k, w) for k, w in splits.items() if isinstance(k, tuple)]
    for (left, right), why in range_splits:
        if all(hard.cover[g] for g in range(left, right)):
            conflicts.append(f"SPLIT needed between {funcs[left]['name']} and {funcs[right]['name']} but every gap is joined: {why[0]}")

    cut = []
    for g in range(n - 1):
        if g in hard_split_gaps:
            cut.append(True)
        elif hard.cover[g] or soft.cover[g] or weak.cover[g]:
            cut.append(False)
        else:
            cut.append(True)
    for (left, right), why in range_splits:
        if not any(cut[g] for g in range(left, right)):
            free = [g for g in range(left, right) if not hard.cover[g]]
            if free:
                g = min(free, key=lambda g: (len(soft.cover[g]), len(weak.cover[g])))
                cut[g] = True
                splits[g].append("forced by: " + why[0])

    tus, start = [], 0
    for g in range(n - 1):
        if cut[g]:
            tus.append((start, g))
            start = g + 1
    tus.append((start, n - 1))
    tu_of = {}
    for t, (a, b) in enumerate(tus):
        for i in range(a, b + 1):
            tu_of[i] = t

    for it in ro:
        it["tu"] = tu_of[it["users"][0]] if it["users"] else None
    for k, it in enumerate(ro):
        before = next((x["tu"] for x in reversed(ro[:k]) if x["tu"] is not None), None)
        after = next((x["tu"] for x in ro[k + 1 :] if x["tu"] is not None), None)
        via = {tu_of[u] for u in it["via_users"]}
        if it["tu"] is not None:
            it["tu_guess"] = it["tu"]
        elif before == after or after is None:
            it["tu_guess"] = before
        elif before is None:
            it["tu_guess"] = after
        elif len(via) == 1 and before <= min(via) <= after:
            it["tu_guess"] = min(via)
        else:
            it["tu_guess"] = f"{before}-{after}"

    for rows in (data, bss):
        for r in rows:
            owners = {tu_of[u] for u in r["users"]}
            r["tu"] = owners.pop() if len(owners) == 1 and not r["sdk_users"] else None
            r["anchor"] = sorted({str(d["tu_guess"]) for d in r.get("points", []) if d["tu_guess"] is not None})

    return {"static_end": static_end, "lay": lay, "funcs": funcs, "ro": ro, "data": data, "bss": bss, "hard": hard, "soft": soft, "weak": weak,
            "weak_factor": weak_factor, "splits": splits, "conflicts": conflicts, "tus": tus, "tu_of": tu_of, "cut": cut, "window": window}


def tu_name(funcs, a, b):
    return funcs[a]["name"] if a == b else f"{funcs[a]['name']}..{funcs[b]['name']}"


def confidence(res, t):
    a, b = res["tus"][t]
    hard, soft = res["hard"], res["soft"]
    if a == b:
        return "single"
    if all(hard.cover[g] for g in range(a, b)):
        return "hard"
    if all(hard.cover[g] or soft.cover[g] for g in range(a, b)):
        return "hard+soft" if any(hard.cover[g] for g in range(a, b)) else "soft"
    return "weak"


def render(res):
    funcs, ro, tus, lay = res["funcs"], res["ro"], res["tus"], res["lay"]
    hard, soft, splits = res["hard"], res["soft"], res["splits"]
    out = []
    w = out.append
    multi = [t for t, (a, b) in enumerate(tus) if b > a]
    w("# Proposed translation units for MAIN.BIN game code")
    w("")
    w("Generated by `uv run tools/tu_report.py`. Do not edit by hand.")
    w("")
    w(f"- {len(funcs)} game functions in {lay.game_text[0]:08X}-{lay.game_text[1]:08X} are grouped into **{len(tus)} proposed TUs**: "
      f"{len(multi)} with more than one function ({sum(tus[t][1] - tus[t][0] + 1 for t in multi)} functions) and {len(tus) - len(multi)} single functions.")
    w("- **hard** = every gap inside the TU is joined by rodata or static-.bss evidence (shared item, order inversion, or alignment pad). "
      "**hard+soft** / **soft** = some gaps are joined only by file-static .data candidates, common globals used by one tight run, "
      "or functions called only by close neighbours. **weak** = some gaps are joined only by functions whose callers all sit within {res['weak_factor']} windows. **single** = nothing ties the function to a neighbour, "
      "so it is listed alone; a run of singles may still be one file.")
    w(f"- Soft evidence uses a window of {res['window']} functions.")
    forced = sum(1 for v in splits.values() for x in v if x.startswith("forced by"))
    w(f"- {sum(1 for k in splits if isinstance(k, tuple))} proven splits; {forced} of them had to cut through soft or weak joins (`forced by`), "
      f"and {len(res['conflicts'])} contradict hard joins.")
    w("- A boundary marked `SPLIT` is proven (duplicate string, jump-table alignment change, or asm file). Other boundaries only lack join evidence.")
    w("")
    if res["conflicts"]:
        w("## Conflicts")
        w("")
        for c in res["conflicts"]:
            w(f"- {c}")
        w("")
    w("## TU map")
    w("")
    w("`file now` names the source file when the functions are already merged or hand-written asm.")
    w("")
    w("| # | functions | n | file now | text | .rodata | static .data | static .bss | confidence | boundary after |")
    w("|---|---|---|---|---|---|---|---|---|---|")
    for t, (a, b) in enumerate(tus):
        mine = [it for it in ro if it["tu"] == t]
        rng = f"{mine[0]['addr']:08X}-{mine[-1]['addr'] + mine[-1]['size']:08X}" if mine else ""
        nd = sum(1 for r in res["data"] if r["tu"] == t)
        nb = sum(1 for r in res["bss"] if r["tu"] == t)
        why = "; ".join(x for x in splits.get(b, [])[:1]) if b < len(funcs) - 1 else "end"
        why = ("SPLIT: " + why) if why and why != "end" else (why or "no join evidence")
        files = sorted({funcs[i]["file"] for i in range(a, b + 1) if funcs[i]["file"] != funcs[i]["name"]})
        w(f"| {t} | {tu_name(funcs, a, b)} | {b - a + 1} | {', '.join(files)} | {funcs[a]['addr']:08X}-{funcs[b]['addr'] + funcs[b]['size']:08X} | {rng} | {nd or ''} | {nb or ''} | {confidence(res, t)} | {why} |")
    w("")
    w("## Proven splits located only to a range")
    w("")
    for key, why in sorted((k, v) for k, v in splits.items() if isinstance(k, tuple)):
        left, right = key
        w(f"- between {funcs[left]['name']} and {funcs[right]['name']} (TU {res['tu_of'][left]} / TU {res['tu_of'][right]}): {why[0]}")
    w("")
    w("## Game .rodata in address order")
    w("")
    w("`users` are the functions whose code references the item; `via` is a .data pointer table that points at it.")
    w("")
    w("| address | size | kind | content | users | TU | evidence |")
    w("|---|---|---|---|---|---|---|")
    for it in ro:
        users = ", ".join(funcs[u]["name"] for u in it["users"][:4]) + (f" +{len(it['users']) - 4}" if len(it["users"]) > 4 else "")
        if it["via"]:
            users += (" " if users else "") + "via " + ", ".join(it["via"][:2])
        if it["sdk_users"]:
            users += f" (+{it['sdk_users']} sdk)"
        tu = it["tu"] if it["tu"] is not None else (f"({it['tu_guess']})" if it["tu_guess"] is not None else "")
        if not it["users"] and it["via_users"]:
            vu = sorted(it["via_users"])
            users += " used by " + ", ".join(funcs[u]["name"] for u in vu[:3]) + (f" +{len(vu) - 3}" if len(vu) > 3 else "")
        w(f"| {it['addr']:08X} | {it['size']:#x} | {it['kind']} | {it['text']} | {users} | {tu} | {'; '.join(it['flags'])} |")
    w("")
    for region in ("data", "bss"):
        rows = res[region]
        w(f"## Game .{region} in address order")
        w("")
        w(f"`TU` is set when every user is in one proposed TU and the SDK does not use the symbol (a file-static candidate): "
          f"{sum(1 for r in rows if r['tu'] is not None)} of {len(rows)} symbols. `spread` is the range of TUs of the users otherwise. "
          f"`rodata` is the TU whose .rodata holds the strings a pointer table points at; it fixes where the table is defined. "
          f"`order` flags a candidate that sits after a candidate of a later TU.")
        w("")
        if region == "bss":
            w(f"Symbols below {res['static_end']:08X} are laid out in TU order, so they are per-object `.bss` (file statics, `.lcomm`): "
              f"a symbol there used by two functions, or sitting after a symbol of a later function, is hard evidence. "
              f"From {res['static_end']:08X} on the order is unrelated to the code order (linker-placed commons, i.e. non-static globals).")
            w("")
        w("| address | symbol | size | users | TU | spread | rodata | order |")
        w("|---|---|---|---|---|---|---|---|")
        high = -1
        for r in rows:
            order = ""
            if r["tu"] is not None:
                order = "" if r["tu"] >= high else f"after TU {high}"
                high = max(high, r["tu"])
            tus_used = sorted({res["tu_of"][u] for u in r["users"]})
            spread = "" if r["tu"] is not None or not tus_used else f"{tus_used[0]}-{tus_used[-1]} ({len(tus_used)})"
            if r["sdk_users"]:
                spread += " +sdk"
            users = ", ".join(funcs[u]["name"] for u in r["users"][:3]) + (f" +{len(r['users']) - 3}" if len(r["users"]) > 3 else "")
            w(f"| {r['addr']:08X} | {r['name']} | {r['size']:#x} | {users} | {'' if r['tu'] is None else r['tu']} | {spread} | {', '.join(r.get('anchor', []))} | {order} |")
        w("")
    w("## Functions and gap evidence")
    w("")
    w("The evidence column describes the gap between a function and the next one.")
    w("")
    w("| idx | function | file now | size | pad | TU | gap after |")
    w("|---|---|---|---|---|---|---|")
    for i, f in enumerate(funcs):
        if i == len(funcs) - 1:
            gap = ""
        else:
            h, s, sp = hard.cover[i], soft.cover[i], splits.get(i, [])
            parts = []
            if sp:
                parts.append("SPLIT " + sp[0])
            if h:
                parts.append(f"hard x{len(h)}: {h[0]}")
            if s:
                parts.append(f"soft x{len(s)}: {s[0]}")
            if res["weak"].cover[i]:
                parts.append(f"weak x{len(res['weak'].cover[i])}: {res['weak'].cover[i][0]}")
            gap = ("**cut** " if res["cut"][i] else "") + "; ".join(parts)
        now = "" if f["file"] == f["name"] else f["file"]
        w(f"| {i} | {f['name']} | {now} | {f['size']:#x} | {f['pad'] or ''} | {res['tu_of'][i]} | {gap} |")
    w("")
    return "\n".join(out)


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--out", type=Path, help="write the full markdown report here")
    ap.add_argument("--json", type=Path, help="write the TU map as JSON")
    ap.add_argument("--window", type=int, default=8, help="largest function-index span for soft evidence")
    ap.add_argument("--weak", type=int, default=3, help="weak call evidence reaches this many windows (5 already crosses proven splits)")
    args = ap.parse_args()
    res = analyse(args.window, args.weak)
    funcs, tus = res["funcs"], res["tus"]
    if args.out:
        args.out.write_text(render(res) + "\n", encoding="utf-8")
    if args.json:
        args.json.parent.mkdir(parents=True, exist_ok=True)
        args.json.write_text(json.dumps([
            {"tu": t, "functions": [funcs[i]["name"] for i in range(a, b + 1)], "confidence": confidence(res, t),
             "rodata": [[it["addr"], it["size"], it["kind"]] for it in res["ro"] if it["tu"] == t],
             "data": [r["name"] for r in res["data"] if r["tu"] == t], "bss": [r["name"] for r in res["bss"] if r["tu"] == t]}
            for t, (a, b) in enumerate(tus)], indent=1) + "\n", encoding="utf-8")
    kinds = defaultdict(int)
    for t in range(len(tus)):
        kinds[confidence(res, t)] += 1
    print(f"{len(funcs)} functions -> {len(tus)} proposed TUs ({dict(kinds)})")
    for c in res["conflicts"]:
        print("CONFLICT:", c)
    for t, (a, b) in enumerate(tus):
        if b > a:
            print(f"  TU {t:>3} {confidence(res, t):<9} {b - a + 1:>3} funcs  {tu_name(funcs, a, b)}")


if __name__ == "__main__":
    main()
