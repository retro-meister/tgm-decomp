# func_80016084

Best: 88.88%

# func_80016084: best 88.88% (draft.c)

Renders the 10x20 playfield of a PlayerState as 3D GTE cubes. Arguments: (PlayerState *p, CellModel *cells, BarModel *bars, LinePrim *line).
- Two NormalClip probes (func_80060F9C on three rtps'd points of D_80185BC8) give `front` and `left`.
- Each filled cell gets a CellPrim (POLY_FT4[2] + SVECTOR[4], 0x78 bytes). Its rgb is 0x46 or 0x60, and the clut/uv come from the cell bits (same switch as func_80018808).
- Each empty neighbour (below, above, then left or right, chosen by `left`) adds a BarPrim side face (0x5C bytes). Its rgb is 0x40/8/0x10/0x20 and the semitrans bit is cleared.
- Empty or 0x200 cells draw outline LINE_F2s through the 0x1F800000 scratch, using the same inline code as func_80015FC0 (OT +0x80). This only runs when the D_801C1208/flags/D_801C0068.unk_03 condition holds.
- After the loops: one backdrop bar using `alpha = D_80179764[p->unk_34]*255/100`. Then the counts go into both headers, func_80050BD0 runs on each (OT +0x80/+0xC0), then func_8005018C(OT+0x270, &D_8012B010[p->unk_34][D_80179770]) and func_800174B8(p, D_80117E10[p->unk_34]).
- `i` and `j` are reused for the two counts; the target does the same, reusing stack slots 0x18/0x1C.

Already matching: frame 0x88 (needs the `cellHdr`/`barHdr` header-pointer locals, which the target spills to sp20/sp24), the caller-saved sv/zn pattern, `s32 c` (gives the lhu/sll/sra), and both GTE sequences.

**Blocker:** global register allocation and loop givs, the same family as func_80018808, func_800181F4 and func_80017B74.
- In the target, `zp` (=5) is in s5, and the 2*j giv, the row-base givs and the hoisted flash clut `(base<<6)+1` are on the stack (sp44..sp54). The target also has two unused stack slots at sp34 and sp3C, between `left` and `alpha` and between `alpha` and `base`.
- In ours, `zp` takes t3 (caller-save is "profitable" for it), the 2*j giv takes s5, and the flash clut is not hoisted out of the inner loop. Reload then uses t6/t7, where the target uses t8/t9.

**Tried:**
- s16 vs s32 for `c` (s32 is better).
- `(c >> 11) & 0x1F` vs `(u16)c >> 11` (no change).
- `(u16)` casts on the field read.
- zp/zn declaration and assignment order, and s16 zp/zn (no change).
- `(base<<6)+1`, `|1` and `*64+1` (no change).
- 0-based i/j loops with +1 field indexing (88.13%).
- sv assignment before the first GTE block, as in the target (+0.5%).

**Ideas not yet tried:**
- A per-row `flash` local.
- Explicit row/cell pointer variables instead of `p->field[i][j]`, to reproduce the sp48/sp4C/sp50 givs.
- Working out which two dead pseudos own sp34/sp3C (maybe `u`/`v` or `pal` locals).
