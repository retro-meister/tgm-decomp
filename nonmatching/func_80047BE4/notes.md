# func_80047BE4

Best: 93.02%

# func_80047BE4 — best 93.02%

Draws the two per-player rows of `SprtSet2x3` sprites (D_80185850[frame]) plus their DR_TPAGEs,
then copies `D_80176938[i].unk_9A >> 11` into D_8013DA38 and runs the D_800748BC / D_801C1208 flag logic.

## Structure confirmed (all of these moved the score)
- `func_800491D0` must be called through an `s32`-returning prototype (target sign-extends the result with sll/sra into an `s16 n`; the matched src/func_800491D0.c returns `u8`, so the original caller probably had no prototype / an int one).
- `cnt = D_80172300.unk_0E[i]` must be an explicit local loaded before the inner loop (a call-crossing load can't be hoisted by loop.c).
- The inner body uses int copies `x = i; y = j;` made *inside* the inner loop (loop.c hoists `x` into s1, `y` sits in s0); this gives the target's `move s1,a1` and the `sll v0,s0,3` tpage index.
- The first `func_8005018C(ot, s)` call is duplicated in both arms of the `if (y < cnt)` (cross-jumping merges the jal; a0 setup stays per arm).
- Frame is 0x80: needs ~0x40 bytes of unused locals before the spill slots. `s32 buf[16];` (unused) gives the right frame size — **non-plausible filler**, kept in draft.c only to get the frame right; the original probably had some real local array/struct here.
- `D_80172300 + 0xE` is read as `u8 unk_0E[2]` (local `SceneState` view). This is the known pending interior-symbol case D_80172300 — size the scene struct in config/symbols.txt / game.h.

## Remaining blocker
Register allocation priority in the inner loop: target order is p(s2) > i*60(s3) > j(s4) > ot(s5) > row(s6) > i(s7) > cnt(s8); ours is i*60 > j > p > row > i > ot > cnt. Also `move a0,ot` lands late in the if-arm instead of first (target fills the `beqz` delay slot with it).

## Tried / ruled out
- `s` pointer vs direct `p->sprt[x][y].field` stores (91.5%), swapping clut/`s` order, `s->clut`.
- `x = i` before `cnt` load, x/y as s16, `j < cnt` instead of `y < cnt`, `tpage[i][j]`.
- Single call after the if/else (81–93%).
