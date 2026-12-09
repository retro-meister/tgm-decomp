# func_8004C7D0

Best: 99.86%

# func_8004C7D0

- Best match: **99.65%** (`ours=1042 insns, target=1042 insns, aligned=1042, structural hunks=0`).
- Every instruction in the 4264-byte function is structurally matched; only two register-allocation differences remain:
  1. `buf` (in cases 2, 3, 4) gets `s1` instead of `s6`, which shifts the hoisted loop constants in cases 3 and 4 (`s1/s3/s5` -> `s3/s5/s6`), and the case-0 outer loop counter `j` gets `s3` instead of `s6`. Reusing `buf` as `j` in case 0 raises `buf`'s priority to 3310 (above `s3`/`s5`'s 3111/2812), causing `buf` to take `s4` and `w` to drop to `s3` (99.26%).
  2. In cases 3 and 4, the local temps around `x = w->col * 0xE + D_8007499C[i] - 0x4D` allocate as `a0/v1/a1` instead of `a1/a0/v1/a2`.
- Key findings that resolved structural diffs:
  - `Work4C7D0` has `POLY_G4 poly[10]` (1D), `LINE_F3 line0[4]`, `LINE_F3 line1[4]`, `LINE_F3 trail[2][6]`, `DR_TPAGE tpage[2]`, `s16 col, cursorX, unk_35C`, `u8 unk_35E, unk_35F, unk_360, unk_361`.
  - Using `setRGB0` macro matches the `addiu` + `sb` store sequences for `line0`/`line1`/`trail`.
  - Clamping `w->col` uses a ternary expression; case 2's `if (w->unk_35C <= 0)` comes before `else`.
  - In cases 3 and 4, `s32 idx = buf * 5; idx += i;` prevents `loop.c` from hoisting `buf * 5` out of the 5-iteration loop (`n_times_set == 2` blocks hoisting `idx`, dropping `buf << 2` below the hoist threshold).
  - `(&w->trail[0][w->unk_35F])[1] = *l1;` matches the `addu v0, v0, s4` operand order at `0x8d8`/`0x96c`.
- What was tried and ruled out:
  - `POLY_G4 poly[2][5]` (emits `buf * 180` instead of `(buf * 5 + i) * 36`).
  - `s16`/`u16`/`u32` for `buf` and `x` (`s32` for both is best).
  - Separate block-scoped `vx` in case 3 (regressed slightly to 99.60%).
  - Putting `D_80185BC8->vy = 0x126` before `x = ...` (caused `D_8007499C` to schedule before `vz = 5`, dropping to 98.96%).

## Permuter hit (score 225 vs 375, 99.79%), NOT plausible
The only effective change: `extern u8 D_8007499C[]` -> `extern volatile u8 D_8007499C[]` (the permuter wrote `volatile char`).
Plain `char` scores 99.65%, `s8` 99.55%, `volatile s8` 99.38%. Only volatile helps, and D_8007499C is a constant
offset table, so this is a forbidden hack. Clue: volatile forces the `D_8007499C[i]` load to stay where it is written
(no CSE/motion). The target likely loads it at a different point than our `x = w->col * 0xE + D_8007499C[i] - 0x4D;`.
Try reading it into a local earlier or later, or splitting the expression, in cases 3/4.

## Permuter hit 2026-12-09: 99.65% -> 99.75%
Wrapping case 3's loop body from the first `gte_ldv0` through `D_80185BC8->vx = x;` in `do { ... } while (0);`
(a scheduling barrier, like the SOUND_CLEAR macro in func_80011550) gives 99.75%. That is now draft.c.
The original probably had a do-while(0) macro around that GTE sequence.

## Permuter hit 2: 99.75% -> 99.86%
In cases 3 and 4, `x = w->col * 0xE; x = x + D_8007499C[i] - 0x4D;` (two statements) instead of one expression.
(`x += ...` 99.59%, split into `+=` and `-=` 99.77%.) Remaining: s3/s6 for the case-5? loop counter around 0x270 and
a few temp swaps near 0xa9c-0xb5c.

## Permuter hit output-95-1 (99.91%)
`D_80185BC8->vy -= (i = task->timer * 0xE);` in case 3 scores 99.91% but clobbers the loop counter, so it's not valid C. Saved as `hack_i_reuse_99.91.c`.
The same assignment into x scores 99.91% too, but x is read again after it. Assigning into z1, idx or a fresh `dy` local gives 99.77–99.86%.
The remaining diffs in the hack are register swaps spread across the whole function (s6/s3, a2/v0, s1/s3 for D_80185BC8). The hit perturbs global-alloc order rather than fixing a real spelling.

## 2026-12-09: address-sharing check (after the func_8001DE14 fix)
- The s1→s3 diff at 0xb98 is the `gte_ldv0(D_80185BC8)` right after the case-3 `do { } while (0);`. The wrapper's NOTE_INSN_LOOP_END ends cse1's block, so after it we build a fresh `%hi(D_80185BC8)` (s1, plus `%lo`) instead of reusing the full-address register s3 as the target does. Without the wrapper (99.76%), 0xb98 uses s3 correctly, but the global registers reshuffle (buf s1→s6 and others; see regsim on that version).
- Every start/end placement of the wrapper across the loop body (301 variants): best 99.89% (wrapping from the second `gte_ldv0` through `D_80185BC8->vx = x;`); 0xb98 still wrong. That version is in build/match/func_8004C7D0/variant_best.c.
- So the target got the scheduling effect without a cse1 barrier at that point. Look for a different mechanism, for example a macro shape that doesn't end a cse block, or a different statement order.
