"""Single-function matching workflow helper: extract asm, draft with m2c, compile & diff with objdiff-cli."""

import argparse
import difflib
import json
from pathlib import Path
import re
import subprocess
import sys

from common import BUILD, ROOT, TOOLCHAINS, compiler_dir, objdiff_path, require_local, target_compiler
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


def build_m2c_context(work_dir, local, header="include/game.h"):
    """Preprocess project headers into a clean context file for m2c."""
    ctx_path = work_dir / "ctx.c"
    version = target_compiler("MAIN.BIN", local)
    cpp_bin = compiler_dir(version) / "cpp"
    header_path = ROOT / header
    if not header_path.is_file():
        return None
    res = subprocess.run(
        [str(cpp_bin), "-P", *TOOLCHAINS["cpp_flags"], str(header_path)],
        cwd=ROOT,
        capture_output=True,
        check=True,
    )
    ctx_path.write_bytes(res.stdout)
    return ctx_path


def main():
    parser = argparse.ArgumentParser(description="Extract a function, draft with m2c, or diff a C file with objdiff-cli.")
    parser.add_argument("func", help="Function symbol name (e.g. func_80031068) or hex VRAM (e.g. 0x80031068)")
    parser.add_argument("--c", type=Path, help="C file to compile and diff against the target function")
    parser.add_argument("--m2c", action="store_true", help="Run m2c to print a starter C draft")
    parser.add_argument("--context", help="Header to preprocess as m2c context (default: include/game.h; 'none' to disable)", default="include/game.h")
    parser.add_argument("--compiler", help="Override old-gcc version")
    parser.add_argument("--dump-rtl", action="store_true", help="Dump GCC 2.7.2 RTL passes into build/match/<func>/rtl.*")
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
        m2c_cmd = [sys.executable, "-m", "m2c.main", "--target", "mipsel-gcc-c"]
        if args.context and args.context.lower() != "none":
            ctx = build_m2c_context(work, local, args.context)
            if ctx is not None:
                m2c_cmd.extend(["--context", str(ctx)])
        m2c_cmd.append(str(target_s))
        res = subprocess.run(m2c_cmd, cwd=ROOT, capture_output=True, text=True)
        print(res.stdout)
        if res.stderr:
            sys.stderr.write(res.stderr)

    if args.c:
        base_o = work / f"{name}.base.o"
        rtl_base = (work / "rtl") if args.dump_rtl else None
        compile_c(args.c, base_o, compiler=args.compiler, dump_rtl=rtl_base)
        od = objdiff_path()
        res = subprocess.run(
            [str(od), "diff", "-1", str(target_o), "-2", str(base_o), "-o", "-", name],
            cwd=ROOT,
            capture_output=True,
            text=True,
        )
        if res.returncode != 0:
            sys.stderr.write(res.stderr)
            raise SystemExit(res.returncode)
        diff_data = json.loads(res.stdout)
        left_sym = next((s for s in diff_data.get("left", {}).get("symbols", []) if s.get("name") == name), None)
        pct = left_sym.get("match_percent", 0.0) if left_sym else 0.0
        if pct == 100.0:
            print(f"MATCH {name}: 100.0%")
            raise SystemExit(0)
        print(f"MISMATCH {name}: {pct:.2f}%")
        objdump_bin = local["binutils"].get("objdump")
        if objdump_bin:
            t_asm = subprocess.run(
                [objdump_bin, "-dr", "--no-show-raw-insn", str(target_o)],
                capture_output=True,
                text=True,
                check=True,
            ).stdout.splitlines()
            b_asm = subprocess.run(
                [objdump_bin, "-dr", "--no-show-raw-insn", str(base_o)],
                capture_output=True,
                text=True,
                check=True,
            ).stdout.splitlines()
            for line in difflib.unified_diff(t_asm, b_asm, fromfile="target", tofile="base", lineterm=""):
                print(line)
        raise SystemExit(1)
    elif not args.m2c:
        print(f"Extracted {name} @ {addr:#010x} -> {target_s.relative_to(ROOT)}")
        print(asm_text)


if __name__ == "__main__":
    try:
        main()
    except (OSError, ValueError, subprocess.CalledProcessError) as err:
        raise SystemExit(f"Match failed: {err}")
