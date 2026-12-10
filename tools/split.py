import argparse
import copy
import fcntl
import hashlib
import json
from pathlib import Path
import re
import shutil
import subprocess
import sys
import yaml

from common import BASEROM, ROOT, TARGETS, run, verify

SYMBOL_RE = re.compile(r"^\s*([A-Za-z_][A-Za-z0-9_]*)\s*=\s*(0x[0-9a-fA-F]+|\d+)\s*;(.*)$")
SIZE_RE = re.compile(r"\bsize:(0x[0-9a-fA-F]+|\d+)\b")
INSN_LINE_RE = re.compile(r"^(\s*/\* [0-9A-Fa-f]+ ([0-9A-Fa-f]{8}) ([0-9A-Fa-f]{8}) \*/\s+)(.+)$")
NON_MIPS1_OPS = {
    "tltu", "tlt", "tge", "tgeu", "teq", "tne", "movz", "movn",
    "dsra32", "dsll32", "dsrl32", "daddu", "dsubu", "daddiu", "ld", "sd",
}
# Embedded raw data words inside .text (handwritten table before fixed_mul, raw word in GTE asm, Sony lib_id)
RAW_TEXT_WORD_RANGES = (
    (0x80051A68, 0x80051A80),
    (0x80051C2C, 0x80051C30),
    (0x800631DC, 0x800631E4),
)


def is_raw_text_word(addr):
    return any(lo <= addr < hi for lo, hi in RAW_TEXT_WORD_RANGES)


def fix_non_mips1_words(folder):
    """Replace embedded data words and non-MIPS1 opcodes in .text with exact .word directives."""
    for path in sorted((folder / "asm").rglob("*.s")):
        lines = path.read_text(encoding="utf-8").splitlines()
        changed = False
        for i, line in enumerate(lines):
            m = INSN_LINE_RE.match(line)
            if not m:
                continue
            prefix, addr_hex, raw_hex, body = m.groups()
            addr = int(addr_hex, 16)
            op = body.strip().split(None, 1)[0]
            if is_raw_text_word(addr) or op in NON_MIPS1_OPS:
                raw = int.from_bytes(bytes.fromhex(raw_hex), "little")
                lines[i] = f"{prefix}.word      0x{raw:08X}"
                changed = True
        if changed:
            path.write_text("\n".join(lines) + "\n", encoding="utf-8")


def fix_linker_script(folder):
    """PSX sections (.text/.rodata/.data) are 4-byte aligned, not 16-byte aligned."""
    ld_path = folder / "main.ld"
    text = ld_path.read_text(encoding="utf-8")
    fixed = text.replace(". = ALIGN(., 16);", ". = ALIGN(., 4);")
    if fixed != text:
        ld_path.write_text(fixed, encoding="utf-8")


def config_dir(name="MAIN.BIN"):
    return ROOT / "config"


def splat_yaml_path(name="MAIN.BIN"):
    return config_dir(name) / "splat.yaml"


def symbols_path(name="MAIN.BIN"):
    return config_dir(name) / "symbols.txt"


def split_dir(name="MAIN.BIN"):
    return ROOT / "build" / "split"


def load_splat_config(name="MAIN.BIN"):
    return yaml.load(splat_yaml_path(name).read_text(encoding="utf-8"), Loader=yaml.CSafeLoader)


def load_symbols(name="MAIN.BIN"):
    cfg = load_splat_config(name)
    symbols = {"_gp": (int(cfg["options"]["gp_value"]), None)}
    for line in symbols_path(name).read_text(encoding="utf-8").splitlines():
        m = SYMBOL_RE.match(line)
        if not m:
            continue
        sym_name, addr_str, rest = m.groups()
        sz_m = SIZE_RE.search(rest)
        size = int(sz_m.group(1), 0) if sz_m else None
        symbols[sym_name] = (int(addr_str, 0), size)
    return symbols


def target_units(name="MAIN.BIN"):
    cfg = load_splat_config(name)
    symbols = load_symbols(name)
    by_addr = {addr: (sym, sz) for sym, (addr, sz) in symbols.items() if sym != "_gp"}
    main = next(seg for seg in cfg["segments"] if isinstance(seg, dict) and seg.get("name") == "main")
    file_addr = int(main["vram"]) - int(main["start"])
    src_path = Path(cfg["options"].get("src_path", "src"))
    subs = main["subsegments"]
    units = []
    for i, sub in enumerate(subs):
        if not (isinstance(sub, list) and len(sub) >= 3 and sub[1] == "c"):
            continue
        offset = int(sub[0])
        addr = file_addr + offset
        stub = sub[2]
        source = (src_path / f"{stub}.c").as_posix()
        sym_name, sym_size = by_addr.get(addr, (Path(stub).stem, None))
        next_offset = int(subs[i + 1][0]) if i + 1 < len(subs) else offset
        span = next_offset - offset
        units.append({
            "name": sym_name,
            "stub": stub,
            "source": source,
            "address": addr,
            "size": sym_size if sym_size is not None else span,
            "span": span,
        })
    return units


