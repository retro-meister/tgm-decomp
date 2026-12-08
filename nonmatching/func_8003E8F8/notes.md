# func_8003E8F8

Best: 99.86%

# func_8003E8F8 (99.86%)

## Blocker
Single instruction swap at `+0xe0` / `+0xe8` around `jal func_8005881C`:
- Target: `0xe0: sb a2, 36(s0)` (`p->u3 = 0x24`), `0xe4: jal func_8005881C`, `0xe8: sb v0, 37(s0)` (`p->v3 = 0xB8`).
- Ours: `0xe0: sb v0, 37(s0)` (`p->v3 = 0xB8`), `0xe4: jal func_8005881C`, `0xe8: sb a2, 36(s0)` (`p->u3 = 0x24`).

All other 81/83 instructions, frame size, registers, and scheduling match identically.

## What was tried and ruled out
- Putting `p->u3 = 0x24` between `p->v2 = 0xB8` and `p->v3 = 0xB8` prevents GCC 2.7.2 from reusing `v0 = 184` across `v2`/`v3` (emits two `li a2, 184` and moves `v2`/`u3` before `r0`, dropping to 93.67%).
- Putting `p->u3 = 0x24` before `p->v2 = 0xB8; p->v3 = 0xB8;` puts `sb a2, 36(s0)` before `sb v0, 29(s0)` and swaps `li a2, 36` / `li v0, 184` (97.30%).
- Putting `p->v2 = 0xB8; p->v3 = 0xB8; p->u3 = 0x24;` matches `0x9c: li v0, 184`, `0xa0: sb a2, 21(s0)`, `0xa4: li a2, 36`, and `0xdc: sb v0, 29(s0)` identically, leaving only the `u3`/`v3` swap at `+0xe0`/`+0xe8` (99.86%).
- Tested all RGB/XY/UV block orderings, `p->v3 = p->v2`, `p->u3 = p->u1`, `p->v2 = p->v0 + 0x22`, chained RGB assignment, and splitting UV assignments around RGB/XY.
- Note on types: `Task` fields at `+0x08`/`+0x0A` (`unk_08`/`unk_0A`) must be `s16` (currently `u16` in `include/game.h`) and coordinates `x0/y0/x1/y1` must be `s32` to emit `lh` instead of `lhu`.
