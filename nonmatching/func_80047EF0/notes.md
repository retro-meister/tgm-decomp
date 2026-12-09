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

## 2026-12-09 retry (coordinator): still 99.93%
- greg dump: y2 (pseudo 89) is allocated after y (87) and doesn't conflict with it. s3 is free over y2's whole range: the only s3 users are block-local temps (148/149 in block 2, and 272 = j*8 shared by CSE between `D_800748C0[j]` and `&g->tpage0[j]`, which dies at the tpage0 call before y2 is set). For the target to give y2 s7, something live together with y2 must hold s3 (and s5/s6). Find what that is.
- Ruled out: one `y` everywhere with ternary/if spellings, load order and decl order (best 99.62%); y2 in the tick section (99.37%); y2 in the frame section (92.5%); a `GaugePos *pos` local for the icon section (99.93%, no change) or everywhere (90.8%); loading y2 before x (no change).

## regsim (2026-12-09)
`uv run tools/regsim.py 0x80047EF0 --c draft.c --want y2=s7`: the only single change that gives y2 s7 is a preference for s7 (no local value uses s7, so a copy can't give it). With one variable (`--merge 87+89 --want 87=s7 --want 88=s8`), y needs at least 45 refs (it has 42), or a live length of at most 107 (it has 119), or x's live length has to grow from 143 to at least 157. Load-placement variants of the single-y version didn't get there (best 99.60%).
