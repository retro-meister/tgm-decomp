"""Byte-level match check: link one compiled function in place and compare it with the original MAIN.BIN.

objdiff compares relocation symbols, so it reports a mismatch when splat left a %lo/%hi unsymbolized in the target
(for example after a jlabel, or when the %hi lives in a saved register) even though the linked bytes are identical.
This resolves our object's relocations to absolute addresses and compares the bytes directly.
"""

import re
import struct

from common import BASEROM, CONFIG, TARGETS

R_MIPS_32, R_MIPS_26, R_MIPS_HI16, R_MIPS_LO16 = 2, 4, 5, 6
_ADDR_NAME = re.compile(r"^(?:[A-Za-z]+_)([0-9A-Fa-f]{8})$")


def _symbol_table():
    table = {}
    for line in (CONFIG / "symbols.txt").read_text(encoding="utf-8").splitlines():
        m = re.match(r"^\s*([A-Za-z_.$][\w.$]*)\s*=\s*(0x[0-9A-Fa-f]+)\s*;", line)
        if m:
            table[m.group(1)] = int(m.group(2), 16)
    return table


def _resolve(name, table):
    if name in table:
        return table[name]
    m = _ADDR_NAME.match(name)
    return int(m.group(1), 16) if m else None


def _parse_elf(data):
    shoff, = struct.unpack_from("<I", data, 0x20)
    shentsize, shnum, shstrndx = struct.unpack_from("<HHH", data, 0x2E)
    secs = []
    for i in range(shnum):
        name, typ, _flags, _addr, off, size, link, info, _align, entsize = struct.unpack_from(
            "<IIIIIIIIII", data, shoff + i * shentsize)
        secs.append(dict(name=name, type=typ, off=off, size=size, link=link, info=info, entsize=entsize))
    strtab = secs[shstrndx]
    for s in secs:
        end = data.index(b"\0", strtab["off"] + s["name"])
        s["name"] = data[strtab["off"] + s["name"]:end].decode()
    return secs


def _symbols(data, secs):
    symtab = next(s for s in secs if s["type"] == 2)
    strtab = secs[symtab["link"]]
    out = []
    for i in range(symtab["size"] // 16):
        st_name, value, size, info, _other, shndx = struct.unpack_from("<IIIBBH", data, symtab["off"] + i * 16)
        end = data.index(b"\0", strtab["off"] + st_name)
        out.append(dict(name=data[strtab["off"] + st_name:end].decode(), value=value, size=size,
                        type=info & 0xF, shndx=shndx))
    return out


def linked_bytes_match(obj_path, func_name, func_addr, func_size, rodata_base=None):
    """True if our function links to the same bytes as MAIN.BIN, False if not, None if it cannot be decided.

    rodata_base: vram the function's own .rodata (its jump tables) is placed at, if it has any.
    """
    data = obj_path.read_bytes()
    secs = _parse_elf(data)
    syms = _symbols(data, secs)
    func = next((s for s in syms if s["name"] == func_name and s["type"] == 2), None)
    if func is None or func["size"] != func_size:
        return None
    text_idx = func["shndx"]
    text = secs[text_idx]
    start = func["value"]
    code = bytearray(data[text["off"] + start:text["off"] + start + func_size])

    table = _symbol_table()
    rel = next((s for s in secs if s["type"] == 9 and s["info"] == text_idx), None)
    relocs = []
    if rel is not None:
        for i in range(rel["size"] // 8):
            off, info = struct.unpack_from("<II", data, rel["off"] + i * 8)
            relocs.append((off, info & 0xFF, info >> 8))

    def sym_addr(idx):
        s = syms[idx]
        if s["type"] == 3:
            if s["shndx"] == text_idx:
                return func_addr - start
            if rodata_base is not None and s["name"] == ".rodata":
                return rodata_base
            return None
        if s["shndx"] == text_idx and s["name"]:
            return func_addr - start + s["value"]
        return _resolve(s["name"], table)

    pending_hi = []
    for off, typ, idx in relocs:
        if off < start or off >= start + func_size:
            continue
        pos = off - start
        base = sym_addr(idx)
        if base is None:
            return None
        word, = struct.unpack_from("<I", code, pos)
        if typ == R_MIPS_HI16:
            pending_hi.append((pos, base, word))
        elif typ == R_MIPS_LO16:
            lo = word & 0xFFFF
            lo = lo - 0x10000 if lo & 0x8000 else lo
            for hpos, hbase, hword in pending_hi:
                val = hbase + ((hword & 0xFFFF) << 16) + lo
                struct.pack_into("<I", code, hpos, (hword & 0xFFFF0000) | (((val + 0x8000) >> 16) & 0xFFFF))
            pending_hi.clear()
            val = base + lo
            struct.pack_into("<I", code, pos, (word & 0xFFFF0000) | (val & 0xFFFF))
        elif typ == R_MIPS_26:
            target = base + ((word & 0x3FFFFFF) << 2)
            struct.pack_into("<I", code, pos, (word & 0xFC000000) | ((target >> 2) & 0x3FFFFFF))
        elif typ == R_MIPS_32:
            struct.pack_into("<I", code, pos, (base + word) & 0xFFFFFFFF)
        else:
            return None
    if pending_hi:
        return None

    rom = (BASEROM / "MAIN.BIN").read_bytes()
    rom_off = func_addr - int(TARGETS["MAIN.BIN"]["vram"], 0)
    return bytes(code) == rom[rom_off:rom_off + func_size]
