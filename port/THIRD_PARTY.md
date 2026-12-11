# Third-party code

| Folder | What | Version | Licence | Source |
| --- | --- | --- | --- | --- |
| `miniz/` | zip reader | 3.1.2 | MIT | https://github.com/richgel999/miniz |
| `chips/` | Z80 emulator (`z80.h`) | `0949766` | zlib | https://github.com/floooh/chips |
| `lzma/` | 7z reader (LZMA SDK) | 26.06 | Public domain | https://github.com/ip7z/7zip |
| `psyz/` | PSY-Q SDK on SDL3 | `00fb42e` | MIT | https://github.com/Xeeynamo/psyz |

`src/qsound.c` is ported from MAME's `qsoundhle.cpp` (BSD-3-Clause).

SDL is a git submodule at `psyz/external/SDL`, so clone with `--recursive`.

The controls UI uses [RmlUi 6.2](https://github.com/mikke89/RmlUi/tree/6.2)
(MIT) and embeds its sample Lato Latin fonts (SIL Open Font License 1.1).
See [the UI license notices](ui/LICENSES.txt). CMake uses the system FreeType
or builds FreeType 2.13.3 under the FreeType License. Portions of this software
are copyright © 2024 The FreeType Project (www.freetype.org). All rights reserved.

## PsyZ changes

- Configurable shortcuts and an in-window overlay for the controls editor
- Configurable frame rate (the board runs at 59.826 Hz)
- VRAM wraps at the edges
- Kanji font read from the board BIOS
- SPU output gain and audio locking
