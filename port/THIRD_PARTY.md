# Third-party code used by the port

Copied in so the port builds offline. Only the files the build needs are here.

| Folder | What | Version | Licence | Source |
| --- | --- | --- | --- | --- |
| `miniz/` | zip reader | 3.1.2 | MIT (`miniz/LICENSE`) | https://github.com/richgel999/miniz |
| `chips/` | Z80 emulator (`z80.h`, unchanged) | commit `0949766` (2025-01-02) | zlib (stated at the top of the file) | https://github.com/floooh/chips |
| `lzma/` | 7z reader: the decoder files from the `C/` folder of 7-Zip (LZMA SDK) | 26.06 | Public domain (stated at the top of each file) | https://github.com/ip7z/7zip |

`miniz/miniz_export.h` is the header miniz's own CMake build generates.
To update, replace the files with the same ones from a newer release.

`src/qsound.c` is a C port of MAME's `src/devices/sound/qsoundhle.cpp` (superctr and Valley Bell, BSD-3-Clause); the licence text is at the top of the file.

## PsyZ (`psyz/`)

PsyZ (https://github.com/Xeeynamo/psyz, MIT, `psyz/LICENSE` and `psyz/decomp/LICENSE`) is copied in from upstream commit `00fb42e`, keeping its layout so its CMake paths still work. Only what the port builds is here: the `psyz/` library without its tests, `decomp/src` and `decomp/include`, the licences, the README and the porting guide. SDL is the one git submodule, at `psyz/external/SDL`, pinned to `release-3.4.20`; clone this repository with `--recursive`, or run `git submodule update --init` after cloning.

Changes made here (they were first commits on the fork `retro-meister/tgm-psyz`, branch `tgm`, which is kept but no longer used):
- `Psyz_VideoSetFrameRate`: a configurable NTSC frame rate (the board runs at 59.826 Hz).
- VRAM uploads and texel fetches wrap at the edges of VRAM, with the D3D12 fragment shader regenerated to match; presents are throttled in limitless mode.
- `Psyz_SetKromFont`: `Krom2RawAdd` reads glyphs from the board BIOS's own font.
- `Psyz_SpuWrite` takes the audio lock.
- `Psyz_SpuSetOutputGain`: the SPU's level in the board's mix.

To take a later upstream fix, diff upstream against `00fb42e` and apply what is needed here.
