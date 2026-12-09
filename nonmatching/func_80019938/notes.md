# func_80019938

Best: 95.99%

# func_80019938 — 95.99% (stalled)

Best plausible draft: `draft.c` (95.99%). Frame size matches the target, and the face-setup block and face loop are identical except for `i`'s register.
It copies `x = arg2; y = arg1;` at the top, computes `x = ((x - 6) * 14 + 7) << 16; y = (y * 14 + 7) << 16;` after the face loop, then `dz = (arg2 - 6) * 160; dx = FA5C(dz) * 12; dz = FB2C(dz) * 40;` and uses `(22 - arg1)` twice. The `dz` reuse makes the target's s6 = (arg2-6)*160 / dz pattern appear.

## The blocker
- Target: arg1 and arg2 never get a hard reg. The prologue stores them (`sw a1,684` / `sw a2,688`) and the code after the loop reads them from there through t9 (x-6, y, 22-arg1). There is NO `move sX,aN` at the top.
- Even so, s7 and s8 are taken throughout the face-setup block (block 6) and the face loop, though nothing there references them. That is why block-6 temps 211 and 222 spill and the frame is 0x2a8. After the loop, s7 = y and s8 = x, and i = s6 = dz.
- Diagnostic proof: if x and y are **used uninitialised** (so they are live from function entry with no code), we get 97.06% with x in s8 and block 6 identical (`variant_best.c`, or v2.c with `x = ((x - 6)...)`, `y = (y * 14 ...)` and no top copies). That version is semantically wrong and NOT plausible, so it is a hack only. It still differs because x-6 and y read the s-reg instead of the stack, and i/y swap s6/s7.
- So the original keeps two pseudos in s7/s8 live across block 6 without emitting any code, and still reads the params from their home slots. I could not find a plausible C construct that does this. Dead copies (`x = arg2;`, `x = 0;`) are deleted by flow and free the regs again (87%).

## Tried and ruled out
- Old draft with param reuse (`arg2 -= 6; arg1 = 22 - arg1;`): 95.49%.
- No copies, params used directly (`(arg2-6)` CSE): 75.7%, or 87.1% with the `dz = (arg2-6)*160` reuse. Here the frame shrinks by 16 because s7/s8 are free in block 6.
- Separate `col/row` copies used everywhere: 85.1%. With copies at the top only and x/y uninitialised (dead copies): 97.06%, the same as the uninit hack.
- Using the params themselves as x/y: 93.3%. `arg2 -= 6` forms: 95.6%. Reordering the `x = arg2; y = arg1;` copies: 95.64%. A single copy plus one uninit var: 96.9% (hack).

## Ideas not yet tried
- A plausible source of "live without code": a DImode/partially-set variable, or dead code that is only removed after flow (jump2 after reload). These are speculative.
- Permuter, starting from `draft.c`.

## Barrier scan (2026-12-09)
An empty `do { } while (0);` after `f->poly[0].tag = -1;` scores 95.99% -> 96.13%.
