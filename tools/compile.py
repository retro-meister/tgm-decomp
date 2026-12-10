import argparse
import json
import os
from functools import lru_cache
from pathlib import Path
import re
import subprocess
import sys

from common import ROOT, TOOLCHAINS, compiler_dir, maspsx_script, require_local, target_compiler
from sjis import expand as expand_sjis


@lru_cache(maxsize=1)
def _symbol_table():
    addrs = {}
    sized = []
    for path in (ROOT / "build" / "split" / "undefined_syms.txt", ROOT / "config" / "symbols.txt"):
        if not path.is_file():
            continue
        for line in path.read_text(encoding="utf-8", errors="replace").splitlines():
            m = re.match(r"\s*([A-Za-z_][A-Za-z0-9_]*)\s*=\s*(0x[0-9A-Fa-f]+)\s*;(.*)", line)
            if not m or "ignore:true" in m.group(3):
                continue
            name, addr = m.group(1), int(m.group(2), 16)
            addrs[name] = addr
            size = re.search(r"size:(0x[0-9A-Fa-f]+|\d+)", m.group(3))
            if size and "type:func" not in m.group(3):
                sized.append((addr, int(size.group(1), 0), name))
    sized.sort()
    return addrs, sized


@lru_cache(maxsize=1)
def _exact_names():
    names = {}
    path = ROOT / "build" / "split" / "undefined_syms.txt"
    if path.is_file():
        for line in path.read_text(encoding="utf-8", errors="replace").splitlines():
            m = re.match(r"\s*([A-Za-z_][A-Za-z0-9_]*)\s*=\s*(0x[0-9A-Fa-f]+)\s*;", line)
            if m:
                names.setdefault(int(m.group(2), 16), m.group(1))
    for data in (ROOT / "build" / "split" / "asm" / "data").rglob("*.s"):
        label = None
        for line in data.read_text(encoding="utf-8", errors="replace").splitlines():
            m = re.match(r"dlabel\s+(\S+)", line)
            if m:
                label = m.group(1)
                continue
            if label:
                a = re.search(r"/\*\s*[0-9A-Fa-f]+\s+([0-9A-Fa-f]{8})\s*\*/", line)
                if a:
                    names.setdefault(int(a.group(1), 16), label)
                    label = None
    return names


def _splat_name(addr):
    _, sized = _symbol_table()
    best = None
    for start, size, name in sized:
        if start > addr:
            break
        if addr < start + size:
            best = (start, name)
    return best


def canonicalize_symbols(asm_text):
    """Rename data references the way splat names them (enclosing sized symbol + offset).

    The linked bytes are unchanged; this only makes relocations in our object agree with the
    target object when C names the same address through a different symbol (e.g. D_801C2120-2
    versus splat's D_801C1220+0xEFE, or a struct field versus a splat-invented interior symbol)."""
    addrs, _ = _symbol_table()

    def fix(m):
        name, off = m.group(1), m.group(2)
        if name not in addrs:
            return m.group(0)
        addr = addrs[name] + (int(off.replace(" ", ""), 0) if off else 0)
        hit = _splat_name(addr)
        if hit is None:
            exact = _exact_names().get(addr)
            if exact is None or exact == name and not off:
                return m.group(0)
            hit = (addr, exact)
        start, base = hit
        delta = addr - start
        if base == name and delta == (addr - addrs[name]):
            return m.group(0)
        return base if delta == 0 else f"{base}+{delta}"

    out = []
    for line in asm_text.splitlines(keepends=True):
        stripped = line.lstrip()
        if not stripped or stripped.startswith((".", "#")) or stripped.split()[0].endswith(":"):
            out.append(line)
            continue
        out.append(re.sub(r"\b([A-Za-z_][A-Za-z0-9_]*)(\s*[+-]\s*(?:0x[0-9A-Fa-f]+|\d+))?\b", fix, line))
    return "".join(out)


def apply_rodata_pads(source_path, asm):
    """Reproduce stale bytes the original assembler left in the alignment pad after some strings.

    config/rodata-pad.json maps a source file to {string: hex of the bytes after its NUL}. They are
    emitted as explicit .byte data right after the string, so the next .align adds nothing."""
    path = ROOT / "config" / "rodata-pad.json"
    if not path.is_file():
        return asm
    try:
        key = Path(source_path).resolve().relative_to(ROOT).as_posix()
    except ValueError:
        key = Path(source_path).as_posix()
    pads = json.loads(path.read_text(encoding="utf-8")).get(key)
    if not pads:
        return asm
    lines = asm.decode("latin-1").split("\n")
    out = []
    for line in lines:
        out.append(line)
        m = re.match(r'\s*\.ascii\s+"(.*)\\000"\s*$', line)
        if m and m.group(1) in pads:
            out.append("\t.byte\t" + ",".join(f"0x{b:02x}" for b in bytes.fromhex(pads[m.group(1)])))
    return "\n".join(out).encode("latin-1")


