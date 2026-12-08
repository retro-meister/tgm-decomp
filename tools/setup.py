import argparse
import io
import json
from pathlib import Path
import shutil
import subprocess
import sys
import tarfile
from tempfile import TemporaryDirectory
import zipfile

from common import (
    BASEROM,
    LOCAL,
    ROOT,
    TARGETS,
    TOOLCHAINS,
    TOOLS,
    compiler_dir,
    download,
    host_key,
    host_machine,
    maspsx_script,
    objdiff_path,
    permuter_script,
    resolve_tool,
    run,
    verify,
)

OBJDIFF_URL = "https://github.com/encounter/objdiff/releases/download/"


def extract_from_archive(archive_path, member):
    suffix = archive_path.suffix.lower()
    if suffix == ".zip":
        with zipfile.ZipFile(archive_path) as zf:
            return zf.read(member)
    for tool in ("7zz", "7z", "bsdtar"):
        exe = shutil.which(tool)
        if not exe:
            continue
        if tool == "bsdtar":
            res = subprocess.run([exe, "-xOf", str(archive_path), member], capture_output=True)
        else:
            res = subprocess.run([exe, "x", "-so", str(archive_path), member], capture_output=True)
        if res.returncode == 0 and res.stdout:
            return res.stdout
    raise ValueError(f"Could not extract {member} from {archive_path} (install 7zz/7z or pass a .zip or extracted dir)")


def extract_rom(rom_path):
    rom_path = rom_path.resolve()
    spec = TARGETS["MAIN.BIN"]
    member = spec["rom_member"]
    offset = int(spec["rom_offset"], 0)
    size = spec["size"]

    if rom_path.is_dir():
        rom5_file = rom_path / member
        main_file = rom_path / "MAIN.BIN"
        if rom5_file.is_file():
            rom5 = rom5_file.read_bytes()
            verify(rom5, spec["rom_member_sha256"], member)
            main_bin = rom5[offset : offset + size]
        elif main_file.is_file():
            rom5 = None
            main_bin = main_file.read_bytes()
        else:
            raise ValueError(f"Directory {rom_path} contains neither {member} nor MAIN.BIN")
    elif rom_path.is_file() and rom_path.name == "MAIN.BIN":
        rom5 = None
        main_bin = rom_path.read_bytes()
    elif rom_path.is_file() and rom_path.name == member:
        rom5 = rom_path.read_bytes()
        verify(rom5, spec["rom_member_sha256"], member)
        main_bin = rom5[offset : offset + size]
    elif rom_path.is_file():
        rom5 = extract_from_archive(rom_path, member)
        verify(rom5, spec["rom_member_sha256"], member)
        main_bin = rom5[offset : offset + size]
    else:
        raise ValueError(f"ROM path does not exist: {rom_path}")

    verify(main_bin, spec["sha256"], "MAIN.BIN")
    BASEROM.mkdir(parents=True, exist_ok=True)
    (BASEROM / "MAIN.BIN").write_bytes(main_bin)
    if rom5 is not None:
        (BASEROM / member).write_bytes(rom5)
    print(f"Verified baserom/MAIN.BIN ({len(main_bin):,} B)")


def install_old_gcc(version):
    cfg = TOOLCHAINS["old_gcc"]
    rec = cfg["compilers"][version]
    platform_key = "darwin" if sys.platform == "darwin" else f"linux-{host_machine()}"
    if platform_key not in rec:
        raise ValueError(f"No prebuilt old-gcc {version} for host {platform_key}")
    asset, digest = rec[platform_key]
    dest = compiler_dir(version)
    if (dest / "cc1").is_file() and (dest / "cpp").is_file():
        return dest
    print(f"Downloading {asset}...")
    data = download(cfg["base_url"] + asset, digest)
    dest.mkdir(parents=True, exist_ok=True)
    with tarfile.open(fileobj=io.BytesIO(data), mode="r:gz") as tf:
        for m in tf.getmembers():
            if not m.isfile():
                continue
            name = Path(m.name).name
            out = dest / name
            out.write_bytes(tf.extractfile(m).read())
            if m.mode & 0o111 or name in ("cc1", "cc1plus", "cpp", "gcc"):
                out.chmod(0o755)
    if not (dest / "cc1").is_file():
        raise ValueError(f"Expected cc1 inside {asset}")
    return dest


