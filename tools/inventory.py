"""Build Arika game-code function inventory for MAIN.BIN."""

import argparse
from collections import defaultdict
import hashlib
import json
import re
import subprocess

from common import BUILD, ROOT, TARGETS
from split import load_splat_config, load_symbols, split, split_dir, target_units

INSN_RE = re.compile(r"/\*\s*[0-9A-Fa-f]+\s+([0-9A-Fa-f]{8})\s+([0-9A-Fa-f]{8})\s*\*/\s*(.+?)\s*$")
SYM_RE = re.compile(r"\b(?:func|D|L|jtbl|str)_[0-9A-Fa-f]{8}\b")
LOCAL_RE = re.compile(r"\.L[0-9A-Fa-f]{8}\b")
BRANCH_OPS = {
    "b", "beq", "bne", "beqz", "bnez", "blez", "bgtz", "bltz", "bgez",
    "bltzal", "bgezal",
}
GTE_OPS = {
    "cop2", "mtc2", "mfc2", "ctc2", "cfc2", "swc2", "lwc2",
    "rtps", "rtpt", "nclip", "mvmva", "avsz3", "avsz4", "dpcl", "dpcs", "dpct",
    "intpl", "sqr", "ncds", "ncdt", "nccs", "ncct", "cdp", "cc", "ncs", "nct",
    "gpf", "gpl", "op",
}


def normalize_insn(text):
    text = text.split("/*", 1)[0].strip()
    text = SYM_RE.sub("<SYM>", text)
    text = LOCAL_RE.sub("<LBL>", text)
    text = re.sub(r"%(?:hi|lo|gp_rel)\([^)]+\)", "<REL>", text)
    return re.sub(r"\s+", " ", text)


def classify_tier(size, calls, branches, uses_gte, uses_jtbl):
    if size <= 48 and calls == 0 and not uses_gte and not uses_jtbl:
        return "trivial"
    if size <= 128 and branches <= 3 and not uses_gte and not uses_jtbl:
        return "easy"
    if size <= 384 and not uses_jtbl:
        return "medium"
    return "hard"


def scan_game_asm(target_name, split_folder):
    spec = TARGETS[target_name]
    game_start = int(spec["game_text_start"], 0)
    game_end = int(spec["game_text_end"], 0)
    cfg = load_splat_config(target_name)
    main = next(seg for seg in cfg["segments"] if isinstance(seg, dict) and seg.get("name") == "main")
    asm_dir = split_folder / "asm"
    asm_files = []
    for sub in main["subsegments"]:
        if isinstance(sub, list) and len(sub) >= 3 and sub[1] == "asm":
            path = asm_dir / f"{sub[2]}.s"
            if path.is_file():
                asm_files.append(path)

    functions = []
    for asm in asm_files:
        current = None
        first_addr = None
        last_addr = None
        norm_lines = []
        calls = 0
        branches = 0
        uses_gte = False
        uses_jtbl = False
        for line in asm.read_text(encoding="utf-8").splitlines():
            stripped = line.strip()
            if stripped.startswith("glabel "):
                current = stripped.split()[1]
                first_addr = None
                last_addr = None
                norm_lines = []
                calls = 0
                branches = 0
                uses_gte = False
                uses_jtbl = False
            elif stripped.startswith("endlabel ") and current is not None:
                if first_addr is not None and last_addr is not None and game_start <= first_addr < game_end:
                    size = last_addr - first_addr + 4
                    digest = hashlib.sha1("\n".join(norm_lines).encode("utf-8")).hexdigest()[:16]
                    functions.append({
                        "target": target_name,
                        "name": current,
                        "address": first_addr,
                        "size": size,
                        "insns": len(norm_lines),
                        "calls": calls,
                        "branches": branches,
                        "is_leaf": calls == 0,
                        "uses_gte": uses_gte,
                        "uses_jtbl": uses_jtbl,
                        "tier": classify_tier(size, calls, branches, uses_gte, uses_jtbl),
                        "matched": False,
                        "hash": digest,
                    })
                current = None
            elif current is not None:
                m = INSN_RE.search(line)
                if m:
                    addr = int(m.group(1), 16)
                    insn = m.group(3)
                    if first_addr is None:
                        first_addr = addr
                    last_addr = addr
                    norm = normalize_insn(insn)
                    norm_lines.append(norm)
                    op = norm.split(" ", 1)[0]
                    if op in ("jal", "jalr"):
                        calls += 1
                    elif op in BRANCH_OPS:
                        branches += 1
                    elif op == "jr" and "$ra" not in norm:
                        uses_jtbl = True
                    if op in GTE_OPS:
                        uses_gte = True
    return functions


