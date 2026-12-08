# func_8004AC00

Best: 99.66%

# func_8004AC00 (stalled at 99.66%)

## Best plausible draft
`build/match/func_8004AC00/draft.c` — **99.66%** (74/74 insns aligned, 0 structural hunks)

## Exact blocker
- **Single register tie swap (`t4` <-> `t5`)**: `sx` (pseudo 88) and the hoisted `&D_801C3958` temp (pseudo 102) have identical GCC 2.7.2 global-alloc priority (`prio=625`, `refs=3`, `live=48`, `calls=0`). GCC breaks the tie by pseudo number (88 < 102), giving `t4` to `sx` and `t5` to `&D_801C3958`, whereas target has `&D_801C3958` in `t4` and `sx` in `t5`.

## What was tried and ruled out
- Putting `sx = x;` before `sp = ...` fixes `t4`/`t5` by lengthening `sx`'s live range, but shifts prologue scheduling (`0x0c..0x20`, 95.68%).
- Removing `sx` and using `x` directly (both `s16` and `s32`) fixes `t4`/`t5` but shifts `move t5, a0` earlier (`0x14` instead of `0x20`, 95.68% / 92.16%).
- Mutating `x`/`y` directly with `sx = x` gives the same 99.66% tie.
- Swapping `cy += 8; cx = sx;` doesn't change loop-carried live length and swaps two instructions (96.96%).
- Local `u16 *cnt = D_801C3958;` eliminates `84: move t3, t4` (95.41%).
- Splitting `sp = D_801797B0[D_80179770].unk_0000; sp += D_801C3958[D_80179770];` regresses to 88.24%.

## Permuter hit (2026-12-09)
- Score 0 with junk: `if (cx) { str++; cx += 8; } else { str++; cx += 8; }` at the loop tail. Ablation shows only this piece matters (decl swap, sp alias, v0 temp are noise).
- Remaining diff is a t4/t5 tie in global-alloc: `sx` (pseudo 88) and the hoisted sprite base temp (pseudo 102) both prio 625, so lower pseudo (sx) wins t4. The junk `if (cx)` changes cx refs/live enough to flip it.
- Tried without success: continue/for/else-if/switch loop shapes, sx dropped/s32/int/assigned later, cx/cy decl order, char local.
