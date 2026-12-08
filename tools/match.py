"""Single-function matching workflow helper: extract asm, draft with m2c, compile & diff with objdiff-cli."""

import argparse
from pathlib import Path
import re
import subprocess
import sys

from common import BUILD, ROOT, TOOLCHAINS, objdiff_path, require_local
from compile import compile_c
from split import split

INSN_RE = re.compile(r"/\*\s*[0-9A-Fa-f]+\s+([0-9A-Fa-f]{8})\s+[0-9A-Fa-f]{8}\s*\*/")


def find_function_asm(folder, query):
    """Locate a function block (glabel .. endlabel) by name or hex address across split asm."""
    addr_target = None
    if query.lower().startswith("0x"):
        addr_target = int(query, 16)
    elif re.fullmatch(r"[0-9a-fA-F]{8}", query):
        addr_target = int(query, 16)

    asm_dir = folder / "asm"
    files = sorted(p for p in asm_dir.rglob("*.s") if "data" not in p.parts and "matchings" not in p.parts)
    for path in files:
        lines = path.read_text(encoding="utf-8").splitlines()
        cur_name = None
        buf = []
        first_addr = None
        for line in lines:
            s = line.strip()
            if s.startswith("glabel "):
                cur_name = s.split()[1]
                buf = ['.include "macro.inc"', "", ".set noat", ".set noreorder", "", ".section .text, \"ax\"", "", line]
                first_addr = None
            elif cur_name is not None:
                buf.append(line)
                if first_addr is None:
                    m = INSN_RE.search(line)
                    if m:
                        first_addr = int(m.group(1), 16)
                if s.startswith("endlabel "):
                    if cur_name == query or (addr_target is not None and first_addr == addr_target):
                        return cur_name, first_addr, "\n".join(buf) + "\n"
                    cur_name = None
    raise ValueError(f"Function not found in split asm: {query}")


def main():
    parser = argparse.ArgumentParser(description="Extract a function, draft with m2c, or diff a C file with objdiff-cli.")
    parser.add_argument("func", help="Function symbol name (e.g. func_80031068) or hex VRAM (e.g. 0x80031068)")
    parser.add_argument("--c", type=Path, help="C file to compile and diff against the target function")
    parser.add_argument("--m2c", action="store_true", help="Run m2c to print a starter C draft")
    parser.add_argument("--compiler", help="Override old-gcc version")
    args = parser.parse_args()

    local = require_local()
    folder = split("MAIN.BIN")
    name, addr, asm_text = find_function_asm(folder, args.func)
    work = BUILD / "match" / name
    work.mkdir(parents=True, exist_ok=True)

    target_s = work / f"{name}.target.s"
    target_o = work / f"{name}.target.o"
    target_s.write_text(asm_text, encoding="utf-8")

    as_bin = local["binutils"]["as"]
    subprocess.run(
        [as_bin, *TOOLCHAINS["as_flags"], "-I", "include", "-o", str(target_o), str(target_s)],
        cwd=ROOT,
        check=True,
    )

    if args.m2c:
        res = subprocess.run(
            [sys.executable, "-m", "m2c.main", "--target", "mipsel-gcc-c", str(target_s)],
            cwd=ROOT,
            capture_output=True,
            text=True,
        )
        print(res.stdout)
        if res.stderr:
            sys.stderr.write(res.stderr)

    if args.c:
        base_o = work / f"{name}.base.o"
        compile_c(args.c, base_o, compiler=args.compiler)
        od = objdiff_path()
        res = subprocess.run(
            [str(od), "diff", "-1", str(target_o), "-2", str(base_o), "-s", name],
            cwd=ROOT,
        )
        raise SystemExit(res.returncode)
    elif not args.m2c:
        print(f"Extracted {name} @ {addr:#010x} -> {target_s.relative_to(ROOT)}")
        print(asm_text)


if __name__ == "__main__":
    try:
        main()
    except (OSError, ValueError, subprocess.CalledProcessError) as err:
        raise SystemExit(f"Match failed: {err}")
