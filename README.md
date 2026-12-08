# Tetris: The Grand Master (`tgmj`) Decompilation

Byte-matching decompilation of **Tetris: The Grand Master** (Arika / Capcom, 1998 — Sony ZN-2 `coh3002c`, MAME set `tgmj`), targeting the main MIPS R3000A executable (`MAIN.BIN`). Supply your own retail `tgmj` ROM archive to build.

[![Main game C-match map](docs/progress-map-main.svg)](docs/progress-map-main.svg)

![Decompilation progress](docs/progress.svg)

## Building

Requires [uv](https://docs.astral.sh/uv/) and a verified `tgmj` ROM set (`tgmj.7z`, `tgmj.zip`, or extracted `ate-05m.3h`). Setup automatically extracts and verifies `MAIN.BIN` and downloads the native compiler (`old-gcc` `2.7.2-psx`), `maspsx`, MIPS binutils, and `objdiff-cli`.

```sh
uv run tools/setup.py --rom /path/to/tgmj.7z
uv run tools/configure.py
uv run ninja
```

### Common commands

```sh
# Rebuild and SHA-256 verify MAIN.BIN (incremental via Ninja)
uv run ninja

# Re-split & regenerate build.ninja + objdiff.json after editing splat.yaml or symbols.txt
uv run tools/configure.py

# Inspect unmatched function inventory and list next easiest candidates
uv run tools/inventory.py --next 20

# Extract a function, draft C with m2c, or diff a C draft with objdiff-cli
uv run tools/match.py 0x80031068 --m2c
uv run tools/match.py 0x80031068 --c src/func_80031068.c

# Record progress snapshot and refresh README SVGs
uv run tools/progress.py --record --plot

# Splice rebuilt MAIN.BIN into build/mame/tgmj.zip for MAME testing
uv run tools/pack_rom.py
uv run tools/pack_rom.py --run
```

## Target Summary

- **Hardware:** Sony ZN-2 (`coh3002c`, 100 MHz `CXD8661R` MIPS R3000A, 4 MB RAM, 2 MB VRAM)
- **Executable:** `MAIN.BIN` (`885,616 B`, loaded at `0x80010000`, `ate-05m.3h` @ `0x7888`)
- **Arika game `.text`:** `0x800100c4`–`0x8005446c` (471 functions, `279,464 B`)
- **Compiler & SDK:** PsyQ 4.2 (`gcc-2.7.2-psx -O2 -G0` + `maspsx --aspsx-version=2.67`)
