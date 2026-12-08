# func_80011550

Best: 99.88%

# func_80011550

Best: 99.68%

# func_80011550 — player piece state machine (suggested name: player_update / PlayerStateMachine)

Best: 99.68% (draft.c; shared include/game.h, no local header needed)
(quoted include resolves to the draft dir first). Header diff vs include/game.h: see header.diff.

## Structure (switch on p->unk_25, jtbl_8006DE34, 118 entries; code order)
- prologue: flags 0x400000 (unk_62 < 100 || flags&0x40000000), 0x100000 game-over hook, 0x200000 -> state 0x6E
- 0     init: -> 10 (versus/config) or 0x5A (READY)
- 0x5A..0x60  READY/GO intro polys at fixed 0x801E4000 (POLY_FT4 [4][2]), 0x5D just ++
- 0x64  wait (ARE) -> 10
- 10    spawn piece: randomizer (history[4] 4-roll), IRS, initial gravity, 20G
- 0x14  active piece: rotate (func_8001910C) w/ kick, shift (func_8001965C DAS), gravity, lock delay unk_3C
- 0x1E  lock: line detection, score/combo, garbage copying (vs mode), item objects, -> 0x28 or 0x3C
- 0x28  line-clear delay; 0x32 collapse lines; 0x3C ARE
- 0x46/0x50/0x51 garbage rising (vs)
- 0x6E..0x75 game over sequence (grey-out rows, name entry/ranking, "GAME OVER" poly D_8012AF70)
- default/end: flags&0x10 -> unk_24 = 2 (shared tail)

## Key findings so far
- 0x801E4000 is a fixed-address work struct (lui/ori kept in s0 from the prologue = local `w`):
  `typedef struct { POLY_FT4 poly[2][2]; POLY_FT4 poly2[2][2]; } IntroWork;` (READY / GO sprites, [player][buffer]).
- uv/xy/rgb stores use libgpu macros on `&w->poly[pl][buf]` (address-of form), while `.tpage`/`.clut`
  and the buffer-copy lines are direct member stores (get_inner_reference form) -> different
  address association; this distinction is required.
- D_80200000 is NOT a symbol: it is the constant address `((u8 *)0x80200000)[p->unk_76]`
  (devkit RAM piece table). Only the relocation differs; splat's undefined_syms entry should be dropped.
- `for (j = 1, hit = 0; ...)` order in the line-detect loop flips global alloc so p gets s4 (as target).
- unk_9C must stay s16 with `s32 saved = p->unk_9C` inside the `(p->unk_9C & 0xF0) == 0x40` test.
- sound selection in 0x1E is calls-in-each-arm (cross-jumped), not a variable.

## Remaining blockers at 99.17% (no goto)
1. 0x14: unk_9A store scheduling; extra sra/move around `row = y >> 16` (target row=s1, steps=s2).
2. 0x1E: `li s0,1` lands in the bnez delay slot in target; register partition (i=s2, j=s1, hit=s0, col=s3, row=s5).
3. 0x32: `lines &= ~(1 << i); lines >>= 1;` split helps (+0.01); target still `sra` vs our `srl` (u32 lines; s32 lines = 97.93).
4. 0x73 timer: `p->unk_28 = 1` written in BOTH arms of the 0x100 test (+0.13, also fixes the D_801C1208 reload).
   Target then cross-jumps the two stores into one at the join (li a0,1 in both arms, store at .L80015100).
   Ours: sched1 hoists the arm-1 store above the `D_801C005C &= ~0x800` RMW (sched.c *_dependence: a struct store through
   a varying pointer never conflicts with a non-struct fixed scalar), so the tails differ and jump2 can't cross-jump.
   Declaring D_801C005C as an array (mem/s) fixes this site exactly (only v0/a0 reg diff) but breaks 0x74 (99.11 overall).
   A variable (`k = 1` both arms, `p->unk_28 = k`) lets CSE forward the value and drop the lhu reload (worse); u8/s16 types worse.
   Single store at the join folds in CSE (store 1; decrement is constant) and the block disappears in flow.
5. Register partition in 10 (speed/steps/-0x10000); renames/decl order no effect.

## Tools
- GCC source of the exact compiler: decompals/old-gcc release 0.14 `b18.tar.gz` (cdk-gcc-b18) + patches in that repo.
- `match.py --dump-rtl` per-pass dumps; pass order cse2 -> flow_analysis (no pass between).
- 0x73 poly: `poly->u0 = 0x70;` right after `poly->y0` (permuter hit, 99.17 -> 99.19).
- 0x73 GAME OVER poly: setXY4/setUV4/setRGB0 on `&D_8012AF70[i][0]` directly, direct .tpage/.clut stores, no `poly` local (99.19 -> 99.43; permuter hits pointed at this block).
- 0x14: the `D_801C2128[p->unk_34] & 0x20` check is outside the `(D_801859A0 & 2) && (... & 0x40)` if (target branch lands on it): 99.43 -> 99.49.
- 0x46: loops renamed outer j / inner n (99.49 -> 99.52). Remaining diff is mostly register partition: target i=s1, j=s0, steps=s2 in different sites; one var per pseudo, so the original reused variables differently per case (e.g. case 10 "i" is not the 0x32 "i").
- Variable-rename brute force (scratchpad renamer.py: per case region, rename each s32 local to every other, greedy, 16 threads): 99.52 -> 99.66. Names are now arbitrary (saved/bonus/row/j reused); what matters is which uses share a variable. Clean up names later by renaming whole variables consistently.
- Loop-level rename pass (renamer.py ... loop): 99.66 -> 99.67 (0x32 empty-row scan uses j).
- `long lines;` (permuter): fixes 0x32 sra. Note `s32 lines` (int) gives 98.60 but `long` gives 99.68: GCC 2.7 treats int/long differently in folding.
- Permuter junk hit `p->unk_34++; p->unk_34--;` between the D_801C005C RMW and `p->unk_28 = 1` in 0x73 confirms the cross-jump theory: any memory op there blocks the sched1 hoist.

## Scheduler trace findings (tools/cc1trace)
- 0x1E call setup: stores and arg loads all priority 1; schedule_select picks stores first (potential hazard), so args land before the stores. Target needs sh 0x28 not ready when args are placed.
- 0x73 timer: arm-1 RMW store has priority 2 (lw latency) vs timer store 1, so sched1 hoists the timer store and jump2 (after sched2) cannot cross-jump. `D_801C005C` as struct member fixes 0x73 exactly but breaks 0x74 (p->flags load must pass the D_801C005C store there, which needs scalar no-alias). Contradiction unresolved; the original must differ in 0x73 arm 1 somehow.

## Searches at 99.88 (no gain)
- Per-statement do-while(0) wrap scan (433 statements, one at a time): no improvement; 180 worse, rest neutral.
- Renamer (case + loop modes) on the 99.88 draft: no accepts.
- `SET_STATE(p, s, t)` do-while macro over the 5 adjacent unk_25/unk_28 pairs: neutral at 4 sites, worse at the 0x50/4 site (case 0x46) and all-sites 98.95. Without the 0x1E wrapper the plain draft is 99.78.
