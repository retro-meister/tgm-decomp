# func_80053C6C

Best: 98.91%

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

## 2026-12-09: 98.91% -> 99.00% (from permuter hit output-170-1)
- In the i == 0 arm: `y2 = s->x; x = y2 - 2; y2 = y;`. Reusing y2 to hold s->x first puts the structure right: only 1 changed + 1 register-only diff remain.
  The permuter used `idx` for this; that also works structurally but changes the prologue registers.
- Remaining: target loads s->x into v1, so sched2 cannot move `lhu v1,4(s2)` (timer & 2) above `addiu a0,v1,-2` (anti-dependence).
  Ours gets a1 for y2 (preference from `y2 = y` passed as arg 1), so the lhu moves up.
  Wanted: a holder for s->x that local-alloc puts in v1 and that is not passed as a call arg.
  - A fresh block-local temp gives v0 plus a load-delay nop (98.91).
  - x/y/i as the holder are worse.
