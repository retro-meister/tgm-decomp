# Tetris: The Grand Master (`tgmj`) Decompilation

Byte-matching decompilation of **Tetris: The Grand Master** (Arika / Capcom, 1998 — Sony ZN-2 `coh3002c`, MAME set `tgmj`), targeting the main MIPS R3000A executable (`MAIN.BIN`). Supply your own retail `tgmj` ROM archive to build.

[![Main game C-match map](docs/progress-map-main.svg)](docs/progress-map-main.svg)

![Decompilation progress](docs/progress.svg)

## Status

As of 2026-12-09: **436 / 471** game functions done (**198,120 / 279,464 B**, 70.9%):

- 418 are byte-matching C in `src/`.
- 18 are confirmed hand-written assembly. They are logged with `promote.py --asm` and drawn in orange on the maps.
- The other 35 have their best draft and notes in `nonmatching/<func>/`. Ten of them score 99.6% or higher; what's left in those is register allocation.

## Building

Requires [uv](https://docs.astral.sh/uv/) and a verified `tgmj` ROM set (`tgmj.7z`, `tgmj.zip`, or extracted `ate-05m.3h`). Setup automatically extracts and verifies `MAIN.BIN` and downloads the native compiler (`old-gcc` `2.7.2-cdk`), `maspsx`, MIPS binutils, and `objdiff-cli`.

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

# Extract a function, draft C with m2c (using include/game.h context), or diff with objdiff-cli
uv run tools/match.py 0x80031068 --m2c
uv run tools/match.py 0x80031068 --c src/func_80031068.c

# Cross-reference callers/callees/symbols or dump data from MAIN.BIN
uv run tools/xref.py func rng_step
uv run tools/xref.py sym g_gravity_table
uv run tools/xref.py dump 0x80072c80 --fmt u16 -n 32

# Run decomp-permuter
uv run tools/permute.py 0x80031068 --c build/match/func_80031068/draft.c --stop-on-zero

# Promote a matched C function (updates splat.yaml, symbols.txt, verifies SHA-256 + objdiff, logs UTC timestamp)
uv run tools/promote.py 0x80031068 --name my_func --c build/match/func_80031068/draft.c

# Serve live progress treemap (add --tunnel to share via Cloudflare Tunnel)
uv run tools/live.py --tunnel

# Record progress snapshot and refresh README SVGs
uv run tools/progress.py --record --plot

# Splice rebuilt MAIN.BIN into build/mame/tgmj.zip for MAME testing
uv run tools/pack_rom.py
uv run tools/pack_rom.py --run
```

### Matching tools

```sh
# Side-by-side target | ours diff (r = register-only difference)
uv run tools/match.py 0x80031068 --c draft.c --sbs

# Register-allocation report: substitutions, GCC global-alloc priorities, stack/spill slots
uv run tools/regtrace.py 0x80031068 --c draft.c

# Instruction-order report: names the pass (source/sched1/sched2/dbr/reload/loop) that moved each insn
uv run tools/schedtrace.py 0x80031068 --c draft.c

# Try several spellings of one snippet in a single run
uv run tools/variants.py 0x80031068 --c draft.c --find 'a = b;' --alt 'b = a;'

# Copy a stalled draft and its notes into nonmatching/<func>/
uv run tools/stash.py func_80031068
```

`tools/cc1trace/build.sh` builds an instrumented `cc1` from the same CDK source. Its output is byte-identical, and its `-dS` dump logs every scheduler decision.

### How matches are checked

- **objdiff, then linked bytes.** `match.py` scores a draft with objdiff. Splat sometimes leaves a `%hi`/`%lo` pair unsymbolized in the target, and objdiff then reports a false mismatch. Whenever the score is below 100%, `tools/relocheck.py` resolves our object's relocations against `config/symbols.txt` and compares the linked bytes with `MAIN.BIN` directly. If they are identical, `match.py` prints `MATCH … (linked bytes identical …)`.
- **Full build.** `promote.py` always finishes with a full `ninja` build and a SHA-256 check of the whole executable.
- **Source rules.** Matched C may not use `asm`, `#pragma`, or `volatile` as a workaround (`promote.py` rejects them). The only inline asm allowed comes from header macros:
  - The PsyQ GTE macros in `include/gtemac.h`.
  - `BREAK(n)` in `include/common.h`, for the original's inline `break` instructions. maspsx encodes `break N` as `break N>>10, N&0x3FF`, so the target's `break 1` is written `BREAK(0x400)`.

PsyQ `libgpu` primitive macros (`setRGB0`, `setXY4`, `setUV4`, …) are in `include/psyq.h`. Shared game structs and globals are in `include/game.h`. `AGENTS.md` collects the matching rules and the compiler lessons learned so far.

## Target Summary

- **Hardware:** Sony ZN-2 (`coh3002c`, 100 MHz `CXD8661R` MIPS R3000A, 4 MB RAM, 2 MB VRAM)
- **Executable:** `MAIN.BIN` (`885,616 B`, loaded at `0x80010000`, `ate-05m.3h` @ `0x7888`)
- **Arika game `.text`:** `0x800100c4`–`0x8005446c` (471 functions, `279,464 B`)
- **Compiler & SDK:** PsyQ 4.2 (`gcc-2.7.2-cdk -O2 -G0` + `maspsx --aspsx-version=2.67`)
