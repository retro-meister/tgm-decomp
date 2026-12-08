# func_8003A74C

Best: 95.74%

# func_8003A74C

Best: 95.74% (draft.c)

## Blocker
The first loop's induction variables. In the target, the address `&h->spr[0][i]` is computed into a fresh temp (`addiu v0,s0,20`) and used for the three colour stores. The struct copy reads `20(s0)`, and the loop ends with `move s0,v0`, so the colour pointer becomes the next iteration's base giv. Ours folds the offset into the stores (`sb s3,24(s0)`) and steps `s0 += 20`.

## Tried and ruled out
- `SPRT *s = &h->spr[0][i]` before or after the call, with colours via s and the copy via index or `*s`: 88-90%.
- A walking pointer `s = h->spr[0]; ...; s++`: 88.9%.
- Chained `r0 = g0 = b0` assignments: same 95.74%.
- The `D_8017230C` branch is solved as a `switch` with cases 0 and 6, followed by a common `y0 = 0x14`.
- The `s[16] = s[0]` form for the trailing copy is needed (it gives `0x140(a2)` addressing).

## Types
`{ s32 unk0; DR_TPAGE tpage[2]; SPRT spr[2][16]; }`. func_80058934 = SetSprt, func_80058A40 = SetDrawTPage(p, dfe, dtd, tpage).
