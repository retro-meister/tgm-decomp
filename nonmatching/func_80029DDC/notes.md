# func_80029DDC

Best: 96.71%

# func_80029DDC — best 96.71% (draft.c)

Two-player "section/level-up" check (per-player: p->unk_62 level counter, p->unk_66 count, unk_4C,
D_800724D4/D_800724D8 = last seen unk_62 per player, D_801C1208 & 8 = mute/demo flag).

## Blocker
Control flow / delay-slot shape only, no register or type issues left:
- After `D_800724Dx = px->unk_62;` the `if (px->unk_62 >= other->unk_62) return px->unk_66; return 0;`
  in the two-player branch: target puts the `sw` into the delay slot of the bnez and branches to the
  shared `move v0,zero` at the end (0x428); ours fills the slot with a stolen `move v0,zero`.
- Target also steals `lui %hi(D_800724Dx)` into the delay slot of the `!(D_801C1208 & 8)` branch
  before the sound call (two luis); ours does not.
- Single-player P1 table path: target jumps to the shared 0x428 return-0 block (`j 428; sw`),
  ours materialises `move v0,zero` inline.

## Tried / ruled out
- `if (lv1 == 0 && lv2 == 0) return 0;` at top of the two-player branch is required (+2%).
- `D_80073CC2[lv] - 1` (not `D_80073CC4[lv-1]`) is required for the reloc.
- Single-player P2 must be `else if (p2->unk_66 < 9) {...; return p2->unk_66; }` (asymmetric with P1, target-confirmed).
- Falling through to the final `return 0` from the two-player P1/P2 paths changes register allocation (lv2 lives in s4) — wrong.
- Ternary `return (a >= b) ? x : 0;` for P1 only: 96.82% (asymmetric, not kept); both: 96.44%.
