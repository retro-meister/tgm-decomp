# func_8003C40C

Best: 90.4%

# func_8003C40C — best 90.40% (draft.c)

Swirl/ring effect draw task (sibling of func_8003AE0C: Work = owner + POLY_G3 poly[32][2] + DR_TPAGE[2] + s16 cx, cy, ang[32]).
Builds 32 radius-modulated points in scratchpad 0x1F800000, then 32 POLY_G3 fans with optional colour fade.

## Key spellings found
- `tick` must be `tick = 0; if (!(D_801C1208 & 2)) tick = 1;` (gives andi/sltiu; `!x`/`== 0` give srl/xori).
- Declaration order matters for the HImode spill slots: tick (sp10) must be declared first, then cx (sp18), cy (sp20), amp (sp28).
- First loop uses a pointer `pt++`; second loop uses `((Point *)0x1F800000)[i]` constants.
- Fade stores use pointer arithmetic `(work->poly[i] + D_80179770)->r0` (different address association than the
  `work->poly[i][D_80179770].x0` stores/loads, as in the target). Fade is `c + (-c >> 3)`.
- `(s16)--task->unk_08 == 0` gives the sll test.

## Blocker (second loop)
- Target does NOT hoist the 0x1F800000 constant out of loop 2 (`lui t0` each iteration); ours hoists it into s4
  (loop.c movable threshold, as in func_80042F88).
- Target keeps the CSE'd poly address in s0 and cb in s4 (callee-saved) and loads r/g/b before computing the store
  address; ours uses caller-saved temps, so i*0x38/D*0x1C land in t0/a2 instead of a2/a3 and the spill reload reg
  becomes t1 instead of t0.
- fade: target `li a0,1` then `move s3,a0` after the if/else; ours assigns s3 directly.

## Tried
u8/s32/u32 colour locals, pt[] vs constant pointer in loop 2, p[D] / (*(poly+i))[D] / poly[i][D] store forms,
`c - (c >> 3)` (wrong semantics, worse).
