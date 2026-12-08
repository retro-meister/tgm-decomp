# func_8002F850

Best: 98.83%

# func_8002F850 — CD-ROM test menu (best 98.83%, draft.c)

Debug "CD COMMAND" screen: CdInit-ish setup, then forever: pad edits a sector (step 1/100), cursor over 6
commands (CdRead2 / CdlPlay / CdlReadS / CdlSetMode / Play Channel / CdSearchFile); on 0x20 it does
CdIntToPos+CdlSetloc and runs the command; then prints PLAY SECTOR, ABSOLUTE SECTOR, SEARCH FILE, PLAY CHANNEL,
the command list, RESULT and CD STATUS bits (D_80072A90 names).

## Blockers
1. **Rodata string literals.** `name` (char[24]) is initialised by an inlined `strcpy(name, "TETBGM.BIN")`:
   the target copies 11 bytes with *word-aligned* loads (lw/lw/lh/lb) — only a STRING_CST gets that alignment.
   `"\\"` is likewise copied to 0x1F800000 with lb/sb and reused as a print argument, and `";1"` is used twice.
   The draft uses literals, so the only diffs there are relocations (`.rodata+N` vs `D_8006EEE8/EEF4/EEF8`).
   Struct-copy (`typedef struct { char s[11]; }`) gives lwl/lwr (alignment 1); `memcpy(name, D_8006EEE8, 11)`
   with `extern char D_8006EEE8[]` also lwl/lwr (saved as scratch attempt, 94.2%). Getting a 4-aligned extern
   would need `__attribute__((aligned(4)))` or a fake word type for the string — not tried as a final answer.
   Needs a coordinator decision on how literals in rodata should be handled.
2. **Register chain for the right column:** target keeps 0x50 in s7, sets the command-column y with a fresh
   `li s5,80`, then `s0 = s7` for RESULT and `s3 = s0` for the status column. Ours: `cy = y` gives `move s5,s7`,
   and the RESULT/status y is one variable (s3). Tried cy = 0x50 / chained / ordering, ry = 0x50, a separate
   sy = ry — all ≤ 98.83%.

## Confirmed spellings
- `step` is not a separate variable: the dev reuses `i` (`i = 1; if (D_801C2128[0] & 0x40) i = 100;`) — fixes s1/s2.
- Locals: `char name[24]; u8 result[8]; CdlFILE file; u8 filter[2]; u8 mode;` (frame 0x80).
- func_80069A50 = CdControl(com, param, result); func_80069EB0 = CdIntToPos; func_80069FB4 = CdPosToInt;
  func_8006C8B4(mode) = CdRead2; func_80055F5C = strcat.
