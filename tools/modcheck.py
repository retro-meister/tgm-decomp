"""Check a modded MAIN.BIN instead of verifying its checksum.

`uv run ninja mod` builds MAIN.BIN from whatever the sources say and runs this
in place of tools/verify.py. Code, data and .bss may move; what can't move are
the work buffers the game addresses directly from 0x801C9000 up, so .bss has
to end below them. tools/pack_rom.py then puts the binary into a MAME ROM set.
"""
import argparse
import subprocess
from pathlib import Path

from common import TARGETS, require_local

FIXED_BUFFERS = 0x801C9000
RETAIL_BSS_END = 0x801C5CA8


def elf_symbols(elf, names):
    readelf = require_local()["binutils"]["readelf"]
    out = subprocess.run([readelf, "-sW", str(elf)], check=True, capture_output=True, text=True).stdout
    found = {}
    for line in out.splitlines():
        parts = line.split()
        if len(parts) >= 8 and parts[7] in names:
            found[parts[7]] = int(parts[1], 16)
    return found


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("elf", type=Path)
    parser.add_argument("binary", type=Path)
    parser.add_argument("--target", default="MAIN.BIN")
    args = parser.parse_args()

    spec = TARGETS[args.target]
    size = args.binary.stat().st_size
    syms = elf_symbols(args.elf, {"main_TEXT_END", "main_BSS_END"})
    bss_end = syms["main_BSS_END"]
    delta = size - spec["size"]
    print(f"MOD {args.target} ({size:,} B, {delta:+,} B vs retail), .bss ends {bss_end:#x} "
          f"({bss_end - RETAIL_BSS_END:+,} B), {FIXED_BUFFERS - bss_end:,} B left below the buffers at {FIXED_BUFFERS:#x}")
    if bss_end > FIXED_BUFFERS:
        raise SystemExit(f"MOD {args.target}: .bss overlaps the fixed buffers at {FIXED_BUFFERS:#x} by {bss_end - FIXED_BUFFERS:,} B")


if __name__ == "__main__":
    main()
