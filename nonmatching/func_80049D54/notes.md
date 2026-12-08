# func_80049D54

Best: 72.34%

# func_80049D54 (plausible draft 72.34%; goto version 100%)

- `alt_goto_100.c` matches 100% but writes both inner loops as `goto` loops, which is not plausible C, so it was not promoted.
- `draft.c` is the same logic with ordinary `for` loops and `break`: 72.34%.
- All loop counters live in the scratchpad (`s32 *sp = (s32 *)0x1F800000`, sp[0]=row, sp[1]=col, sp[2]=scan row).
- Tried (all 72.34% unless noted): for/for/for+break; do-while on the column loop; inner `while` with break; inner `for` with `continue`; inner `while (sp[2] < 22 && field == 0)` then an `if` (19.68%).
- Next idea: the target's shape suggests the column loop tests at the bottom and the scan loop re-tests `sp[2] < 22` at the top after the increment; compare `match.py --sbs` of draft.c against alt_goto_100.c to see which loop GCC rotates differently.
