# func_80042710

Best: 99.03%

# func_80042710

Best: 99.03%

# func_80042710: best 99.03% (draft.c)

Main loop / boot state machine (state[0] 0..3, with a nested jump-table switch on state[1] in state 2).
It uses local struct definitions (Process with `s16 timer[8]` at 0x58, SysConfig with an s32 at 0x08,
DRAWENV/DB like func_8002AF98) instead of game.h, because game.h's Process/SysConfig lack those fields.

## Remaining diffs
1. **7 `lw xx,0x11D4($s3)` loads in jump-table case blocks.** Splat left these unsymbolized in the target
   (it resets hi/lo tracking at `jlabel`s). After linking the bytes are identical, so this is a tooling
   artifact and not a C problem.
2. **One delay slot at target+0x1b4** (`bne a1,v0` for `((sel >> 8) & 3) == 2`). The target leaves a nop
   in the slot and has `lbu; li a0,2; ori` in the arm. Ours puts `li a0,2` in the slot.

## Cause of diff 2 (confirmed this session)
In ours, reorg's `fill_eager_delay_slots` takes the arm's (the fall-through's) second insn `li a0,2`
because it owns that thread (`own_fallthrough`). The first insn, `lbu`, can't move because a load may
trap. The target must have had a **CODE_LABEL with uses at the start of the ==2 arm** (at 0x1bc) at dbr
time. That makes `own_thread_p` false, so the scan stops after the `lbu` and the slot stays nop.
- Test: adding `two:` at the start of the ==2 arm plus an artificial `if (D_801C5BB0 == 99) goto two;`
  in the else arm makes 0x1b4..0x1d0 match the target exactly (nop slot, `lbu; li a0,2; ori; jal; sb`).
  The extra goto code costs more elsewhere, so it is not usable.
- The final target has no jump to 0x1bc. So in the original, a jump referenced that label at dbr time
  and was later deleted or redirected, or the label was made by a pass after flow. The C construct
  behind it is still unknown.
- It is not opposite-thread liveness: a0 is set in the else arm's jal slot before it is used, so a0 is
  dead there either way.

## Tried this session, no gain (all 99.03% or worse)
- switch forms: `switch ((sel>>8)&3)` with case 2/default in either order, or with explicit 0/1/3 cases
  (the explicit cases give `sra`, worse), and a nested `switch (sel & 0x1F)` with default.
- `||`-combined condition with inner if/else, and the inverted `!= && !=` form.
- Local-mode variable plus `if (i & 1)` / `if (i & 2)` call selection (no jump threading, much worse).
- do-while(0) around the whole arm, `while(1){...break;}`, `for(;;)`, an empty `do{}while(0)`, and an
  unused C label: all have no effect, because unused labels are deleted.
- do-while(0) around only `flags |= 2` gives 99.10%: the slot becomes nop, but sched moves `sb` before
  `jal`, which is wrong.
- Changing the prototypes of func_8006DD60/DD90 (u8/s16/u16/no prototype/s32 return): no effect.
- `s32 sel`: objdiff says 99.55%, but it emits `sra` where the target has `srl`, so it is really worse.
- A goto skip structure with the shared DD90(0x20) tail: 98.08%.

## Key findings (earlier sessions)
- The order of s1/s2/s3 (constant 1, constant 0xF0, %hi(D_801711D4)) needs the SET_SCREEN block
  **written out in both arms** of the case-11 if/else-if (a plain statement macro, no do-while).
- The case-10 tail is also written out in both arms, and cross-jumping merges the copies.
- The config block needs `sel = D_801859F0;` with `(sel >> 8) & 3` written out at each use.
- `timer` must be s16.

## Barrier scan (2026-12-09)
An empty `do { } while (0);` after `D_801C0068.unk_08 = 0;` raises objdiff to 99.22%, but that is false. It moves `sw zero,8(s5)` before the D_80172300 lui, which is wrong; objdiff only scores it higher because of the unsymbolized %lo(D_801711D4) relocations. Not used.
The only real difference is the 0x1b8 delay slot. The `lw 4564(s3)` lines are relocation-only.

## 2026-12-09 coordinator: the reorg mechanism, read from the cdk cc1 source
- **Pass order (toplev.c):** reload → sched2 → jump2 (`jump_optimize(insns,1,1,0)`, with cross-jumping) → dbr.
- **own_thread_p(NEXT_INSN(bne), NULL, 1):** returns 0 if any CODE_LABEL sits between the branch and the first active insn of the fall-through. That holds even for a label with zero uses, because `label` is NULL. If the fall-through isn't owned, fill_eager_delay_slots only tries the target thread. The else arm's `li a0,2` is already in its jal's slot from fill_simple, so the slot stays nop. This matches the target exactly.
- **When unused labels go away:** they're deleted at the start of every jump pass, and redirect_jump deletes a label when its use count hits 0. So the label had to be live at dbr, with its user removed by reorg's own relax_delay_slots. relax does two things that would do it:
  - (a) delete an unfilled jump whose target is the next active insn;
  - (b) for an unfilled conditional jump around an unconditional jump, invert it, delete the unconditional jump and drop the label.
  Either one gives `bne; nop; L: lbu; li a0,2`, which is the target. Such a jump could survive jump2 only if jump2's own cross-jumping created it.
- **Confirmed by experiment:** `x == 2 || x == 6` (v4.c) keeps a label at the arm start, and the slot becomes nop with `lbu; li a0,2` in the arm. The extra compare costs 8 bytes, so it's not the answer.
- **Tried, all identical to the draft (99.03%, `li a0,2` still in the slot):**
  - conditions `!(x-2)`, `(x==2)!=0`, `x==2 && x!=3`, `x>=2 && x<3`, `x==2?1:0`, `!(x!=2)`, `x!=2?0:1`
  - `x==2 || (sel&0x1F)==0x11`, `(sel&0x1F)==0x11 || x==2`, `x==2 || x==2`
  - `while (x==2) {...; goto done;}`, `for (; x==2;) {...; break;}`, `else if (x==2) {...} else if (x!=2) {...}`, a nested redundant `if (x==2)` around the flag
- **Worse:** `(x^2)==0` (xori, 98.74%); `x==2 || x>3`, `x==2 || D_801859F0-form`, `x==2 || (sel&0x300)==0x200` (each keeps an extra compare); `do {...} while (x != 2)` (97.35%); flag/call split into two tests (97.51%).
- **Next idea:** find a source shape where jump2's cross-jumping leaves either a jump-to-next or a conditional jump around an unconditional jump just before the ==2 arm, for relax_delay_slots to delete. That probably means the else-body (DD60(2); DD60(0x20)) or part of the A arm was written twice in the original.

## 2026-12-09 (session 3): reorg traced directly; still 99.03%
Draft unchanged (still the best plausible: 99.03%, only the 0x1b8 slot is a real diff).

### New tool: reorg tracer
`build/match/func_80042710/reorg-trace/`: `inject.py` patches `reorg.c` with `RTRACE=1` stderr traces
(fill_eager: own_target/own_fallthrough/prediction/filled; fill_slots_from_thread: opposite_needed regs and
each `lose`; mark_target_live_regs: block found and the block-start scan; relax deletions/inversions).
`build.sh` is tools/cc1trace/build.sh plus that patch (run it with an absolute path); the built cc1 is in `out/cc1`.
Run it with `uv run python build/match/func_80042710/reorg-trace/rt.py <file.c>`. `scan.py` lists
every matched src function with a `branch; nop; load; li` shape where the li was not hoisted into the slot.

### What the trace shows for our draft (bne(==2) is jump 248 → C label 273)
`own_f 1`, `opp_needed` at C = {s1..s6, sp}: a0 is not in it, so `li a0,2` is taken from B into the slot.
There are two ways the target could have left a nop, and the trace rules one of them out:
1. **a0 counted live at C (the opposite thread).** This is how matched `func_8001FE24`/`8001FEF8`/`8001FFCC` get
   their `bnez; nop; lbu; li a0,2`. There, the branch target isn't directly after a BARRIER, so
   `mark_target_live_regs` scans from an earlier flow block. It sees a filled `jal; li a0,32` SEQUENCE, which
   is not treated as a CALL, so a0 stays live. **That can't apply here:** C's first active insn is the SEQ
   `jal DD60; li a0,2`. The forward scan (`find_dead_or_set_registers`) always kills a0 there, because the SEQ
   sets a0 without counting the call's use of it. Ours does compute a0 live at C's block start (from the
   update_block USE of `li a0,2`), and the forward scan removes it again. So no layout of C, block lookup
   or flow liveness can keep a0 live at C.
2. **own_fallthrough = 0**: a CODE_LABEL between the bne and `li a0,2` (before or after the `lbu`; after the lbu
   also works, because the scan stops on a label once `lose` is set). This is what x==2||x==6 does (trace:
   jump 253 `own_f 0`). This is the only remaining mechanism.
   - The label must still exist at the **pass-2** fill_eager (MAX_REORG_PASSES=2, and the bne stays in the
     unfilled list). If pass-1 relax_delay_slots removed it, pass 2 refills the slot. So "a jump that relax
     deletes" only works if the deletion becomes possible only in pass-2 relax. I couldn't construct any
     source shape for that: every relax deletion rule I checked fires already in pass 1, and a reorg-created
     USE or label sits after the thread start.
   - A label with zero uses survives only if nothing deletes it. jump2 deletes unused labels at its start;
     redirect_jump and delete_insn delete a label when its count reaches 0; a named C label becomes
     NOTE_INSN_DELETED_LABEL, which isn't a CODE_LABEL. forced_labels (`&&lab` in a static initializer)
     would work but isn't plausible source.
   - A label made by jump2 cross-jumping at B's start would need a second copy of B (`flags|=2; DD60(2);
     DD90(0x20)`) ending in a jump to the same place. Its leftover jump stays in the final code.

### Tried this session (all 99.03% or worse; none changes the 0x1b8 slot)
- Nested if/else, switch on x (case 2 + default, both orders), `else if (x != 2)` with an unreachable else B,
  a duplicate `else if ((sel&0x1F)==0x11) B`, a duplicate `else if (x==2) B`, and `goto done` from inside B:
  all 99.03% (folded before flow).
- Switches with duplicated C bodies (cases 0/1/3 = C, 2 = B, with and without default, several orders,
  u8 cast): 96.4–98.4%. Cross-jumping merges the C copies, but the extra compares stay (e.g. `beqz a1,C`
  then `bne a1,2,C`).
- An explicit shared `DD90(0x20)` tail with `goto skip` from C (98.08%); a combined `(0x11 || x==2)` outer if
  (98.37%); a split flag/call `if (x==2)` (97.51%); outer `!= 0x11` nesting (95.80%).

### Conclusion
For the target's nop, a label (CODE_LABEL) must exist between `bne a1,v0` and B's `li a0,2` at the second reorg pass,
with no jump to it left in the final code. Neither reorg.c nor jump.c offers a way to get that from plausible C
that I could find. The remaining realistic option is the user-run permuter on this function, or accepting it as
the one non-matching delay slot.

## 2026-12-09 (session 4): fresh reorg.c / jump.c pass; still 99.03%
Draft unchanged. `match.py --sbs`: the only real diff is the 0x1b8 slot (the 7 `lw 4564(s3)` lines are relocation-only).

### Harness
`shapes/run.py <cands.txt>` swaps the whole config if-chain (from `if ((sel & 0x1F) == 0x11) {` up to
`func_8003EDF4(`) for each `====`-separated candidate, runs `match.py --sbs` 8 at a time and prints % and summary.
`shapes/c1.txt` and `shapes/c2.txt` are the 19 shapes tried this session.

### Shapes tried this session (none changes the 0x1b8 slot)
Identical RTL (99.03%): `goto tail` into B's DD90(0x20) (the exact target block layout written as source),
`if (x==2) B; if (x!=2) C;` inside else, `else if (x!=2) C` as a third arm, switch on x inside else, nested
switch(sel&0x1F){case 0x11 / default: switch(x)}, `flags = flags | 2`, trailing `do{}while(0)` / `if (0) {}` /
`for(;;){break;}` / `goto skip; skip:` after the chain.
Worse: C arm first (`x != 2`, 98.08%), three independent ifs (97.79%), split call pairs (96.9%), `i = (sel>>8)&3`
mode local (98.91%, regs), re-reading `sel` after the chain (98.64%).
jump1 and jump2 reduce every control-flow spelling of this chain to the same insn stream, so source shape alone
cannot reach reorg differently.

### Reorg mechanisms checked against the source (reorg.c / jump.c in .tools/gcc-src/cdk-gcc-b18)
For the slot to stay empty, the bne must be unfillable at the *pass-2* fill_eager, or emptied in *pass-2* relax.
Each route needs something the target does not show:
1. **a0 live at C**: impossible. `mark_referenced_resources` skips a call's arg USE when the call's own delay
   slot sets that reg, so `SEQ(jal DD60; li a0,2)` kills a0 in `find_dead_or_set_registers`. The tinfo cache cannot
   help either: a0 is set before use at C whether or not the call slot is filled.
2. **Label in B (own_fallthrough=0, or a label right after the lbu stops the scan)**: every label that reorg or
   jump2 can leave in B has a user that stays in the final code: a copy-and-redirect `j L'` (fill_simple
   "insn at branch target", `fill_slots_from_thread` copy, relax's redundant-first-insn redirect, or a cross-jump
   label). The one zero-use-label route is relax's "unconditional jump around a single insn identical to its slot"
   (`delete_insn` on the SEQ insn does not decrement LABEL_NUSES). It needs `j L` placed between the bne and B,
   which jump2 always deletes as a jump-to-next unless some code S sits between them, and S's label then keeps a
   visible jump.
3. **Relax's swap (uncond jump after a mostly-true condjump: invert + swap targets)** followed by pass-2 "filled
   jump to next" deletion: gives exactly `bne C; nop; lbu; li a0,2`. It needs jump2 output
   `beq a1,v0,L_x; j C; ...S...; L_x: B` with a non-empty S that disappears during reorg. No source gives that.
4. **Slot filled with an extra insn X, removed in pass-2 relax as redundant (`delete_from_delay_slot` re-queues
   the jump, but no fill pass follows)**: `redundant_insn` scans back from the bne and stops at the label L_C4,
   which is directly before it (A's bne steals `li v0,2` from there), so X can never be redundant. Ruled out.
5. `__builtin_expect` (Cygnus branch-prediction reorg in jump.c) exists in this cc1, but it needs a MIPS
   `expect_optab` pattern and is not plausible source for this game. Not pursued.

### Conclusion (unchanged)
No plausible C found. The slot needs reorg state that none of the shapes tried here can produce. Leave it for the
user's permuter run, or accept the one non-matching delay slot.

### ddpdoj "switch-triggered unfilled delay slots" (checked 2026-12-09)
~/repos/ddpdoj fixed a similar `bnez; nop; li` family, but that fix is MWCC-specific: MWCC's filler only fills from
a fall-through block with exactly one predecessor, and a surviving `switch` adds predecessor entries for the whole
function. GCC 2.7.2's reorg has no predecessor rule (only "a CODE_LABEL before the fall-through stops the fill").
Its switch spellings on the `==2` test (`shapes/c3.txt`: `switch (x != 2) {case 0: B; break; default: C}`, reversed
case order, `switch (x == 2)`, `case 0: case 1: case 3:`, `case 2: goto two`) give 97.9–98.7%, and in all of them
the slot is still filled with `li a0,2`.
