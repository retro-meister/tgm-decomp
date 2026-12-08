"""Probe candidate old-gcc compilers and maspsx ASPSX versions against retail MAIN.BIN functions."""

from pathlib import Path
import struct
import subprocess
import tempfile

from common import BASEROM, TOOLCHAINS, require_local
from compile import compile_c

CASES = [
    (
        "rng_step",
        0x8001A9B8,
        0x2C,
        """
#include "common.h"

s32 rng_step(s32 *seed, s32 advance) {
    s32 val = *seed;
    val *= 0x41C64E6D;
    val += 12345;
    if (advance != 0) {
        *seed = val;
    }
    return (val >> 10) & 0x7FFF;
}
""",
    ),
    (
        "is_field_empty",
        0x8001A040,
        0x4C,
        """
#include "common.h"

typedef struct {
    u8 pad[0xBC];
    s16 field[22][12];
} FieldProbe;

s32 is_field_empty(FieldProbe *p) {
    s32 y, x;
    for (y = 1; y < 21; y++) {
        for (x = 1; x < 11; x++) {
            if (p->field[y][x] != 0) {
                return 0;
            }
        }
    }
    return 1;
}
""",
    ),
    (
        "matrix_identity",
        0x8003117C,
        0x2C,
        """
#include "common.h"

typedef struct {
    s16 m[3][3];
    s16 pad;
    s32 t[3];
} MatProbe;

void matrix_identity(MatProbe *mat) {
    s32 i;
    s32 *p = (s32 *)mat;
    for (i = 7; i >= 0; i--) {
        *p++ = 0;
    }
    mat->m[2][2] = 0x1000;
    mat->m[1][1] = 0x1000;
    mat->m[0][0] = 0x1000;
}
""",
    ),
    (
        "init_800_prims",
        0x8001A08C,
        0x70,
        """
#include "common.h"

typedef struct {
    u32 tag;
    u8 r, g, b, code;
    s16 x, y;
    u8 u, v;
    u16 clut;
} SprtProbe;

extern void func_80058998(SprtProbe *p);

void init_800_prims(SprtProbe *p) {
    s32 i;
    for (i = 0; i < 800; i++, p++) {
        func_80058998(p);
        p->r = 0x80;
        p->g = 0x80;
        p->b = 0x80;
    }
}
""",
    ),
]


def extract_text_bytes(obj_path, objcopy_bin):
    bin_path = obj_path.with_suffix(".bin")
    subprocess.run(
        [objcopy_bin, "-O", "binary", "-j", ".text", str(obj_path), str(bin_path)],
        check=True,
        capture_output=True,
    )
    return bin_path.read_bytes()


def compare_words(target, built):
    """Compare 32-bit MIPS words, excusing only JAL target field (0x03FFFFFF) since unlinked .o has 0."""
    n = min(len(target), len(built)) // 4
    matched = 0
    for i in range(n):
        tw = struct.unpack_from("<I", target, i * 4)[0]
        bw = struct.unpack_from("<I", built, i * 4)[0]
        if tw == bw:
            matched += 1
        elif (tw >> 26) == 3 and (bw >> 26) == 3:
            matched += 1
    total = max(len(target), len(built)) // 4
    return matched, total


def main():
    local = require_local()
    objcopy_bin = local["binutils"]["objcopy"]
    main_bin = (BASEROM / "MAIN.BIN").read_bytes()

    compilers = list(TOOLCHAINS["old_gcc"]["compilers"].keys())
    aspsx_versions = ["2.56", "2.67", "2.77", "2.81"]
    opt_levels = ["-O2", "-O1"]

    with tempfile.TemporaryDirectory() as tmp:
        tmp_dir = Path(tmp)
        for comp in compilers:
            for opt in opt_levels:
                for aspsx in aspsx_versions:
                    flags = [opt, "-G0", "-quiet", "-mcpu=3000", "-mgas", "-msoft-float"]
                    results = []
                    perfect = 0
                    for name, vram, size, code in CASES:
                        src = tmp_dir / f"{name}.c"
                        obj = tmp_dir / f"{comp}_{opt}_{aspsx}_{name}.o"
                        src.write_text(code, encoding="utf-8")
                        target = main_bin[vram - 0x80010000 : vram - 0x80010000 + size]
                        try:
                            compile_c(src, obj, compiler=comp, opt_flags=flags, aspsx_version=aspsx)
                            built = extract_text_bytes(obj, objcopy_bin)
                            m, t = compare_words(target, built)
                            results.append(f"{name}={m}/{t}")
                            if m == t and len(built) == len(target):
                                perfect += 1
                        except Exception as err:
                            results.append(f"{name}=ERR({type(err).__name__})")
                    if opt == "-O2" or perfect > 0:
                        print(f"{comp:10s} {opt:3s} aspsx={aspsx:4s} | {perfect}/{len(CASES)} exact | " + "  ".join(results))


if __name__ == "__main__":
    main()
