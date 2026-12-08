# func_800296A4

Best: 99.65%

# func_800296A4 — HUD panel sprites per player (best 99.65%, draft.c)

Draws the D_8012B058[buf] panel: optional `.c` sprite (D_80172310), func_800292E4 unless D_801C1208 & 8,
then for 10 slots per player: slot 2 is the grade sprite (u/v from D_80072244[2] + grade % 9 * 28, clut from
func_80051E48 or getClut(0xC0, 0x1E7 + grade % 9), grade >= 18 → u 0xBE v 0x41 clut 0x7C0C), others get the
"gold" clut func_80058678(0x3E0, 0x10) when level >= 20 or flags & 0x800000, else D_8012B04A. Ends with tpage2.

## Blocker (one hunk, the same one func_8002A7D4 has)
`if (arg0 == 0 && (D_801C1208 & 0x400)) { p = &D_80176EE0; pos1 = D_80072294[1]; }`:
target loads the address straight into p's register (`lui s5 / addiu s5,s5`), so the beqz delay slot
is filled from the branch target. Ours uses a HIGH temp (v0, local-alloc) that dbr then steals into the
delay slot. Tried: reordering p/pos1 in the then-block, if/else with p in the else (90.9%), moving the
initial `p = &D_80176938[0]`.

## Confirmed
- `u`, `v`, `m` are s32 (u16 m gives an extra andi; u8 u/v gives lbu instead of lhu).
- The row pointer is indexed as `D_80072294[arg0 << 1]` / `[(arg0 << 1) + 1]` with `PanelPos D_80072294[4][10]`:
  the target computes `(2x * 60)` = `((x<<5)-(x<<1))<<2`, which `[arg0][j]` on `[2][2][10]` (x*120) does not
  give, and `arg0 * 2` gets folded to x*120. `arg0 + arg0` scores the same as `arg0 << 1`.
  (func_80028D50 uses `[2][2][10]` and x*120 — both declarations describe the same table.)
- `p = &D_80176938[0];` goes between the `a` and `b` assignments.
