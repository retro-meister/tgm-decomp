# func_8002F850

Best: 99.81%

# func_8002F850 — CD-ROM test menu (best 99.81%, draft.c)

**The instructions are all identical now.** The only diffs left are relocations caused by the string literals in `.rodata`
(`.rodata+0/+12/+16` vs the target's `D_8006EEE8/EEF4/EEF8`). The jump table also sits at `.rodata+24`
instead of `+0`, because our literals come before it in the same section.

## Remaining blocker: rodata string literals (coordinator decision)
- `strcpy(name, "TETBGM.BIN")` is inlined as an 11-byte word-aligned copy (lw/lw/lh/lb). Only a STRING_CST
  source gives that. With `extern char D_8006EEE8[]` (or `[12]`), `strcpy` becomes a real call and `memcpy`
  uses lwl/lwr. Re-tested this pass: 96.4% and 96.1%.
- `strcpy((char *)0x1F800000, "\\")` is inlined as lb/sb. The same `"\\"` and `";1"` literals are reused as print
  arguments, which fits the target's shared symbols D_8006EEF4/EEF8.
- Our literals are laid out in the same order and sizes as the target (12, 4 and 4 bytes, then the jump table).
  Once rodata is split per file, or the D_8006EEE8..EEFB string symbols are put into this file's rodata, this
  should be a byte match. Linked bytes probably match too, but match.py's relocation comparison doesn't
  accept it because the string symbols in the target are named.

## What fixed the register/schedule chain (98.83 -> 99.81)
1. `y` is `s16`. Because `(s32)y` is a sign_extend, cse can't merge it with copies. combine then uses
   nonzero_bits (`y` == 0x50) to turn the extend into a copy or constant, which also gives the `ori a1,s3,8`.
   There is no separate `cy`: the hoisted extend of `y` in the command loop becomes the `li s5,80`, placed
   after the loop inits.
2. One reused variable `j`: `for (i = 0, j = cur; ...)` with `(j == i) * 2`, and later
   `for (i = 0, j = y, x = 0x10; ...)` with `j + x`. Because `j` has 2 sets, it loses the sched1 birthing boost,
   so `move s3,s0` stays next to `move s1,zero` before the sprintf.
3. The RESULT and status-count lines use `y` and `y + 8` directly. No `ry` is needed.
