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

PsyZ is separate: it is the git submodule at `port/psyz`.
