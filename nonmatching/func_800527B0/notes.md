# func_800527B0

Best: 99.29%

# func_800527B0 — best 99.29%

Inserts a new entry (grade, name, score, time, unk_0E) into the two 3-entry ranking tables
D_80170330 / D_80171198 at the position encoded in `n->rank` (bits 0-2 → pos = >>1, bits 4-6 → pos = >>5),
shifting lower entries down from a stack backup copy.

## Blocker
Register-only: the masked rank bits (`bits`) get `t0` in ours and `a3` in target; the block-copy
destination pointer (`&tmp`) gets `a3` in ours and `t0` in target. Everything else (all 182 insns) matches.
regtrace: copy ptr pseudos prio 11111 (5 refs / live 9) are allocated before `bits` (prio 4615), so
target `bits` must somehow be allocated first or the ptr kept off a3.

## Tried
- `s32 pos` variable before the loop (pos computed before `i = 0` → wrong order, 96.7%).
- pos inline in loop (`bits >> 1`) — u32 bits gives sltu; s32 gives sra. `(s32)(bits >> 1)` cast → 99.29%
  (saved as alt_cast.c).
- `for (i = 0, pos = bits >> 1; ...)` with `u8 pos` (current draft, no cast) → 99.29%.
- bits types u8/u16/s16/s32, declaration order, bitfield `rankA:3 / rankB:3` (reloads after struct copy, 92%),
  `if (n->rank & 7) { bits = n->rank & 7; ...` (98.16%), separate vars per half.
