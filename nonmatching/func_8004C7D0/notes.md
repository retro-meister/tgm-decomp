# func_8004C7D0

Best: 99.95%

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

## 2026-12-09 BFM-lever pass (subagent)
- Key finding: `nobar.c` (no do-while, 99.76%) has the right *scheduling* at 0xb40–0xb5c and the right s3 use at 0xb98. All its remaining diffs are a callee-saved rotation: buf s1 (target s6), %hi(D_80185BC8) s3 (s1), &D_80185BC8 s5 (s3), 709/878 s6 (s5), and case-0 j s3 (s6), plus the a9c/dfc a2 temp. So the do-while barrier is a regalloc perturbation, not the real structure; the no-barrier form is closer to the original.
- regsim on nobar (`nb.c`): `refs 85(buf) 17->15` or `live 85(buf) 276->414` gives exactly the target registers for the case-3/4 pseudos (buf=s6, 636/813=s1, 635/812=s3, 709/878=s5). The refs are 5 in case 2 (set, buf*3 sll+addu, preheader buf*9 sll+addu) and 6 in each of cases 3/4 (set, buf*5 in the loop at weight 2, tpage[buf]). Two fewer refs or 1.5× the live length is needed. j=s6 still needs a separate fix (only `pref j:s6` gives it).
- Tried: a separate variable per case for buf: case 2 99.22% (changes case-2 scheduling), case 3 99.81%, case 4 99.81% (rotation persists); `l1 = l0 + 1` 94.7%. Merging buf+j makes it worse (regsim). The address-CSE spelling levers (C0366, §H diamond) don't apply once nobar is the base: 0xb98 is already right there.
- Next idea: find a spelling of the case-2/3/4 buf uses that drops two flow refs without changing code, or that sets buf earlier so it lives longer.

## 2026-12-09 tools/dowrap.py: 99.86% -> 99.95%
Wrapping the `do {` … `} while (0);` block at draft lines 235–249 in a second, outer `do { } while (0);` gives 99.95%. That is the case 2/3 GTE block, so it now sits inside two nested empty loops. A second round of single wraps doesn't improve it.
Remaining diffs:
- j (case 0, 2-iteration outer loop) is in s3; the target has s6.
- One temporary at 0xa9c/0xaa0: ours `sll a2,v0,1; addu v1,a2,v1`, target `sll v0,v0,1; addu v1,v1,v0`.
