"""Repack built MAIN.BIN into a MAME-compatible tgmj.zip for emulator testing."""

import argparse
from pathlib import Path
import shutil
import subprocess
import struct
import tempfile
import zipfile

from common import BUILD, TARGETS, require_local, sha256_bytes

MAME_MEMBERS = [
    "ate-05m.3h",
    "ate-06m.4h",
    "atej_04.2h",
    "ate_02.2e",
    "ate-01m.3a",
    "m534002c-59.ic353",
    "dl-1425.bin",
    "cp10.ic652",
    "cp11",
]


def load_rom_members(rom_path):
    rom_path = rom_path.resolve()
    if rom_path.is_dir():
        return {m: (rom_path / m).read_bytes() for m in MAME_MEMBERS if (rom_path / m).is_file()}
    if rom_path.suffix.lower() == ".zip":
        with zipfile.ZipFile(rom_path) as zf:
            return {name: zf.read(name) for name in zf.namelist() if not name.endswith("/")}
    for tool in ("7zz", "7z"):
        exe = shutil.which(tool)
        if not exe:
            continue
        with tempfile.TemporaryDirectory() as tmp:
            subprocess.run([exe, "x", "-y", f"-o{tmp}", str(rom_path)], check=True, capture_output=True)
            return {p.name: p.read_bytes() for p in Path(tmp).iterdir() if p.is_file()}
    raise ValueError(f"Unable to read ROM archive {rom_path} (install 7zz/7z or use a .zip)")


def rom_directory_entry(rom, rom_offset):
    """Offset of MAIN.BIN's entry in the ROM file directory: name[0x18], address, size."""
    key = b"MAIN.BIN".ljust(0x18, b"\0") + struct.pack("<I", 0x1F000000 + rom_offset)
    at = rom.find(key)
    if at < 0:
        raise ValueError("MAIN.BIN directory entry not found")
    return at


def pack_mame_rom(main_bin_path, rom_path, out_zip):
    spec = TARGETS["MAIN.BIN"]
    main_bin = main_bin_path.read_bytes()

    members = load_rom_members(rom_path)
    rom5_name = spec["rom_member"]
    if rom5_name not in members:
        raise ValueError(f"{rom5_name} not found in {rom_path}")

    rom5 = bytearray(members[rom5_name])
    off_primary = int(spec["rom_offset"], 0)
    off_backup = int(spec["rom_backup_offset"], 0)
    entry = rom_directory_entry(rom5, off_primary)
    limit = off_backup - off_primary
    if len(main_bin) > limit:
        raise ValueError(f"MAIN.BIN too large for its ROM slot: {len(main_bin)} > {limit}")
    old_size = struct.unpack_from("<I", rom5, entry + 0x1C)[0]
    for off in (off_primary, off_backup):
        span = max(old_size, len(main_bin))
        rom5[off : off + span] = main_bin + b"\xff" * (span - len(main_bin))
    struct.pack_into("<I", rom5, entry + 0x1C, len(main_bin))
    members[rom5_name] = bytes(rom5)

    out_zip.parent.mkdir(parents=True, exist_ok=True)
    with zipfile.ZipFile(out_zip, "w", compression=zipfile.ZIP_DEFLATED) as zf:
        for name, data in sorted(members.items()):
            zf.writestr(name, data)

    rom5_sha = sha256_bytes(members[rom5_name])
    exact = rom5_sha == spec["rom_member_sha256"]
    print(f"Wrote {out_zip} (ate-05m.3h sha256={rom5_sha}, retail_exact={exact})")
    return out_zip


def main():
    parser = argparse.ArgumentParser(description="Splice built MAIN.BIN into a MAME-playable tgmj.zip.")
    parser.add_argument("--bin", type=Path, default=BUILD / "MAIN.BIN", help="Built MAIN.BIN path")
    parser.add_argument("--rom", type=Path, help="Original tgmj.7z/.zip or extracted ROM directory (defaults to local.json)")
    parser.add_argument("-o", "--output", type=Path, default=BUILD / "mame" / "tgmj.zip")
    parser.add_argument("--run", action="store_true", help="Launch MAME on the repacked ROM")
    args = parser.parse_args()

    local = require_local()
    rom_path = args.rom or Path(local["rom"])
    out_zip = pack_mame_rom(args.bin, rom_path, args.output)

    if args.run:
        mame = shutil.which("mame")
        if not mame:
            raise SystemExit("mame not found on PATH")
        subprocess.run([mame, "-rompath", str(out_zip.parent), "tgmj"], check=True)


if __name__ == "__main__":
    try:
        main()
    except (OSError, ValueError, subprocess.CalledProcessError) as err:
        raise SystemExit(f"ROM pack failed: {err}")
