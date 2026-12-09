# func_8001DE14

Best: 99.86%

# func_8001DE14: best 99.86% (draft.c)

This is a debug playfield editor (it loops while `D_801C1208 & 2`). Pad 0x100 swaps between players. The B/C-style
triggers set `mode`: 0 moves the row/col cursor and stamps or clears cells, 1 edits `p->unk_9A`,
2 edits `p->unk_9C`, 3 edits the held value. A GTE rtps places the cursor TILE. The page prints three lines,
"KIND:/ATTR:/ITEM:", into `D_801711F8`, and the loop exits on pad 0x40.

What got it from 92.8% to 99.86%:
- The dev reuses generic `x`/`y` for the edit value and nibble, then for the cursor col/row, then for the text x/y.
- The init loop counter reuses `cur`, and `c = 0x96 + cur * 0x69` is s32.
- The cursor width uses an if/else-if chain (0x100, then 8).
- `buf = D_801711F8` and `hl = (mode != 0) * 2` go in the text loop's for-init. `buf` is used for `+5` and
  strcat; the struct copies and the print still name `D_801711F8`.
- strcat is called in an if/else on `cur & 0x100`, not with a ternary argument.
- `u8 color = sel == i ? hl : 0;` is passed to func_8004AD28, which takes a u8 color.

**Blocker (register-only):** t0 and t1 are swapped in the text-loop `switch (i)`. The target keeps case
constant 2 in t0 (global, cross-block) and uses t1 as the reload register for the constant 1, the
`D_801711F8` HIGH parts and the final `done` reload. Ours has them the other way round. The preheader
`lui` for buf is v0 in the target and t1 in ours, which suggests the HIGH(D_801711F8) pseudo is shared
differently. A good permuter candidate.

**Tried:** print with `buf` (99.41%), sized `D_801711F8[16|32]`, `&D_801711F8[0]`, and other ternary/if forms of color
(all the same).
The strcpy("KIND:") calls are written as a struct copy, `*(Label *)D_801711F8 = D_8006E1BC`, because the labels live in
the rodata blob as D_8006E1BC/C4/CC (6 bytes each) and literals would not relocate the same way.

## 2026-12-09: strings as literals
KIND:/ATTR:/ITEM:/ON/OFF (D_8006E1BC..D_8006E1DB) are used only by this function and are contiguous. draft.c now
uses literals (strcpy(D_801711F8, "KIND:") and so on); our .rodata is byte-identical to 0x8006E1BC..0x8006E1DC.
The code is the same as the struct-copy version. objdiff shows 99.77% only because of .rodata relocation names.
Still blocked on the same t0/t1 swap. When it matches, promote needs that rodata range carved as this file's
.rodata. It has no jump table, so promote.py --rodata-from would need an end address (the next function's jtbl_8006E1DC).

Promote command once it matches: `uv run tools/promote.py 0x8001DE14 --c <draft> --rodata-from 0x8006E1BC --rodata-to 0x8006E1DC`. The carve and link were tested on 2026-12-09 and the build comes out the right size.
