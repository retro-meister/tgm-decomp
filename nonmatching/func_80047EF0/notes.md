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

## 2026-12-09 BFM-lever pass (subagent): still 99.93%
- Merged-y version (`m.c`, 99.58%) differs only by the x/y s7/s8 swap. RTL refs (rtl.flow): y has 14 refs, x 18; weight 3 each (inner loop), so 42/54. y needs 15 refs, or x needs 16 or fewer, to win the order.
- Ref accounting per section: frame y = set, y0, y1, y+0x3D, lf2 y0 (5); tick y = set, y0, y1, y+0x1F (4; `y += 0x1F` becomes a new SI pseudo 224 and y dies); icon y = set, y-0x12 ×2, y0, y+0x38 (5). x: frame 5, tick 6 (two sets), icon 7.
- No change (all exactly 99.58%): x/y types (s16/u16 combos; s32/int/long/u32 → 91%), decl order, ternary vs if/else for icon x0 and tick x, `y = y + 0x1F`, `y = D[j].y + 0x3D` for the 3rd tick, y load before `ln =`.
- H.2 (REG_EQUIV live doubling) doesn't apply: x and y are multi-set, with no REG_EQUIV.
- Per-section x/y splits (frame/tick/icon, all 63 combinations, sp_*.c): best is the existing icon-y2 split at 99.93%.
- Copy-preference attempts (`y = D.y; y2 = y;` and similar) are dead copies that get removed: no change.
