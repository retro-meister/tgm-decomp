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