def install_maspsx():
    cfg = TOOLCHAINS["maspsx"]
    script = maspsx_script()
    if script.is_file():
        return script
    print(f"Downloading maspsx ({cfg['commit'][:10]})...")
    data = download(cfg["url"], cfg.get("sha256"))
    dest = script.parent
    dest.mkdir(parents=True, exist_ok=True)
    with tarfile.open(fileobj=io.BytesIO(data), mode="r:gz") as tf:
        prefix = None
        for m in tf.getmembers():
            parts = Path(m.name).parts
            if len(parts) < 2:
                continue
            if prefix is None:
                prefix = parts[0]
            rel = Path(*parts[1:])
            out = dest / rel
            if m.isdir():
                out.mkdir(parents=True, exist_ok=True)
            elif m.isfile():
                out.parent.mkdir(parents=True, exist_ok=True)
                out.write_bytes(tf.extractfile(m).read())
                if m.mode & 0o111 or out.name == "maspsx.py":
                    out.chmod(0o755)
    if not script.is_file():
        raise ValueError("maspsx.py missing after extraction")
    return script


def install_permuter():
    cfg = TOOLCHAINS["decomp_permuter"]
    script = permuter_script()
    if script.is_file():
        return script
    print(f"Downloading decomp-permuter ({cfg['commit'][:10]})...")
    data = download(cfg["url"], cfg.get("sha256"))
    dest = script.parent
    dest.mkdir(parents=True, exist_ok=True)
    with tarfile.open(fileobj=io.BytesIO(data), mode="r:gz") as tf:
        for m in tf.getmembers():
            parts = Path(m.name).parts
            if len(parts) < 2:
                continue
            rel = Path(*parts[1:])
            out = dest / rel
            if m.isdir():
                out.mkdir(parents=True, exist_ok=True)
            elif m.isfile():
                out.parent.mkdir(parents=True, exist_ok=True)
                out.write_bytes(tf.extractfile(m).read())
                if m.mode & 0o111 or out.name == "permuter.py":
                    out.chmod(0o755)
    if not script.is_file():
        raise ValueError("permuter.py missing after extraction")
    return script


def check_binutils(paths):
    with TemporaryDirectory() as directory:
        work = Path(directory)
        (work / "probe.s").write_text(".text\n.set noreorder\nlh $v0, 0($v1)\nnop\njr $ra\nnop\n", encoding="ascii")
        (work / "probe.ld").write_text(
            "SECTIONS { .text 0x80010000 : { probe.o(.text) } /DISCARD/ : { *(*) } }", encoding="ascii"
        )
        run(paths["as"], *TOOLCHAINS["as_flags"], "-o", "probe.o", "probe.s", cwd=work, capture_output=True, text=True)
        run(paths["ld"], "-EL", "-T", "probe.ld", "-o", "probe.elf", "probe.o", cwd=work, capture_output=True, text=True)
        run(paths["objcopy"], "-O", "binary", "-j", ".text", "probe.elf", "probe.bin", cwd=work, capture_output=True, text=True)
        if (work / "probe.bin").read_bytes() != bytes.fromhex("00006284000000000800e00300000000"):
            raise ValueError("MIPS R3000A binutils smoke test produced unexpected bytes")
    return paths