OFFSET_RE = re.compile(r"^\s*(\w+)\s*=\s*(\w+(?:\s*[-+]\s*(?:0x[0-9A-Fa-f]+|\d+))?)\s*$")


def symbol_offsets_path(name="MAIN.BIN"):
    return config_dir(name) / "symbol-offsets.txt"


def apply_symbol_offsets(name, folder):
    """Write each address in config/symbol-offsets.txt as its expression in the asm splat wrote."""
    path = symbol_offsets_path(name)
    if not path.is_file():
        return
    exprs = {}
    for line in path.read_text(encoding="utf-8").splitlines():
        m = OFFSET_RE.match(line)
        if m:
            exprs[m.group(1)] = m.group(2)
    if not exprs:
        return
    word_re = re.compile(r"\b(" + "|".join(map(re.escape, exprs)) + r")\b")
    for asm in (folder / "asm").rglob("*.s"):
        text = asm.read_text(encoding="utf-8")
        new = word_re.sub(lambda m: exprs[m.group(1)], text)
        if new != text:
            asm.write_text(new, encoding="utf-8")


def write_symbols_ld(name, folder):
    lines = []
    for line in symbols_path(name).read_text(encoding="utf-8").splitlines():
        m = SYMBOL_RE.match(line)
        if m:
            sym_name, addr_str, _ = m.groups()
            lines.append(f"{sym_name} = {int(addr_str, 0):#x};")
    out = folder / "symbols.ld"
    out.write_text("\n".join(lines) + "\n", encoding="ascii")
    return out


def splat_versions():
    import spimdisasm
    import splat
    return f"{splat.__version__}:{spimdisasm.__version__}"


def split(name="MAIN.BIN", force=False):
    target = TARGETS[name]
    verify((BASEROM / name).read_bytes(), target["sha256"], name)
    yaml_text = splat_yaml_path(name).read_text(encoding="utf-8")
    sym_text = symbols_path(name).read_text(encoding="utf-8")
    if symbol_offsets_path(name).is_file():
        sym_text += symbol_offsets_path(name).read_text(encoding="utf-8")
    fp = hashlib.sha256(
        (splat_versions() + "\n" + yaml_text + "\n" + sym_text + Path(__file__).read_text(encoding="utf-8")).encode("utf-8")
    ).hexdigest()
    folder = split_dir(name)
    folder.mkdir(parents=True, exist_ok=True)
    lock_path = folder / ".split.lock"
    with lock_path.open("w", encoding="utf-8") as lock_fh:
        fcntl.flock(lock_fh.fileno(), fcntl.LOCK_EX)
        state = folder / "split-state.json"
        if not force and state.is_file() and (folder / "main.ld").is_file() and (folder / "symbols.ld").is_file():
            try:
                if json.loads(state.read_text(encoding="utf-8")).get("fingerprint") == fp:
                    return folder
            except (OSError, ValueError):
                pass

        for stale in ("asm", "assets", "objects", ".splat_cache"):
            p = folder / stale
            if p.is_dir():
                shutil.rmtree(p)
            elif p.is_file():
                p.unlink()

        run(sys.executable, "-m", "splat", "split", splat_yaml_path(name).relative_to(ROOT), cwd=ROOT)
        fix_non_mips1_words(folder)
        fix_linker_script(folder)
        apply_symbol_offsets(name, folder)
        write_symbols_ld(name, folder)
        state.write_text(json.dumps({"fingerprint": fp}, indent=2) + "\n", encoding="utf-8")
        return folder


def main():
    parser = argparse.ArgumentParser(description="Split verified MAIN.BIN with Splat.")
    parser.add_argument("--force", action="store_true")
    args = parser.parse_args()
    folder = split("MAIN.BIN", force=args.force)
    print(folder.relative_to(ROOT))


if __name__ == "__main__":
    try:
        main()
    except (OSError, ValueError, subprocess.CalledProcessError) as err:
        raise SystemExit(f"Split failed: {err}")
