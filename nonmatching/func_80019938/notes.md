# func_80019938

Best: 95.49%

# func_80019938 — 95.49% (stalled)

Best plausible draft: `draft.c`. Frame size matches the target.

## Blocker
- In the target, reload spills arg1/arg2 and re-reads them via t9 from their incoming slots (0x2AC/0x2B0). The target still keeps s6–s8 in use through the face block.
- Ours keeps arg1/arg2 in s6/s8.
- The target loop puts the angle/dz in s6, the same register as the poly-loop counter `i`. This suggests the original reused `i` for the angle.

## Tried
- Reusing the params in the post-loop section (`arg2 -= 6; arg1 = 22 - arg1;`): 78.8% → 95.5%. This version is kept as draft.c.
- `arg2 *= 160`: 95.52%. Ruled out because it's more reuse.
- Parameter types other than s32: worse.
- Various `D_8007A0C8` index forms: no change. The target loads the base (lui) before the index.
- Declaration shuffles: no effect.

## Hacks
- `draft_hack.c` (87.03%) reuses the loop counter `i` the old way. It now scores below the clean draft.
- `draft_clean.c` is the original 78.77% starting point.

## Retry (wave 14)
The piece-type idea does not apply (this is the cube-explosion function, with no unk_9C). Re-checked: 95.49%. regtrace shows the same arg1/arg2 spill and t9 reload blocker. Not pursued further.
