# func_80036304

Best: 99.68%

# func_80036304

- Best match: **99.68%** (`ours=1512 insns, target=1514 insns`).
- Almost the entire 6056-byte function matches byte-for-byte, including case 0, case 1 (primitive setup, field init loop, 32-byte `D_80073EC0` copy), all 7 `draw_text` loops, case 3, and both jump-table switches.
- Only two tiny differences remain:
  1. Case 1 start (`0x170..0x1c0`): target schedules `li a0, 1` before `lui v0, %hi(D_801711D4)` and hoists `lui s2, %hi(D_801769D2)` above `jal func_80059000` (using `s2` instead of `v1` at `0x1c0`).
  2. Replay pointer post-increment in case 2 (`0x91c..0x928`) and case 4 (`0x1408..0x1414`): target emits `lw v1, 528(s4); nop; move v0, v1; lhu a0, 0(v1); addiu v0, v0, 2; sw v0, 528(s4)` (1 extra `move v0, v1`), whereas ours reuses `v0` directly (`lw v0, 528(s4); nop; lhu a0, 0(v0); addiu v0, v0, 2; sw v0, 528(s4)`).
- Key findings that resolved structural diffs:
  - Return type is `s32` (implicit `int` with no return statement): keeping `$v0` live at the epilogue fixed 4 delay-slot differences (`0xa5c`, `0xa90`, `0xfd4`, `0x15b4`) in one shot (+0.42%).
  - `draw_text(char **t)` is a `static inline` helper using an indexed `for (i = 0; t[i] != NULL; i++)` loop with `0x78 + i * 10` (so `loop.c` hoists `lui %hi(D_801C0068)` before `strength_reduce` emits `move s0, a0; li s1, 120`, and `t++` after `if/else` puts `li a3, 8` in `jal func_8004AD28`'s delay slot).
  - `D_8007A4B0..D_8007A4F4` are individual `extern char **` globals (not a 2D array).
  - Declaring `extern u16 D_801C42C8[2];` gives `D_801C42C8[0]` `MEM_IN_STRUCT_P` (`/s`) so it aliases `D_801711D4->unk_60`, matching the replay input scheduling in both case 2 and case 4 (+0.69%).
  - `PieceSeq` (32-byte struct) copy to `(PieceSeq *)0x80200000` with `((PieceSeq *)0x80200000)->data[0]` matches both `D_80073EC0` and `D_80073F00` copies.
- What was tried and ruled out:
  - `s16 *` / `u8 *` / `u32` for `w->replayPtr`, separate `ptr` local, `u32 pad`, cast-lvalue post-increment, and separating `*w->replayPtr` from `w->replayPtr++` (none produced the extra `move v0, v1`).
  - Reordering `D_80176938[0].unk_9A = 2` relative to `D_801C2128[0] = 0`, `w->dirCnt = 0`, and `func_80059000(1)` (all regressed).
  - `s16` params for `func_8004AD28` (regressed -0.73%).
