# func_80011550

Best: 100.0%

# func_80011550

Best: **99.99%** (shows as 100.00%, draft.c). Only 3 instructions differ, all in case 0x73 (`li a0,1` vs `li v0,1`, register only).

## Pass 5 (2026-12-09): two compiler states proven to give the exact bytes
The compiler what-if switches (tools/cc1trace/whatif.patch, built into .tools/cc1trace/cc1) force one internal decision each.
Both of these give `MATCH func_80011550: 100.0%` (delete matched.json afterwards, it is not a real match):

- **State A: arm 1's `HIGH(D_801C005C)` pseudo is not block-local.**
  `WI_NONLOCAL=,5245, TGMJ_CC1=.tools/cc1trace/cc1 uv run tools/match.py 0x80011550 --c nonmatching/func_80011550/alt_wi_stateA.c`
  alt_wi_stateA.c (x_k2.c) is the `key` form: arm 1 `SOUND_CLEAR_800(); key = 1; p->unk_28 = key;`, arm 2 `key = 1; p->unk_28 = key;`.
  With pseudo 5245 (the hi) left to global-alloc, arm 1 is a 2-qty block (val v0, mask v1) and global-alloc gives the hi a0,
  which it shares with `key` (no conflict). Everything else in the function is already right.
- **State B: sched1 emits `lui; li mask; lw` and sched2 is not held back by an inherited dependence.**
  `WI_DROPDEP=12258:12256 WI_NOLB2=1 TGMJ_CC1=.tools/cc1trace/cc1 uv run tools/match.py 0x80011550 --c nonmatching/func_80011550/alt_wi_stateB.c`
  alt_wi_stateB.c (f07.c) arm 1: `{ u32 *s = &D_801C005C; do { u32 m = ~0x800; *s &= m; } while (0); }` then the key tail. Its registers are all right
  but sched2 leaves `li` before `lw` plus a nop: the lw->li dependence from sched1 is still in LOG_LINKS (sched.c never clears
  them between passes) and the loop note from the do-while is a barrier in sched2 too. Dropping both gives the target.
  (Pseudo and insn uids are for these exact files; latrace/--dump-rtl give them for others.)

Facts from the compiler source (sched.c / local-alloc.c / reload1.c in .tools/gcc-src/cdk-gcc-b18):
- local-alloc's 3-qty hand sort compares fixed qty numbers, so with qtys born hi, val, mask it can only give `lui v0 / lw v1 / li a0`.
  The target needs a 2-qty block (A), qsort over 4+ qtys, or birth order hi, mask, val with pri hi < mask < val (B).
- sched1 is bottom-up on a clock; lw has latency 2 so `li mask` is ready one cycle before the lw and fills that slot. Ties go to
  the higher luid. The birthing boost (sched1 only) raises a SET of a live single-set pseudo to max priority; `key` (multi-set) and
  stores are not boosted. For State B naturally, a boosted competitor would have to be ready exactly at T(and)+1 and then vanish
  before sched2 (deleted no-op move), or the hi would have to cross a block boundary that is gone by sched2.
- reload_cse_regs (reload1.c:2140) runs before sched2 and deletes no-op sets; dependences on deleted insns are dropped in sched2.
- The only spill register in this function is t3 ("Spilling reg 11" in rtl.greg), so reload rematerialisation can't put the 1 in a0.
- A block-local constant always gets v0 (arm 2 is just `li; sh`), so the original's constant is a function-wide variable.

Ruled out this pass (repro harness nonmatching/func_80011550/rp/: rp.py compiles a case-0x73 body in the full function, rp2.py greps the arm-1 RMW;
generators gen*.py with inputs v*.json; saved outputs v7.out, v10.out):
- every topological order of pointer / mask / temp statements for the RMW, with and without do-while(0), key or literal tail;
- multi-set mask variables, an extra case setting the mask, inline helper functions, constant addresses, a real 1-trip loop;
- a conditional inside arm 1 before the RMW (always-false tests on k, `D_801C005C |= 0x80`, `key = 2`, `p->unk_25++`) to split the arm.
None reproduces A or B. The best plausible C stays draft.c (3 register-only diffs); alt_wi_stateA.c (5 register-only without the switch) is the shape closer
to the original's variable use.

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

## 2026-12-09 (pass 4): case 0x73 mechanics pinned down, still 3 register-only diffs (draft.c unchanged)
Experiment files: build/match/func_80011550/x73_*.c (x73_base.c = draft.c). Grid logs in the session scratchpad (summarised here).

