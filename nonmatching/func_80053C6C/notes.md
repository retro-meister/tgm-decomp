# func_80053C6C

Best: 99.0%

# func_80053C6C

Best: 98.91% (draft.c)

Per-player "continue / hurry" overlay task (switch on state 0..3, Unk801606D0 work at 0x801DEFD0/0x801E7400).
The logic is correct. The only difference left is 1 extra insn and the register/schedule order in the i == 0 text line.

## What fixed the earlier 97.29% -> 98.91%
- `y = i * 10 + 80;` inside the loop body. This makes y a giv, with `li s1,80` after the hoisted luis.
- The strlen arm is written inline as `s->x - (strlen(..) * 4 - 40)`, so `lh s0` goes straight into s0 and the +40 lands in the jal delay slot. x is no longer shared with this arm.
- The i == 0 arm uses `D_8007A6D8[0]` in both calls (target `lw a2,0(s5)` in both).
- `y2 = y;` is copied before the timer test. The target has `move a1,s1` before the first branch. Together these fixed the s/i (s2/s3) swap, and y2 lands in a1.

## Remaining blocker (i == 0 arm, block before `bnez v0`)
target: `lh v1,14(s2); lh v0,4(s2); addiu a0,v1,-2; slti; lhu v1,4(s2); bnez; move a1,s1`
ours:   `lh v0,14(s2); nop; addiu a0,v0,-2; lh v0,4(s2); lhu v1; slti; bnez; move a1,s1`
- sched1 puts the add straight after `lh x`, with the y2 move filling the timer load delay. So the x temp's life doesn't
  overlap the timer temp, and local-alloc gives it v0 instead of v1.
- With `y2 = y;` written before `x = ...`, sched1 interleaves correctly and the x temp gets v1. But x then prefers v1
  (global.c set_preference uses the first operand of the plus). The timer HI pseudo (lhu, prio 40000, refs 6 from the
  CSE'd sign-extend, live 3) is allocated first and avoids the regs x/y2 prefer, so it gets a2 (97.96%).
- In the target the lhu gets v1 while the x temp is v1. This needs either x to have a higher global priority than the
  lhu pseudo, or the s->timer load not to be CSE'd (fewer refs on the lhu pseudo). I haven't found a C spelling that does either.

## Tried, no gain
- Declaration orders, block-scoped x/y2, timer condition spellings (>=181, !=0, 180 <, nested if + continue,
  inverted || form, ternary color arg (93%)), the `x = s->x; x -= 2;` form (97.99), comma-expr y2 inside the condition.
- Loop forms with y as a separate induction variable (`y = 80 ... y += 10`) plus y2 copy: 96-97%.
- static inline helper for the header draw: the y param copy gets integrated away, same as no y2 (97.49).
- Older ideas from the previous notes are superseded.

## Plausibility
The `y2 = y` copy is a little odd, but it's plain C. No asm, volatile or pragma.

## 2026-12-09 (session 2): root cause pinned down, still 99.00%
GCC source read: global.c (prune_preferences, find_reg, expand_preferences, set_preference), sched.c (rank_for_schedule, birthing boost).

**Why the natural `x = s->x - 2;` gives lhu a2 (97.96):**
- The timer HI pseudo (lhu, refs 6, live 3, prio 40000) is allocated first.
- prune_preferences: an allocno avoids, in pass 0, regs that are preferred by *lower-priority* conflicting allocnos. x (lower priority) prefers v1, because set_preference uses the first plus operand, the local s->x temp, which is in v1. So the lhu skips v1 and takes a2.
- The target needs one of: (a) x outranks the lhu, (b) x has no v1 preference, or (c) the lhu has a v1 preference.

**(a) x outranks lhu:** x also assigned in the else arm (`x = s->x - (strlen(D_8007A6D8[i]) * 4 - 40); func_8004AD28(x, ...)`) raises x to refs 10. That alone stays at 99.00/97.96 depending on the i==0 form. x is then 37500 at live 8. It needs live 7 or refs 12.
- Live 7 happens when the timer slti comes before x's addiu in sched1. With a flag `c = s->timer < 181; x = s->x - 2; if (!c && (s->timer & 2))`, every register matches the target. The only diff left is the order of two loads (`lh timer` before `lh x`, then slti before addiu). Saved as alt_flag_regs_ok.c (99.00%).
- That form can't reach 100%. sched2 breaks equal-priority ties by sched1's output order, so the target's sched2 order (lh x, lh t, addiu, slti) needs sched1 to output addiu before slti. That gives x live 8 again. So in the target, x's extra priority came from somewhere else: refs 12, or lhu live 4 (an insn between lhu and bnez in sched1, prio 30000).
- I couldn't get lhu live 4. At T-2 in sched1, the lhu beats the y2 copy through the "potential hazard" tie-break, since it is a load.

**(b) holder as a global pseudo:** if the s->x holder is used in another block too, x gets no v1 preference. But expand_preferences then merges x's a0 preference into the holder, so the holder takes a0 unless it conflicts with a0 elsewhere without conflicting with v1. No such site exists: I checked every block in the target (entry, case 0/1/3, %50, count, D_801C2120, strlen arm, final flags). Brute-forced about 40 reuse sites. The best was 98.91; some put the holder in v1 but then x merged the holder's v1 preference.

**Brute-force runs (variants.py --combine, -j12):** holder reuse sites, else-arm x/y2/t forms, i==0 orderings, flag forms, declaration orders, long/s16/u32 types. Nothing beat 99.00.

**Next ideas:** find what gives x 12 refs naturally (a 6th loop reference that combine later deletes), or what puts an insn between the lhu and bnez in sched1. The permuter on alt_flag_regs_ok.c may find the load order.

## 2026-12-09 (session 3): BFM sched.md S13 (body-local param copy) and S2 (fresh single-set local), no gain, still 99.00%
- **S13, `p` routed through a body-local copy** (`func_80053C6C(PlayerState *arg)`, `p = arg;` placed before or after
  `idx = ...`, after each `D_801606D0[]` store, after `s = ...`, before the switch): 98.59% (before idx) and 96.42% (all later
  positions). Combined with the S2 forms below: 95.0-95.4%. The target has the normal head copy, so p is not routed mid-body.
  The lever can't reach the i == 0 block in any case: p is used in case 2 before the loop and after the switch, so an
  incoming-a0 live range can never extend into the loop.
- **Copies of `s`/`p` inside the i == 0 arm** (`q = s;` before or after the x/y2 lines, `pp = p;`): 99.00% (no change) or 98.91%.
- **S2 fresh single-set locals for the s->x temp**: `t = s->x; x = t - 2;` and `x = s->x - 2;` are 98.91%. `x = s->x; x = x - 2;`
  is 97.99%. With y2 = y first, every form is 97.96%. A timer local `tm = s->timer` (s32) is 98.74% at every placement, and
  as s16 it is 99.00% (no change).
- **Flag form (alt_flag_regs_ok.c), brute force of 348 variants**: all statement permutations of {y2 = y, t = s->x / x = s->x - 2 /
  x = s->x; x -= 2, c = timer < 181 / c = timer > 180, optional fresh `b = s->timer & 2`}. The best is 99.00% (4 variants,
  including the current one). Nothing reorders sched1 to lh x, lh t, addiu, slti while keeping the registers.
- Conclusion: the S13/S2 levers don't touch the actual blocker (the priority of the timer lhu pseudo against x's v1
  preference, see session 2). Draft unchanged.
