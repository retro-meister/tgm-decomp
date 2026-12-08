# func_80019470

Best: 99.02%

# func_80019470: best 99.02%

Locks the active piece into `PlayerState.field` (uses the piece shape table `D_80079E88[type][row][rot][col]`, u8). There is a big-block (2x) path when `(unk_9C & 0xF0) == 0x50`. At the end it sets `unk_9C |= 0x400`.

**Blocker:** only one difference, and it occurs twice. Target reads `lh 0x9C` before `andi 0xF800` in `field[..] |= p->unk_9C & 0xF800;`, and ours emits `lhu`. Everything else matches, including registers.

**Tried, all still 99.02% or lower:**
- `(s16)(..)`, `(u16)(..)`, `(s32)`/`(u32)` casts
- `& ~0x7FF`, `& -0x800`, `& 0xFFFFF800`
- `((x >> 11) & 0x1F) << 11` and `(u16)x >> 11 << 11`
- `x = x | ..`, `+=`, `^=`
- writing through a `s16 *cell` pointer (95%)

**What the earlier fixes were:** the cell address had to be written as `p->field[y - i][x + j]` (the `y - i` giv), not a row pointer. `rot` has to be `(s16)p->unk_9E` held in an int.

**Ideas not yet tried:** the 0x9C halfword may really be a bitfield, or a union of `u16` flags and an `s16` view. Also worth trying the permuter.
