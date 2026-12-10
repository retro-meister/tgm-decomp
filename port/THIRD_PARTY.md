# Third-party code

| Folder | What | Version | Licence | Source |
| --- | --- | --- | --- | --- |
| `miniz/` | zip reader | 3.1.2 | MIT | https://github.com/richgel999/miniz |
| `chips/` | Z80 emulator (`z80.h`) | `0949766` | zlib | https://github.com/floooh/chips |
| `lzma/` | 7z reader (LZMA SDK) | 26.06 | Public domain | https://github.com/ip7z/7zip |
| `psyz/` | PSY-Q SDK on SDL3 | `00fb42e` | MIT | https://github.com/Xeeynamo/psyz |

`src/qsound.c` is ported from MAME's `qsoundhle.cpp` (BSD-3-Clause).

SDL is a git submodule at `psyz/external/SDL`, so clone with `--recursive`.

## PsyZ changes

- Configurable frame rate (the board runs at 59.826 Hz)
- VRAM wraps at the edges
- Kanji font read from the board BIOS
- SPU output gain and audio locking
