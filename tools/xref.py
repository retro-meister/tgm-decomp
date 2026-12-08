"""Fast cross-reference and binary data inspector for MAIN.BIN."""

import argparse
from collections import defaultdict
import re
import struct
import subprocess

from common import BASEROM, TARGETS
from split import split

INSN_RE = re.compile(r"/\*\s*[0-9A-Fa-f]+\s+([0-9A-Fa-f]{8})\s+[0-9A-Fa-f]{8}\s*\*/\s*(.+?)\s*$")
JAL_RE = re.compile(r"\b(?:jal|j)\s+([A-Za-z_][A-Za-z0-9_]*)\b")
REL_RE = re.compile(r"%(?:hi|lo|gp_rel)\(([A-Za-z_][A-Za-z0-9_]*)(?:[+-][^)]+)?\)")


def parse_functions(folder):
    """Parse all split .s code files into a map of name -> metadata (addr, size, callees, refs)."""
    asm_dir = folder / "asm"
    files = sorted(p for p in asm_dir.rglob("*.s") if "data" not in p.parts and "matchings" not in p.parts)
    funcs = {}
    for path in files:
        cur = None
        first_addr = None
        last_addr = None
        callees = []
        refs = []
        for line in path.read_text(encoding="utf-8").splitlines():
            s = line.strip()
            if s.startswith("glabel "):
                cur = s.split()[1]
                first_addr = None
                last_addr = None
                callees = []
                refs = []
            elif s.startswith("endlabel ") and cur is not None:
                if first_addr is not None and last_addr is not None and cur not in funcs:
                    funcs[cur] = {
                        "name": cur,
                        "address": first_addr,
                        "size": last_addr - first_addr + 4,
                        "file": path.name,
                        "callees": sorted(set(callees)),
                        "refs": sorted(set(refs)),
                    }
                cur = None
            elif cur is not None:
                m = INSN_RE.search(line)
                if not m:
                    continue
                addr = int(m.group(1), 16)
                insn = m.group(2)
                if first_addr is None:
                    first_addr = addr
                last_addr = addr
                jm = JAL_RE.search(insn)
                if jm and not jm.group(1).startswith(".L"):
                    callees.append(jm.group(1))
                for rm in REL_RE.finditer(insn):
                    refs.append(rm.group(1))
    return funcs


def resolve_func(funcs, query):
    if query in funcs:
        return funcs[query]
    if query.lower().startswith("0x") or re.fullmatch(r"[0-9a-fA-F]{8}", query):
        target_addr = int(query, 16)
        for fn in funcs.values():
            if fn["address"] == target_addr:
                return fn
    raise ValueError(f"Function not found: {query}")


def cmd_func(args):
    folder = split("MAIN.BIN")
    funcs = parse_functions(folder)
    fn = resolve_func(funcs, args.query)

    callers = sorted(
        (other["address"], other["name"])
        for other in funcs.values()
        if fn["name"] in other["callees"] or fn["name"] in other["refs"]
    )
    print(f"{fn['name']} @ {fn['address']:#010x} ({fn['size']} B, {fn['file']})")
    print(f"\nCallers ({len(callers)}):")
    for addr, name in callers:
        print(f"  {addr:#010x}  {name}")
    print(f"\nCallees ({len(fn['callees'])}):")
    for name in fn["callees"]:
        addr_str = f"{funcs[name]['address']:#010x}" if name in funcs else "          "
        print(f"  {addr_str}  {name}")
    print(f"\nSymbol refs ({len(fn['refs'])}):")
    for sym in fn["refs"]:
        print(f"  {sym}")


def cmd_sym(args):
    folder = split("MAIN.BIN")
    funcs = parse_functions(folder)
    q = args.query
    addr_hex = None
    if q.lower().startswith("0x") or re.fullmatch(r"[0-9a-fA-F]{8}", q):
        addr_hex = f"{int(q, 16):08X}"

    hits = defaultdict(list)
    for fn in funcs.values():
        for kind, items in (("call", fn["callees"]), ("ref", fn["refs"])):
            for item in items:
                if item == q or (addr_hex and item.upper().endswith(f"_{addr_hex}")):
                    hits[(fn["address"], fn["name"])].append((kind, item))

    print(f"References to {q} ({len(hits)} functions):")
    for (addr, name), entries in sorted(hits.items()):
        tags = ", ".join(f"{k}:{sym}" for k, sym in entries)
        print(f"  {addr:#010x}  {name:<20s}  [{tags}]")


def cmd_dump(args):
    spec = TARGETS["MAIN.BIN"]
    base_vram = int(spec["vram"], 0)
    vram = int(args.address, 16)
    off = vram - base_vram
    data = (BASEROM / "MAIN.BIN").read_bytes()
    if off < 0 or off >= len(data):
        raise ValueError(f"Address {vram:#010x} outside MAIN.BIN ({base_vram:#010x}..{base_vram + len(data):#010x})")

    chunk = data[off : off + args.bytes]
    if args.fmt == "str":
        end = chunk.find(b"\x00")
        raw = chunk[:end] if end != -1 else chunk
        print(f"{vram:#010x}: {raw.decode('ascii', errors='replace')!r}")
        return

    if args.fmt in ("u16", "s16", "u32", "s32"):
        code = {"u16": "<H", "s16": "<h", "u32": "<I", "s32": "<i"}[args.fmt]
        step = struct.calcsize(code)
        per_line = 8 if step == 2 else 4
        vals = [struct.unpack_from(code, chunk, i)[0] for i in range(0, len(chunk) - (len(chunk) % step), step)]
        for i in range(0, len(vals), per_line):
            row = vals[i : i + per_line]
            addr = vram + i * step
            if args.fmt.startswith("u"):
                width = 4 if step == 2 else 8
                body = " ".join(f"0x{v:0{width}x}" for v in row)
            else:
                body = " ".join(f"{v:6d}" if step == 2 else f"{v:11d}" for v in row)
            print(f"{addr:#010x}: {body}")
        return

    for i in range(0, len(chunk), 16):
        row = chunk[i : i + 16]
        hex_part = " ".join(f"{b:02x}" for b in row)
        asc_part = "".join(chr(b) if 32 <= b < 127 else "." for b in row)
        print(f"{vram + i:#010x}: {hex_part:<47s}  |{asc_part}|")


def main():
    parser = argparse.ArgumentParser(description="Cross-reference and binary data inspector for MAIN.BIN.")
    sub = parser.add_subparsers(dest="cmd", required=True)

    p_fn = sub.add_parser("func", help="Show callers, callees, and symbol refs for a function")
    p_fn.add_argument("query", help="Function name or hex VRAM")
    p_fn.set_defaults(handler=cmd_func)

    p_sym = sub.add_parser("sym", help="Find all functions referencing a symbol or VRAM address")
    p_sym.add_argument("query", help="Symbol name or hex VRAM")
    p_sym.set_defaults(handler=cmd_sym)

    p_dump = sub.add_parser("dump", help="Dump bytes/words/strings from baserom/MAIN.BIN at a VRAM address")
    p_dump.add_argument("address", help="Hex VRAM address (e.g. 0x80072c80)")
    p_dump.add_argument("-n", "--bytes", type=int, default=64, help="Number of bytes to inspect (default: 64)")
    p_dump.add_argument("--fmt", choices=("hex", "u16", "s16", "u32", "s32", "str"), default="hex")
    p_dump.set_defaults(handler=cmd_dump)

    args = parser.parse_args()
    args.handler(args)


if __name__ == "__main__":
    try:
        main()
    except (OSError, ValueError, subprocess.CalledProcessError) as err:
        raise SystemExit(f"xref failed: {err}")