Ruled out this pass:
- Struct overlay for D_801C005C (coordinator's idea). A field at a nonzero offset (`D_801C0058.snd`, +4) changes the addressing:
  cse shares the struct base, giving `lui/addiu a0` + `lw 4(a0)` instead of `lw %lo(D_801C005C)(a0)`. Not the target, in 0x73 alone or
  everywhere (x73_s1all.c, x73_s4only.c, x73_s4dw.c). A struct at offset 0 (alias name, x73_z_73.c / x73_z_all.c) gives exactly the
  same registers as the scalar.
- Bitfield store `snd.b11 = 0` (x73_bf_plain.c, x73_bf_dw.c): same RMW insns and same 3 register diffs. Side note: the MEM_IN_STRUCT
  store needs no do-while to keep the timer store after it (the plain scalar RMW gets the `sh` hoisted, about 105 changed).
- A single store at the join, with or without an empty do-while(0) around or before it: cse2 still folds `--p->unk_28` (about 106 changed).
- Arm order swapped, or re-reading D_801C1208 instead of k: identical. 0x74-style `if (D_801C1208 & 3) break;`: k's value goes
  to v1 instead of a1 (6 diffs).
- Grid of 221 variants (RMW spelled through an existing variable x: r1 `x = D; D = x & ~0x800`, r2 `x = D & ~0x800; D = x`,
  r3 `x = ~0x800; D &= x`; x in every s32 local; with or without do-while; constant via piece/key or literal). Best is r2 + do-while
  + constant in piece/key (e.g. x73_h_i_r2_1_key.c): hi a0 and both `li a0,1` match, but val/mask/result come out v1/v0/s2
  (4 register-only). None of these is plausible and none beats draft.c.

What the compiler source says (each claim checked in .tools/gcc-src/cdk-gcc-b18):
- The constant: arm 2's block at local-alloc time is exactly [li c; sh c], so a block-local c always gets v0 (no suggestion source,
  nothing live). The two target `li a0,1` are one insn at the arm 1/join label that dbr copied into the bnez delay slot (or two
  identical arm tails that jump2 cross-jumped). Either way c must be a global pseudo that conflicts with v0/v1 (a fresh two-set
  variable gets v0: x73_one.c). Reload remat is out because the only spill reg is t3 ("Spilling reg 11" in greg).
- The RMW: the 3-qty hand sort (local-alloc.c:1600) can give val v0 / mask v1 / hi a0 only with birth order hi, mask, val
  (`lui; li; lw`) and pri(val) > pri(mask) > pri(hi). sched1 can't emit that order: it schedules bottom-up on a clock, lw has latency 2
  so li fills T-1, and ties break by LUID (source order). It would need a second user of the mask pseudo.
  So arm 1 must be a 2-qty block (hi not local: set in another block, or reg_n_deaths != 1, local-alloc.c:472) or a 4+-qty block
  (qsort) whose extra qty leaves no code.
- reload_cse_regs runs after reload in this cc1 (reload1.c:2140, before sched2). It deletes a set when the hard reg already holds the value.
  So a duplicate `lui a0,%hi(D_801C005C)` (two HIGH pseudos, 4 qtys) would vanish after allocation and give exactly the target
  arm 1. But cse1/cse2 merge two HIGHs of the same symbol in one block, and no plausible C keeps them apart.
- update_equiv_regs (local-alloc.c:1130-1180) moves a single-set, single-use constant pseudo next to its use only at loop depth 0,
  so a do-while(0) around the use keeps such a constant global. Not exploited yet; it could matter for the "c global" half.
- Qtys with no pseudos (latrace blocks 506/507) are match_scratch qtys from the POLY_FT4 struct copy (movstrsi_internal, 4 temps).
  Only div/mult/ffs/block-move patterns have GPR scratches, so they can't plausibly be what adds a qty in arm 1.

Remaining unexplained: what made HIGH(D_801C005C) non-local in arm 1 (or a vanishing 4th qty) while c is a global constant in a0.

## do-while(0) around the constant's use (2026-12-09, coordinator)
- 107 variants: `do { p->unk_28 = 1; } while (0);` in arm 1, arm 2 or both, and a variable (key/n/count/j/i/y/rot/col/bonus/row/first/speed/piece) set to 1 before the if or inside it, used plain or wrapped.
- Literal wrapped in one or both arms: byte-identical to draft.c (same 3 diffs). Every variable form is worse (99.82–99.96, or ~99.0).

## Single store at the join + cse2-only branch (2026-12-09, coordinator)
- The target layout fits a single `p->unk_28 = 1;` after the inner if: dbr copies the join's `li a0,1` into the bnez delay slot. But the target's `lhu` after the `sh` means cse never saw the store, so the store really sits in each arm before a label (the draft's structure is right).
- `if (!(k&0x100)) SOUND_CLEAR_800(); p->unk_28 = 1; do {} while (0); if (k & 3) p->unk_28 = 0;` gives 99.91%: cse2 still drops the lhu, and the D_801C1208 hi gets CSEd into s1.
- 31 RMW spellings at this site only (temps, mask in a variable, `&= 0xFFFFF7FF`, pointer block, extra do-while, store before the RMW): none beat the draft.

## Compiler-guided pass (2026-12-09, coordinator): constant fixed, RMW regs open
- Why a0 for the 1: arm 2 is `li`+`sh` only, so a block-local constant always gets v0. Both arms have a0, so the original constant was ONE variable used in both arms (non-local pseudo → global-alloc).
- `key = 1; p->unk_28 = key;` in BOTH arms (alt_key_global.c): both `li a0,1` and the shared `sh a0` now match. Left: 5 register diffs in the arm-1 RMW (hi v0 instead of a0), because arm 1 is now a 3-qty block.
- local-alloc.c 3-qty hand sort compares fixed qty numbers, not qty_order entries, so it can only yield orders [0,1,2], [2,1,0] or [0,2,1] (qtys numbered by birth). Target regs (val+res v0, mask v1, hi a0) need either:
  (a) birth order hi, mask, val (li before lw after sched1) with pri hi < mask < val, or
  (b) hi non-local (2 local qtys), or (c) a 4th local qty (qsort by priority, as the do-while draft had).
- alt_key_global_j.c (`do { j = D_801C005C & ~0x800; D_801C005C = j; } while (0);` + key global): hi a0 right, 4 diffs (val/mask swapped, j in s1).
- 84 more temp/spelling variants (v7/): none better than 4 diffs.
- draft.c (3 diffs) is still the lowest count; the key-global shape is believed to be closer to the original.
