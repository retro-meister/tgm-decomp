# Tetris: The Grand Master Decompilation

Byte-matching decompilation and PC port of **Tetris: The Grand Master**.

[![Main game C-match map](docs/progress-map-main.svg)](docs/progress-map-main.svg)

![Decompilation progress](docs/progress.svg)

## Status

- All functions have been decompiled and are byte-macthing.
- 18 functions are confirmed hand-written assembly.
- All functions and data have been named.
- Game ported to macOS, Windows, and Linux (only macOS has been properly tested currently).
- PC port supports runahead.

## PC controls

Press **F1** to open or close Controls. The game pauses while the menu is open.
Change the toggle under **Hotkeys → Controls**. Right-clicking the game always
opens the menu, even if the shortcut is unbound. Both players
have two keyboard slots and a gamepad button per action. The left stick
also moves the piece. The Hotkeys tab covers save/load, fast forward,
fullscreen, VRAM, test mode, service credit and quit.

- Click a slot and press the new key or button. Right-click a slot to clear it.
- Use Tab to change tabs, arrows to move, Enter to bind and Backspace to clear.
- If an input is taken, confirm the swap or press Esc to back out.
- **Save changes** (Ctrl+S or Cmd+S) applies the layout and saves it in
  `controls.cfg` beside the EEPROM. Esc cancels the current prompt or closes
  the editor without saving. The menu shortcut also closes without saving.
  **Reset all** restores defaults in the editor.

## Building

All builds need a `tgmj` ROM set (`tgmj.zip`, `tgmj.7z`, or a folder with the ROM files).

The PC port requires a C++17 compiler alongside the C compiler. CMake downloads
RmlUi on the first configure and fetches FreeType if it is not installed.
The PC executable includes the controls menu artwork.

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

### Linux

Requires clang, CMake, Ninja and SDL's build dependencies. On Ubuntu/Debian:

```sh
sudo apt install clang cmake ninja-build pkg-config libx11-dev libxext-dev libxrandr-dev libxcursor-dev libxi-dev libxss-dev libxtst-dev libxfixes-dev libxkbcommon-dev libwayland-dev libdecor-0-dev libegl-dev libdrm-dev libgbm-dev libasound2-dev libpulse-dev libpipewire-0.3-dev libudev-dev libdbus-1-dev
```

```sh
git submodule update --init
cmake -S port -B build/port -G Ninja -DCMAKE_BUILD_TYPE=Release -DCMAKE_C_COMPILER=clang -DCMAKE_CXX_COMPILER=clang++
cmake --build build/port
build/port/tgmj /path/to/tgmj.zip
```

### Windows

Requires CMake, Ninja and [llvm-mingw](https://github.com/mstorsjo/llvm-mingw) (`scoop install cmake ninja mingw-mstorsjo-llvm-ucrt`). Works on x64 and ARM64. MSVC can't build the game code.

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
