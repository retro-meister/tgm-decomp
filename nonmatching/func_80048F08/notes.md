# func_80048F08

Best: 99.4%

# func_80048F08

Best: 99.40%

# func_80048F08 — item queue icons, best 99.40% (coordinator, 2026-12-09)

The instruction stream matches. The only diffs are a register rotation (target `type` in a1, `p` in a2, `side` in
a0; ours puts p in a1, k/type in a0, side in a2) and a splat-unsymbolized `lui a0,0x8007`, which is our
`%hi(D_80074824)`.

## What fixed it (59.47 -> 99.40)
- `drawn = 0;` inside `if (type != 0)`, not before it.
- `side = p->unk_34;` before `cnt[p->unk_34]++`, then `side ^= type - 1;` after the kind store. The target reads
  unk_34 for side before the cnt store and does the xor later.
- `k = node->unk_01; if (k != 0) { ... D_80074824[k - 1][0/1] ... }`, so the index is computed once, not reloaded
  after the u0 store.
- `func_8005018C(ot, s);` before `drawn = 1;`.

## Tried, no change
- u8/u32/s16/u16 k; s32/u32 side (worse); reusing `type` or `side` for k.
- All 120 orders of the type/side/s/p/k declarations: all 99.40%.
