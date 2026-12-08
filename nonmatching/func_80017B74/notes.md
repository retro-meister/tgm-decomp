# func_80017B74

Best: 83.94%

# func_80017B74: best 83.94% (draft.c)

Third sibling of func_800181F4 / func_80018808 (nonmatching/): builds the falling piece's 3D cube prims
(2 POLY_FT4 cells + 4 POLY_F4 side bars per filled block of `D_80079E88[type][i][rot][j]`), OT +0x84.
Extras vs 800181F4: `pc->flags & 0x400` clears `p->unk_6C`; `p->unk_6C` is a lock-flash counter
(1..4 then func_8003F028(0,0,-1) and -1); while it is >0 the front cell uses clut `flash = base|9`
(computed once before the loops, stored as a u16 stack slot sp18) and rgb 0xFF, else rgb is
`p->unk_3C * 3 + 0x46` (lh 0x3C; game.h needs `s16 unk_3C` carved out of pad_3A — the draft uses a
temporary `*(s16 *)&p->pad_3A[2]`).

**Blocker:** same as the siblings. Target j-loop preheader computes base (t8) and spills base+1/+9/+10
(sp64/52/56) and (int)item (sp48); `&D_80079E88[type]` and constants 0x20/0x10 are NOT hoisted
(constant 0x40 in fp is hoisted to function level). Ours hoists the table base and the constants and
keeps item>>1 outside the outer loop. The pattern (only multi-use values moved) suggests either loop.c
threshold behaviour or explicit locals; explicit clut1/clut9/clut10 locals gave +0.6%.

**Tried:** sibling draft port (83.33%), explicit clut locals (83.94%, kept), outer goto loop + clut locals
(alt_outer_goto.c, 81.56%). Solve 80018808 first and port.
