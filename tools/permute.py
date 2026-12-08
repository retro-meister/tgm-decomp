"""Prepare a decomp-permuter workspace for a function and run permuter.py."""

import argparse
import os
from pathlib import Path
import shlex
import subprocess
import sys

from common import (
    BUILD,
    ROOT,
    TOOLCHAINS,
    compiler_dir,
    permuter_script,
    require_local,
    target_compiler,
)
from match import find_function_asm
from split import split


def setup_permuter_dir(func_query, c_file, compiler=None):
    local = require_local()
    folder = split("MAIN.BIN")
    name, _addr, asm_text = find_function_asm(folder, func_query)

    work = BUILD / "permuter" / name
    work.mkdir(parents=True, exist_ok=True)

    target_s = work / "target.s"
    target_o = work / "target.o"
    target_s.write_text(asm_text, encoding="utf-8")

    as_bin = local["binutils"]["as"]
    subprocess.run(
        [as_bin, *TOOLCHAINS["as_flags"], "-I", "include", "-o", str(target_o), str(target_s)],
        cwd=ROOT,
        check=True,
    )

    version = compiler or target_compiler("MAIN.BIN", local)
    cpp_bin = compiler_dir(version) / "cpp"
    cpp_res = subprocess.run(
        [str(cpp_bin), "-P", *TOOLCHAINS["cpp_flags"], str(Path(c_file).resolve())],
        cwd=ROOT,
        capture_output=True,
        check=True,
    )
    (work / "base.c").write_bytes(cpp_res.stdout)

    comp_flag = f" --compiler {shlex.quote(version)}" if compiler else ""
    compile_sh = work / "compile.sh"
    compile_sh.write_text(
        "#!/usr/bin/env bash\n"
        "set -euo pipefail\n"
        'INPUT="$1"\n'
        'OUTPUT="$3"\n'
        f"exec {shlex.quote(sys.executable)} {shlex.quote(str(ROOT / 'tools' / 'compile.py'))} "
        f'"$INPUT" -o "$OUTPUT" --canon{comp_flag}\n',
        encoding="utf-8",
    )
    compile_sh.chmod(0o755)

    objdump_bin = local["binutils"].get("objdump")
    if not objdump_bin:
        raise ValueError("objdump missing from local.json; re-run tools/setup.py")

    settings = (
        f'func_name = "{name}"\n'
        'compiler_type = "gcc"\n'
        f'objdump_command = "{objdump_bin} -drz -m mips:3000"\n'
    )
    (work / "settings.toml").write_text(settings, encoding="utf-8")
    return work, name


def main():
    parser = argparse.ArgumentParser(description="Set up and run decomp-permuter on a stubborn function.")
    parser.add_argument("func", help="Function name or hex VRAM (e.g. 0x80031068)")
    parser.add_argument("--c", type=Path, required=True, help="C source file to permute")
    parser.add_argument("-j", "--threads", type=int, default=max(1, (os.cpu_count() or 4) // 2))
    parser.add_argument("--compiler", help="Override old-gcc version")
    parser.add_argument("--setup-only", action="store_true", help="Create build/permuter/<func> without running permuter")
    parser.add_argument("--stop-on-zero", action="store_true", help="Stop immediately when a 0-score match is found")
    args, extra = parser.parse_known_args()

    script = permuter_script()
    if not script.is_file():
        raise ValueError("decomp-permuter not installed. Re-run: uv run tools/setup.py --rom <path>")

    work, name = setup_permuter_dir(args.func, args.c, compiler=args.compiler)
    print(f"Prepared permuter workspace: {work.relative_to(ROOT)} (func={name})")
    if args.setup_only:
        return

    cmd = [sys.executable, str(script), "-j", str(args.threads)]
    if args.stop_on_zero:
        cmd.append("--stop-on-zero")
    cmd.extend(extra)
    cmd.append(str(work))
    res = subprocess.run(cmd, cwd=ROOT)
    raise SystemExit(res.returncode)


if __name__ == "__main__":
    try:
        main()
    except (OSError, ValueError, subprocess.CalledProcessError) as err:
        raise SystemExit(f"Permuter failed: {err}")
