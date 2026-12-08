import argparse
from pathlib import Path
import subprocess
import sys

from common import ROOT, TOOLCHAINS, compiler_dir, maspsx_script, require_local, target_compiler


def compile_c(
    source,
    output,
    compiler=None,
    opt_flags=None,
    aspsx_version=None,
    depfile=None,
    extra_maspsx=(),
    extra_cpp=(),
    dump_rtl=None,
):
    local = require_local()
    version = compiler or target_compiler("MAIN.BIN", local)
    cdir = compiler_dir(version)
    cpp_bin = cdir / "cpp"
    cc1_bin = cdir / "cc1"
    as_bin = local["binutils"]["as"]
    maspsx = maspsx_script()

    source_path = Path(source)
    output_path = Path(output)
    output_path.parent.mkdir(parents=True, exist_ok=True)

    cpp_cmd = [str(cpp_bin), *TOOLCHAINS["cpp_flags"], *extra_cpp]
    if depfile:
        dep_path = Path(depfile)
        dep_path.parent.mkdir(parents=True, exist_ok=True)
        cpp_cmd.extend(["-MD", str(dep_path)])
    cpp_cmd.append(str(source_path))

    cc1_flags = list(opt_flags) if opt_flags is not None else list(TOOLCHAINS["compiler_flags"])
    if dump_rtl:
        rtl_base = Path(dump_rtl)
        rtl_base.parent.mkdir(parents=True, exist_ok=True)
        cc1_flags.extend(["-da", "-dumpbase", str(rtl_base)])
    cc1_cmd = [str(cc1_bin), *cc1_flags]

    maspsx_flags = list(TOOLCHAINS["maspsx"]["flags"])
    if aspsx_version is not None:
        maspsx_flags = [f for f in maspsx_flags if not f.startswith("--aspsx-version=")]
        maspsx_flags.insert(0, f"--aspsx-version={aspsx_version}")
    maspsx_cmd = [
        sys.executable,
        str(maspsx),
        *maspsx_flags,
        *extra_maspsx,
    ]
    as_cmd = [
        str(as_bin),
        *TOOLCHAINS["as_flags"],
        "-I",
        "include",
        "-o",
        str(output_path),
        "-",
    ]

    cpp_proc = subprocess.run(cpp_cmd, cwd=ROOT, capture_output=True)
    if cpp_proc.returncode != 0:
        sys.stderr.write(cpp_proc.stderr.decode("utf-8", errors="replace"))
        raise subprocess.CalledProcessError(cpp_proc.returncode, cpp_cmd)

    # Fix depfile target name so ninja matches output_path
    if depfile and Path(depfile).is_file():
        dep_text = Path(depfile).read_text(encoding="utf-8", errors="replace")
        if ":" in dep_text:
            _, rest = dep_text.split(":", 1)
            Path(depfile).write_text(f"{output_path.as_posix()}:{rest}", encoding="utf-8")

    cc1_proc = subprocess.run(cc1_cmd, input=cpp_proc.stdout, cwd=ROOT, capture_output=True)
    if cc1_proc.returncode != 0:
        sys.stderr.write(cc1_proc.stderr.decode("utf-8", errors="replace"))
        raise subprocess.CalledProcessError(cc1_proc.returncode, cc1_cmd)

    maspsx_proc = subprocess.run(maspsx_cmd, input=cc1_proc.stdout, cwd=ROOT, capture_output=True)
    if maspsx_proc.returncode != 0:
        sys.stderr.write(maspsx_proc.stderr.decode("utf-8", errors="replace"))
        raise subprocess.CalledProcessError(maspsx_proc.returncode, maspsx_cmd)

    as_proc = subprocess.run(as_cmd, input=maspsx_proc.stdout, cwd=ROOT, capture_output=True)
    if as_proc.returncode != 0:
        sys.stderr.write(as_proc.stderr.decode("utf-8", errors="replace"))
        raise subprocess.CalledProcessError(as_proc.returncode, as_cmd)


def main():
    parser = argparse.ArgumentParser(description="Compile a C translation unit via old-gcc + maspsx + GNU as.")
    parser.add_argument("source", type=Path)
    parser.add_argument("-o", "--output", type=Path, required=True)
    parser.add_argument("--depfile", type=Path)
    parser.add_argument("--compiler", help="Override compiler version")
    parser.add_argument("--aspsx-version", help="Override maspsx --aspsx-version")
    parser.add_argument("--dump-rtl", type=Path, help="Dump GCC 2.7.2 RTL passes with this path prefix")
    args = parser.parse_args()
    compile_c(
        args.source,
        args.output,
        compiler=args.compiler,
        aspsx_version=args.aspsx_version,
        depfile=args.depfile,
        dump_rtl=args.dump_rtl,
    )


if __name__ == "__main__":
    try:
        main()
    except (OSError, ValueError, subprocess.CalledProcessError) as err:
        raise SystemExit(f"Compile failed: {err}")
