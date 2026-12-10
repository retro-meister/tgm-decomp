"""One-time conversion: give the SDK's .bss variables definitions of their own.

The SDK and the hand-written asm use .bss addresses that no C file defines; they
sat inside the `gap` lines of config/bss-layout.txt and were pinned by the
linker. This writes asm/sdk_bss.s with one section per referenced address (its
size runs to the next one or to the end of the gap) and splits each gap around
them, so the layout lists every variable. Run it on a matching build:
`uv run tools/sdk_bss.py`, then `uv run tools/configure.py && uv run ninja`.
(Done once; the seven task-allocator variables were then moved to asm/task_bss.s
and _spu_RQ given its real size.)
"""
import re
from pathlib import Path

from common import ROOT

LAYOUT = ROOT / "config" / "bss-layout.txt"
OUT = ROOT / "asm" / "sdk_bss.s"
MAP = ROOT / "build" / "MAIN.BIN.map"
PINS = ROOT / "build" / "MAIN.BIN.pins.ld"


def main():
    text = MAP.read_text(encoding="utf-8")
    where = {m.group(1): (int(m.group(2), 16), int(m.group(3), 16))
             for m in re.finditer(r"^ \.bss\.(\S+)\s+0x([0-9a-f]+)\s+0x([0-9a-f]+)", text, re.M)}
    start = int(re.search(r"^\.main_bss\s+0x([0-9a-f]+)", text, re.M).group(1), 16)
    wanted = {}
    for line in PINS.read_text(encoding="utf-8").splitlines():
        m = re.match(r"(\w+) = ", line)
        if m and (a := re.search(r"_([0-9A-F]{8})$", m.group(1))):
            wanted[int(a.group(1), 16)] = m.group(1)

    out, asm, cur, placed = [], [], start, 0
    for line in LAYOUT.read_text(encoding="utf-8").splitlines():
        parts = line.split()
        if parts and parts[0] == "var":
            addr, size = where[parts[1]]
            assert addr == cur, (parts[1], hex(addr), hex(cur))
            cur = addr + size
            out.append(line)
        elif parts and parts[0] == "gap":
            end = cur + int(parts[1], 0)
            inside = sorted(a for a in wanted if cur <= a < end)
            if not inside:
                out.append(line)
                cur = end
                continue
            for i, a in enumerate(inside):
                if a > cur:
                    out.append(f"gap {a - cur:#x}")
                nxt = inside[i + 1] if i + 1 < len(inside) else end
                name = wanted[a]
                align = min(2, (a & -a).bit_length() - 1)
                asm += [f'.section .bss.{name},"aw",@nobits', f".align {align}", f".globl {name}",
                        f"{name}:", f"    .space {nxt - a:#x}", ""]
                out.append(f"var {name}")
                cur = nxt
                placed += 1
        else:
            out.append(line)
    OUT.parent.mkdir(exist_ok=True)
    OUT.write_text("# SDK and hand-written asm .bss: sizes run to the next referenced address\n"
                   "# (written by tools/sdk_bss.py; the order is config/bss-layout.txt)\n\n" + "\n".join(asm),
                   encoding="utf-8")
    LAYOUT.write_text("\n".join(out) + "\n", encoding="utf-8")
    print(f"{placed} variables in {OUT.relative_to(ROOT)}, {len(wanted) - placed} addresses outside the gaps")


if __name__ == "__main__":
    main()
