# func_80018808

Best: 89.35%

# func_80018808: best 89.35% (draft.c)

Builds the active piece's 3D cube primitives: 2 POLY_FT4 cells (front/back) plus 4 POLY_F4 side bars per filled block of `D_80079E88[type][i][rot][j]`. Sibling of func_800181F4.
Local types: `PieceModel {PrimHeader; CellPrim cells[8]; PrimHeader; BarPrim bars[32]}`, CellPrim = POLY_FT4[2] + SVECTOR v[4] + pad 8 (0x78), BarPrim = same as func_80017060. `Piece {u16 x, y, flags; s16 rot}` (arg0).

**Fixed so far:** reading `y0 = pc->y` after the rand call, so y0 does not cross the call (84 -> 89%). `base` is computed once per i-iteration, before the j loop.

**Blocker:** loop-invariant hoisting and spilling. In the target, the j-loop preheader holds `base = ((item>>1)+pal+0x1F8)<<6` (s3). It also holds `base+1`, `base+9` and `base+10`, each computed with `addiu` and spilled to sp56/44/48, plus `(int)item` at sp40. `item` and `pal` are u8 stack slots (`sb 0x20(sp)`, `lbu 0x18(sp)`), and `&D_80079E88[type]` is hoisted out of both loops (sp36). `i*16` and `rot*4` stay inside the j loop. Ours instead emits `ori t8,base,1` inside the switch (nothing is hoisted), hoists rot*4, and keeps item in a register.

**Tried:**
- base inside the j-loop `if` (84-85%).
- base inline in every case (66-67%).
- base as s32/u16/s16, clut as s32/s16, u/v types.
- `shape = D_80079E88[type]` pointer (alt_shape_ptr.c, 87.8%; it gets the sp36 hoist right).
- Outer loop as a goto loop (alt_outer_goto.c, 88%). That fixes the `sb item` stack byte but is not plausible.

**Next ideas:** find a form where loop.c sees base+1/+9/+10 as long-lived movables, for example a clut table or locals assigned before the j loop. Also a good permuter candidate.
