# func_80011550

Best: 100.0%

# func_80011550

Best: **99.99%** (shows as 100.00%). Only 3 instructions differ, all in case 0x73 (`li a0,1` vs `li v0,1`, register only).

## Pass 3 (2026-12-09): 0x1E call site fixed with plain C, no do-while wrapper
- 0x1E: `p->unk_25 = 0x28; p->unk_28 = 0x28;` then `if (lines == 4) { p->unk_4C = lines; func_8003F028(0, 6, -1); p->flags |= 0x20; } else { <same> } break;`.
  The identical arms give a basic-block boundary between the timer stores and the call at sched1 time (li/sb/li/sh in one block, then sw/args/jal/flags
  in each arm). jump2 then cross-jumps the arms and deletes the branch. Each arm must hold the whole tail including `p->flags |= 0x20`: with the flags
  load/store in the same block as the call, the store hazard makes the scheduler put `sw lines` last (target `a0 a1 a2 sw jal`). Arms of `sw + call` only
  give `sw a0 a1 jal(a2)`. Any condition works (`lines == 4`, `p->unk_98 != 0`, `D_801C1208 & 8` all give the same code). `lines == 4` was picked as the most
  plausible (a tetris sound whose two calls ended up identical). The old single-site `do { } while (0)` wrapper is gone. Backup: draft_9999.c.
- New tool: `uv run tools/latrace.py <c> [--block N] [--grep PSEUDO] [--rtl base]` prints local-alloc's per-block qty order, birth/death, refs, priority
  and the register chosen (tools/cc1trace/lalloc-trace.patch, built into .tools/cc1trace/cc1). Map pseudos to insns with `--rtl` and rtl.lreg.

## 0x73 blocker, narrowed down with latrace (still open)
- Every other SOUND_CLEAR_800 site in this function is a 3-qty block and comes out `lui v0 / lw v1 / li a0` (hi first). The 0x73 arm-1 target
  `lui a0 / lw v0 / li v1` is the priority order val(40000), mask(40000), hi(15000). Only qsort (4 or more qtys) or a 2-qty block (hi not local) produces it.
  local-alloc.c's 3-qty hand sort always puts q0 (hi, born first) first.
- With the constant local in arm 1 (current draft), arm 1 has 4 qtys and the RMW is right, but the constant (born after the sw, pri 10000) gets v0
  because v0/v1 are free there. A local constant can only get a0 if v0 and v1 are busy over its range, and nothing in the block holds them.
- So in the original the constant is not a plain local of arm 1 (a function-wide variable, or a pseudo reload rematerializes into a spill register),
  and arm 1 has a 4th local qty or a non-local hi. No plausible C was found for either. Tried this pass: struct-cast RMW in arm 1 (no change), single store
  at the join (-0.23, CSE folds `--p->unk_28`).

# func_80011550: player piece state machine (suggested name: player_update)

Best: **99.95%** (draft.c). Same as draft.c but without the 0x1E do-while wrapper (see below): 99.85% (draft_nowrap.c).
Backups: draft_9988.c (start of this pass), draft_9990.c, draft_9994.c, draft_9995.c (= draft.c).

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

## What changed in the 99.88 -> 99.95 pass
All changes are variable partitioning or statement form. GCC gives each C variable one pseudo, so which uses share
a variable decides global-alloc priority (floor_log2(refs)*refs/live) and the coloring. A global-alloc simulator
over rtl.greg (refs, live length, conflicts) was used to predict merges before compiling them.
- Item-object sites in 0x1E use separate variables `obj`, `obj2`, `obj3`, `obj4` (line-clear loop / type 8 arg 0 /
  type 8 arg 1 / D_801C0068.unk_13 branch). Fixes the diff-2 registers.
- Case 10: `for (k = 0, count = 0; k < 4; k++)` (comma init) instead of `count = 0;` before the loop. Fixes diff 3.
- Whole-function merges `saved` -> `i` and `steps` -> `i`, plus `hit` -> `n` in 0x1E (both loops). These fix the 0x1E
  allocation (diff 1) and the `li s0,1` delay-slot steal. The delay slot needed s0 not to be live at the label:
  reorg's mark_target_live_regs only kills a register on a REG_DEAD note.
- Declaration order `s32 col; s32 bonus;` (col first). Fixes a ties-by-pseudo-number case in global alloc.
- 0x73: `k = D_801C1208; if (!(k & 3)) { if (!(k & 0x100)) ...`. This is the same variable as case 10's loop counter,
  which gets a1 as in the target.

