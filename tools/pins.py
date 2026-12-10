"""Write the linker pins for symbols that no object defines.

splat assigns every symbol in config/symbols.txt its retail address, and an
assignment in the linker script overrides the object's own definition. Those
pins would keep code that moved pointing at the old addresses, so this drops
every pin an object defines, and every pin nothing references. The rest are addresses the SDK and the
hand-written asm use without a label of their own (SDK variables inside
.data, SDK .bss in the gaps of config/bss-layout.txt). A pin inside the image
is written relative to the nearest defined symbol at or below it, so it moves
with that symbol; addresses outside the image (scratchpad, I/O, the fixed RAM
buffers above .bss) stay absolute.
"""
import argparse
import bisect
import re
import subprocess
from pathlib import Path

from common import require_local

ASSIGN_RE = re.compile(r"^\s*(\w+)\s*=\s*(0x[0-9A-Fa-f]+|\d+)\s*;")
SPLAT_NAME_RE = re.compile(r"^(?:D|func|jtbl|L)_([0-9A-F]{8})$")
IMAGE_START = 0x80010000


def object_symbols(readelf, objects):
    out = subprocess.run([readelf, "-sW", *objects], check=True, capture_output=True, text=True).stdout
    defined, globals_, used = set(), set(), set()
    for line in out.splitlines():
        parts = line.split()
        if len(parts) < 8 or not parts[0].endswith(":"):
            continue
        if parts[6] == "UND":
            used.add(parts[7])
            continue
        if parts[6] == "ABS":
            continue
        if parts[3] in ("FUNC", "OBJECT", "NOTYPE"):
            defined.add(parts[7])
            if parts[4] == "GLOBAL":
                globals_.add(parts[7])
    return defined, globals_, used


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("-o", "--out", required=True)
    parser.add_argument("--pins", action="append", required=True, help="splat symbol assignment file")
    parser.add_argument("--symbols", required=True, help="config/symbols.txt, for the retail address of each name")
    parser.add_argument("--image-end", type=lambda s: int(s, 0), required=True, help="end of .bss in the retail image")
    parser.add_argument("objects", nargs="+")
    args = parser.parse_args()
    defined, globals_, used = object_symbols(require_local()["binutils"]["readelf"], args.objects)

    retail = {}
    for line in Path(args.symbols).read_text(encoding="utf-8").splitlines():
        m = ASSIGN_RE.match(line)
        if m:
            retail[m.group(1)] = int(m.group(2), 0)
    for name in globals_:
        m = SPLAT_NAME_RE.match(name)
        if m and name not in retail:
            retail[name] = int(m.group(1), 16)

    pins = []
    for path in args.pins:
        for line in Path(path).read_text(encoding="utf-8").splitlines():
            m = ASSIGN_RE.match(line)
            if not m:
                continue
            name, addr = m.group(1), int(m.group(2), 0)
            if name not in defined and name in used:
                pins.append((name, addr))
    anchors = {}
    for name in sorted(globals_):
        if name in retail:
            anchors.setdefault(retail[name], name)
    order = sorted(anchors)

    lines = []
    for name, addr in pins:
        i = bisect.bisect_right(order, addr) - 1
        if IMAGE_START <= addr <= args.image_end and i >= 0:
            base = order[i]
            off = addr - base
            lines.append(f"{name} = {anchors[base]}{f' + {off:#x}' if off else ''};")
        else:
            lines.append(f"{name} = {addr:#x};")
    text = "\n".join(lines) + "\n"
    out = Path(args.out)
    if not out.is_file() or out.read_text(encoding="utf-8") != text:
        out.write_text(text, encoding="utf-8")


if __name__ == "__main__":
    main()
