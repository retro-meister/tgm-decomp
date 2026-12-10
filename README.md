# Tetris: The Grand Master Decompilation

Byte-matching decompilation and PC port of **Tetris: The Grand Master**.

[![Main game C-match map](docs/progress-map-main.svg)](docs/progress-map-main.svg)

![Decompilation progress](docs/progress.svg)

## Status

- All functions have been decompiled and are byte-macthing.
- 18 functions are confirmed hand-written assembly.
- All functions and data have been named.
- Game ported to macOS and Windows (only macOS has been properly tested currently).
- PC port supports runahead.

## Building

All builds need a `tgmj` ROM set (`tgmj.zip`, `tgmj.7z`, or a folder with the ROM files).

### PS1

Requires [uv](https://docs.astral.sh/uv/). Setup extracts and verifies `MAIN.BIN` and downloads the compiler, `maspsx`, MIPS binutils and `objdiff-cli`.

```sh
uv run tools/setup.py --rom /path/to/tgmj.7z
uv run tools/configure.py
uv run ninja
```

This builds `build/MAIN.BIN` and checks it matches the original.

### macOS

Requires the Xcode command line tools, CMake and Ninja (`brew install cmake ninja`).

```sh
git submodule update --init
cmake -S port -B build/port -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build/port
build/port/tgmj /path/to/tgmj.zip
```

### Windows

Requires CMake, Ninja and [llvm-mingw](https://github.com/mstorsjo/llvm-mingw) (`scoop install cmake ninja mingw-mstorsjo-llvm-ucrt`). MSVC can't build the game code.

```sh
git submodule update --init
cmake -S port -B build/port -G Ninja -DCMAKE_BUILD_TYPE=Release -DCMAKE_C_COMPILER=clang -DCMAKE_CXX_COMPILER=clang++
cmake --build build/port
build\port\tgmj.exe C:\path\to\tgmj.zip
```

## Target Summary

- **Hardware:** Sony ZN-2 (Arcade system based on the PS1)
- **Executable:** `MAIN.BIN` (`885,616 B`, loaded at `0x80010000`, `ate-05m.3h` @ `0x7888`)
- **TGM game .text:** `0x800100c4`–`0x8005446c` (471 functions, `279,464 B`)
- **Compiler & SDK:** `gcc-2.7.2-cdk -O2 -G0` + `maspsx --aspsx-version=2.67` + `PsyQ 4.1`