## Remaining diffs (all at 99.95)
1. 0x1E call site (0x32d8-0x32e4): the target has `sh 0x28 -> unk_28` as the first insn after the arguments, with `sw lines -> unk_4C`
   free to sink. The draft uses `p->unk_25 = 0x28; do { p->unk_28 = 0x28; p->unk_4C = lines; func_8003F028(0, 6, -1); } while (0);`,
   a single-site wrapper that is NOT plausible as written (+0.10 over plain statements). It may stand for a lost macro (for example a
   `SET_TIMER`-like do-while macro) but no such macro is used anywhere else. An equivalent: `do { p->unk_25 = 0x28; } while (0);`
   then plain statements. No natural C was found. The plain form also changes jump2 cross-jumping with case 10's call tail.
2. 0x73 (0x3b94/0x3bac/0x3bb0): the target's `li a0,1` (x2) / `sh a0` versus our v0. This is understood but unsolved:
   - Both arms store `p->unk_28 = 1` (a single store at the join lets CSE fold `--p->unk_28 == 0` and drops the block, -0.23).
     Each arm's constant is a block-local pseudo, so local-alloc gives it v0.
   - For a0, the constant must be a function-wide variable (global alloc then gives a0, verified with
     `p->unk_28 = v = 1` for piece/rot/key/first...). But then arm 1 holds only the 3 RMW pseudos of SOUND_CLEAR_800
     (hi, load+and tied, mask), and local-alloc.c's `case 3:` hand sort calls qty_compare(0,1)/(1,2) on qty NUMBERS,
     not qty_order[] entries. For these priorities it always allocates hi first, giving `lui v0 / lw v1 / li a0`. The target's
     `lui a0 / lw v0 / li v1` needs the qsort path (4 or more local qtys) or 2 qtys. So arm 1 of the original has a different
     number of block-local pseudos than any spelling tried. u8 variables are folded back to a local constant by combine (no change).
   - Tried: all locals in both arms, one arm only, set before the RMW, set before the if, single join (+ variable), u8/s16.
     Logs: v73c.log, v73d.log.

## Ruled out in this pass
- SET_STATE-style do-while macro at every state store (98.98); inline helpers for the 0x1E/0x28 blocks (in1-3).
- Brute-force barrier placement and statement order at the 0x1E call site (v_call.log 306 variants, v_call2.log 70).
- hit/saved type changes; single renames of hit/saved/steps (pair1.log). Merging k into saved fixes 0x1E but breaks case 10.
- `piece = 1; p->unk_28 = piece;` in 0x73 (c73_piece_0.c): constant in a0 but RMW registers permuted (3-qty sort, above).

## Older notes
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

## 2026-12-09: BFM sched.md S13 (body-local param copy) and S2 (fresh single-set local) for 0x73, no gain
- S13 doesn't fit: the target needs the constant in a0, so v0 and v1 would have to be busy over its range. A body-local
  param copy only keeps an a-register live, which pushes temps away from a0, and p is used from the function head anyway.
  Tested `q = p;` at the start of 0x73, at the start of the `!(k & 3)` arm, and inside arm 1. In the last two cases
  (q used only for the unk_28 stores) the result is identical to the draft (3 register-only diffs). At the case start it
  is worse (5 register-only diffs).
- S2 fresh `one`: set at the case start or before `k =` (both arms use it), the constant gets a2, but the RMW permutes (v0/v1/a0).
  Set inside arm 1 only, a new `li a1` appears and the cross-jump breaks. Set in both arms or `k = 1` in both arms: the
  constant goes to a1, but the RMW permutes. All these confirm the existing analysis.
- Observation: the target has `li a0,1` in BOTH arms (one in the bnez delay slot for arm 2, one after the sw). Arm 2's block holds only li+sh,
  so a block-local constant there would take v0. The constant is therefore a global (multi-set) pseudo. To give arm 1's RMW
  `lui a0 / lw v0 / li v1`, the D_801C005C %hi pseudo is probably not block-local either (a 2-qty block: val, mask). Global alloc then
  gives hi a0, and the constant shares a0 because they don't conflict. An untested idea: something in the case 0x73 extended
  basic block before the arm that also references D_801C005C, so cse shares its HIGH.
- Draft unchanged (99.99%, 3 register-only).
