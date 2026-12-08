# func_80047EF0

Best: 99.93%

# func_80047EF0 — 99.93% (stalled on one register)

Best plausible draft: `draft.c`.

## Blocker
- The icon section's y coordinate (`y2`, loaded from `D_800748C0[j].y`) lands in s3. The target keeps it in s7, the same register as `y` elsewhere.
- This is the only difference: 5 instructions at target offsets 0x428/0x434/0x450/0x4ec.

## Tried
- Reusing `y` for the icon section (99.58%). With one `y`, the pseudo ranks below `x` (prio 17647 vs 18881), so x and y swap s7/s8. The target has y→s7 and x→s8.
- Separate `x2` and `y2` in the icon section: 99.84%.
- Declaration order and s16/s32 for `y2`: no change.
- Reordering the x/y loads at the tick and icon sections: no gain.
- Splitting `y2` in the tick section: 90%.

## Key finds
- `sp->v0 = 0xDF;` must go inside both branches of the first icon's if/else. This took it from 98.52% to 99.93%.
- The original likely reused one `y` with some reference-count difference that makes y outrank x. Try changing the number of x/y references, for example how the icon x0 ternaries are written.
