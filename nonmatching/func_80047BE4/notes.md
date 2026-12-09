# func_80047BE4

Best: 99.12%

# func_80047BE4

Best: 99.12% (195/195 insns aligned, 0 body structural hunks)

## What fixed it (93.02% -> 99.12%)
- Changed `cnt` from `u8` to `s16` (`s16 cnt = D_80172300.wins[i];`), which gives `lbu v0, 14(v0)` + loop-hoisted `move s8, v0` at `0xa0` (+1.26%).
- Removed `SPRT *s;` local and used `setUV0(&p->sprt[x][y], D_8007480C[1][0], D_8007480C[1][1])`, `setRGB0(&p->sprt[x][y], ...)`, and `func_8005018C(ot, &p->sprt[x][y])` directly in both arms (+4.85%). This matches all 195 instructions 1-to-1 including `0xc8: move a0, ot`, `0x124: move a0, ot`, `0xb4: addu row, i*60, p`, `0xf4/0x134: addu a1, y*20, row`, and `0x118: sb v1, 13(a1)` in the jump delay slot.
- Note: `setUV0` is defined locally at top of `draft.c` (missing from `include/psyq.h`). `s32 buf[16];` filler for the 0x80 frame is still present from the previous draft.

## Exact remaining blocker (99.12% -> 100.0%)
- Only two 3-cycles in callee-saved register allocation (`global-alloc` priority order) remain:
  - `p` (`s4` -> `s2`), `i*60` (`s2` -> `s3`), `j` (`s3` -> `s4`)
  - `ot` (`s7` -> `s5`), `row` (`s5` -> `s6`), `i` (`s6` -> `s7`)
- In `rtl.lreg`, `p` (refs 12, live 83, prio 4337) and `ot` (refs 10, live 91, prio 3296) sit below `i*60` (5172) and `row` (4210) because `p` and `ot` are defined before `func_800491D0()` and live across the outer loop. Both need ~1.25x higher priority (e.g. shorter live range or extra refs) with identical instruction stream.
- Tried: `register` keyword on `p`/`ot` (no effect at `-O2`).

## Permuter hit output-105-1 (99.46%)
The gain comes entirely from `if (y) { D_8013DA38[i] = v; } else { D_8013DA38[i] = v; }` in the second loop. The `new_var` pointer it also adds changes nothing.
The identical arms keep `y` live past the first loop, which reshuffles the callee-saved registers. Only s6/s7 now line up with the target. The p/j/ot/offset registers are still rotated (s2↔s4, s3↔s2, s5↔s6, s6↔s5).
Looping the second loop over `y`, `x` or `j` instead of `i` is worse (90.5–99.0%). Saved as `hack_ify_99.46.c`.