def matched_entries(target_name):
    symbols = load_symbols(target_name)
    entries = []
    for unit in target_units(target_name):
        start, end = unit["address"], unit["address"] + unit["span"]
        inside = sorted(
            (addr, name, size)
            for name, (addr, size) in symbols.items()
            if start <= addr < end and size and name != "_gp"
        )
        if not inside:
            inside = [(unit["address"], unit["name"], unit["size"])]
        for addr, name, size in inside:
            entries.append({
                "target": target_name,
                "name": name,
                "address": addr,
                "size": size,
                "insns": size // 4,
                "calls": 0,
                "branches": 0,
                "is_leaf": True,
                "uses_gte": False,
                "uses_jtbl": False,
                "tier": "matched",
                "matched": True,
                "source": unit["source"],
                "hash": f"matched:{unit['source']}:{name}",
            })
    return entries


def build_inventory(allow_split=True):
    per_target = {}
    for name in TARGETS:
        folder = split(name) if allow_split else split_dir(name)
        funcs = scan_game_asm(name, folder) + matched_entries(name)
        funcs.sort(key=lambda fn: fn["address"])
        per_target[name] = funcs
    return per_target


def print_summary(per_target):
    print("Target   | Game Funcs | Game Bytes | Matched | Trivial | Easy | Medium | Hard")
    print("-" * 77)
    for name, funcs in per_target.items():
        total_bytes = sum(fn["size"] for fn in funcs)
        counts = defaultdict(int)
        for fn in funcs:
            counts[fn["tier"]] += 1
        print(
            f"{name:8s} | {len(funcs):10,d} | {total_bytes:10,d} | "
            f"{counts['matched']:7d} | {counts['trivial']:7d} | {counts['easy']:4d} | "
            f"{counts['medium']:6d} | {counts['hard']:4d}"
        )


def main():
    parser = argparse.ArgumentParser(description="Build Arika game-code function inventory.")
    parser.add_argument("--next", type=int, default=0, help="Show the next N easiest unmatched functions")
    parser.add_argument("--tier", choices=("trivial", "easy", "medium", "hard"))
    args = parser.parse_args()

    per_target = build_inventory()
    out = BUILD / "inventory.json"
    out.parent.mkdir(parents=True, exist_ok=True)
    out.write_text(json.dumps({"targets": per_target}, indent=2) + "\n", encoding="utf-8")
    print_summary(per_target)
    print(f"Wrote {out.relative_to(ROOT)}")

    if args.next > 0:
        tier_order = {"trivial": 0, "easy": 1, "medium": 2, "hard": 3}
        candidates = [fn for fn in per_target["MAIN.BIN"] if not fn["matched"]]
        if args.tier:
            candidates = [fn for fn in candidates if fn["tier"] == args.tier]
        candidates.sort(key=lambda fn: (tier_order[fn["tier"]], fn["size"], fn["address"]))
        print(f"\nNext {min(args.next, len(candidates))} candidates in MAIN.BIN:")
        for fn in candidates[: args.next]:
            print(
                f"  {fn['name']:<16s} {fn['address']:#010x}  {fn['size']:4d}B  "
                f"{fn['tier']:7s}  calls={fn['calls']} br={fn['branches']}"
            )


if __name__ == "__main__":
    try:
        main()
    except (OSError, ValueError, subprocess.CalledProcessError) as err:
        raise SystemExit(f"Inventory failed: {err}")
