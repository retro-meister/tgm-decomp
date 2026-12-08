# func_80042710

Best: 99.03%

# func_80042710 — best 99.03% (draft.c)

Main loop / boot state machine (state[0] 0..3, nested jump-table switch on state[1] in state 2).
Uses local struct definitions (Process with `s16 timer[8]` at 0x58, SysConfig with s32 at 0x08,
DRAWENV/DB like func_8002AF98) instead of game.h because game.h's Process/SysConfig lack those fields.

## Remaining diffs
1. **7 `lw xx,0x11D4($s3)` loads in jump-table case blocks**: the target .s (splat) left these
   unsymbolized (no %lo(D_801711D4) reloc) because splat resets its hi/lo tracking at `jlabel`s.
   Our object has `lw xx,%lo(D_801711D4)($s3)`. The final bytes are identical after linking,
   so this is a tooling artifact, not a C problem. The coordinator should fix it in splat/match.py
   (symbolize the loads, or have match.py ignore the reloc).
2. **One delay slot at target+0x1b4** (`bne a1,v0` for `((sel >> 8) & 3) == 2`): the target leaves a nop
   in the slot and puts `li a0,2` after the `lbu`. In ours, dbr (fill_eager_delay_slots) moves
   `li a0,2` from the fallthrough arm into the slot. Most likely the target had a0 counted
   live at the else-arm label, or did not own the fallthrough thread. Things that did not help:
   switch forms, a nested if, inverting the else-if, `flags = flags | 2`, `|= 1 | 2`, and `sel` as u16/s16.
   `s32 sel` scores 99.55% in objdiff, but it emits `sra` where the target has `srl`, so it is
   really worse. It was rejected.

## Key findings
- s1/s2/s3 order (const 1, const 0xF0, %hi(D_801711D4)) needed the SET_SCREEN block to be
  **duplicated in both arms** of the case-11 if/else-if, which adds refs to the 1 and 0xF0 constants.
  A do-while(0) macro gets the registers right but breaks the `move a0,zero` delay slot and the
  `sw zero,16(sp)` order. The draft uses a plain (no-braces) statement macro SET_SCREEN, also in
  case 0. Writing the code out inline twice would compile the same way.
- The case-10 tail is also duplicated in both arms (if / else-if), which cross-jumping merges.
- The config block needs `sel = D_801859F0;` with `(sel >> 8) & 3` written out at each use.
- `timer` must be s16 (`sll 16` test after the decrement).