def split_bss(asm_text):
    """Give every uninitialised variable its own `.bss.<name>` section.

    maspsx ends the file with one `.section .bss` holding all `.comm`/`.lcomm` symbols. The original linker
    placed them itself, so tools/configure.py lists the sections in config/bss-layout.txt order instead.
    Each section keeps the variable's alignment, capped at 4 (MIPS I has no wider loads), so a build whose
    code changed size still places every variable on its boundary."""
    lines = asm_text.split("\n")
    try:
        start = max(i for i, l in enumerate(lines) if l.strip() == ".section .bss")
    except ValueError:
        return asm_text
    out, name, align = lines[:start], None, None
    for line in lines[start + 1:]:
        t = line.strip()
        m = re.match(r"\.align\s+(\d+)", t)
        if m:
            align = min(int(m.group(1)), 2)
            continue
        m = re.match(r"\.globl\s+(\S+)", t) or re.match(r"(\S+):$", t)
        if m and m.group(1) != name:
            name = m.group(1)
            out.append(f'.section .bss.{name},"aw",@nobits')
            if align is not None:
                out.append(f"\t.align {align}")
            align = None
        out.append(line)
    return "\n".join(out)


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
    canon=False,
):
    local = require_local()
    version = compiler or target_compiler("MAIN.BIN", local)
    cdir = compiler_dir(version)
    cpp_bin = cdir / "cpp"
    cc1_bin = Path(os.environ["TGMJ_CC1"]) if os.environ.get("TGMJ_CC1") else cdir / "cc1"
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
    # Japanese text is UTF-8 in SJIS(...); cpp gets the Shift-JIS bytes on stdin instead
    raw = (ROOT / source_path).read_bytes()
    cpp_input = None
    if b"SJIS(" in raw or not raw.isascii():
        name = source_path.as_posix()
        cpp_input = f'#line 1 "{name}"\n{expand_sjis(raw.decode("utf-8"), name)}'.encode("ascii")
        cpp_cmd.append("-")
    else:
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

    cpp_proc = subprocess.run(cpp_cmd, input=cpp_input, cwd=ROOT, capture_output=True)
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
    if cc1_proc.returncode < 0:
        # this cc1 build can crash while printing a warning; warnings do not change the code
        cc1_proc = subprocess.run([*cc1_cmd, "-w"], input=cpp_proc.stdout, cwd=ROOT, capture_output=True)
    if cc1_proc.returncode != 0:
        sys.stderr.write(cc1_proc.stderr.decode("utf-8", errors="replace"))
        raise subprocess.CalledProcessError(cc1_proc.returncode, cc1_cmd)

    cc1_out = apply_rodata_pads(source_path, cc1_proc.stdout)
    maspsx_proc = subprocess.run(maspsx_cmd, input=cc1_out, cwd=ROOT, capture_output=True)
    if maspsx_proc.returncode != 0:
        sys.stderr.write(maspsx_proc.stderr.decode("utf-8", errors="replace"))
        raise subprocess.CalledProcessError(maspsx_proc.returncode, maspsx_cmd)

    asm_out = split_bss(maspsx_proc.stdout.decode("utf-8", errors="replace")).encode("utf-8")
    if canon:
        asm_out = canonicalize_symbols(asm_out.decode("utf-8", errors="replace")).encode("utf-8")
    as_proc = subprocess.run(as_cmd, input=asm_out, cwd=ROOT, capture_output=True)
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
    parser.add_argument("--canon", action="store_true", help="Rename data references the way splat names them (for matching, not the real build)")
    args = parser.parse_args()
    compile_c(
        args.source,
        args.output,
        compiler=args.compiler,
        aspsx_version=args.aspsx_version,
        depfile=args.depfile,
        dump_rtl=args.dump_rtl,
        canon=args.canon,
    )


if __name__ == "__main__":
    try:
        main()
    except (OSError, ValueError, subprocess.CalledProcessError) as err:
        raise SystemExit(f"Compile failed: {err}")