def install_binutils(prefix=None):
    if prefix:
        paths = {tool: resolve_tool(prefix + tool) for tool in ("as", "ld", "objcopy")}
        for extra in ("objdump", "readelf"):
            try:
                paths[extra] = resolve_tool(prefix + extra)
            except ValueError:
                pass
        return check_binutils(paths)

    host = host_key()
    if sys.platform == "win32" and host_machine() == "arm64":
        host = "win32-x86_64"
    cfg = TOOLCHAINS["binutils"]
    suffix, digest = cfg["hosts"][host]
    version = cfg["version"]
    asset = f"binutils-mips-ps2-decompals-{suffix}"
    folder = TOOLS / "binutils" / version / host
    ext = ".exe" if sys.platform == "win32" else ""
    paths = {
        name: folder / f"mips-ps2-decompals-{name}{ext}"
        for name in ("as", "ld", "objcopy", "objdump", "readelf")
    }
    if not all(p.is_file() for p in paths.values()):
        print(f"Downloading {asset}...")
        data = download(
            f"https://github.com/decompals/binutils-mips-ps2-decompals/releases/download/{version}/{asset}",
            digest,
        )
        folder.mkdir(parents=True, exist_ok=True)
        stream = io.BytesIO(data)
        bundle = zipfile.ZipFile(stream) if ext else tarfile.open(fileobj=stream, mode="r:gz")
        with bundle, TemporaryDirectory(dir=folder) as tmp:
            work = Path(tmp)
            for path in paths.values():
                raw = bundle.read(path.name) if ext else bundle.extractfile(path.name).read()
                staged = work / path.name
                staged.write_bytes(raw)
                staged.chmod(0o755)
                staged.replace(path)
    return check_binutils({k: str(v) for k, v in paths.items()})


def install_objdiff():
    cfg = TOOLCHAINS["objdiff"]
    host = host_key()
    if host not in cfg["hosts"]:
        return None
    suffix, digest = cfg["hosts"][host]
    path = objdiff_path()
    if not path.is_file():
        asset = f"objdiff-cli-{suffix}"
        print(f"Downloading {asset}...")
        data = download(f"{OBJDIFF_URL}v{cfg['version']}/{asset}", digest)
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_bytes(data)
        path.chmod(0o755)
    verify(path.read_bytes(), digest, path.name)
    return str(path)


def main():
    parser = argparse.ArgumentParser(description="Extract verified TGM1 ROM and install native PS1 MIPS toolchain.")
    parser.add_argument("--rom", type=Path, required=True, help="Path to tgmj.7z, tgmj.zip, ate-05m.3h, MAIN.BIN, or directory")
    parser.add_argument("--all-compilers", action="store_true", help="Download all candidate old-gcc compilers for probing")
    parser.add_argument("--compiler", choices=TOOLCHAINS["old_gcc"]["compilers"], help="Override default compiler")
    parser.add_argument("--binutils-prefix", help="Use custom GNU binutils prefix instead of bundled binutils")
    args = parser.parse_args()

    extract_rom(args.rom)
    binutils = install_binutils(args.binutils_prefix)
    maspsx = install_maspsx()
    permuter = install_permuter()
    objdiff = install_objdiff()

    versions = (
        list(TOOLCHAINS["old_gcc"]["compilers"].keys())
        if args.all_compilers
        else [args.compiler or TARGETS["MAIN.BIN"]["compiler"]]
    )
    for ver in versions:
        install_old_gcc(ver)

    local = {
        "rom": str(args.rom.resolve()),
        "binutils": binutils,
        "maspsx": str(maspsx),
        "permuter": str(permuter),
        "objdiff": objdiff,
    }
    if args.compiler:
        local["compiler"] = args.compiler
    pending = LOCAL.with_suffix(".tmp")
    pending.write_text(json.dumps(local, indent=2) + "\n", encoding="utf-8")
    pending.replace(LOCAL)
    print(f"Setup complete. Wrote {LOCAL.relative_to(ROOT)}")


if __name__ == "__main__":
    try:
        main()
    except (OSError, ValueError, subprocess.CalledProcessError) as err:
        raise SystemExit(f"Setup failed: {err}")
