# func_800174B8

Best: 74.76%

# func_800174B8: best 74.76% (draft.c)

Recolours the 8 FacePrim (POLY_G4[2]) of a FacePrim stream built by func_80017060. mode = (func_80049EE4()!=0), 2 if func_80049F24(p->other), 3 if p->unk_AB is 0xF or 0x11. Then it calls func_80050BD0(model, D_80179768+0x80, D_80179770). It reuses the BarPrim/FacePrim/PrimHeader types of func_80017060, including the empty `for (i = 8; i < 16; bar++, i++)` skip and `i = hdr->count / 2` (both reproduced exactly).

**Blocker:** in case 0 (the lerp `c += (T - c) >> 1` over the 12 colour bytes), the target is strictly sequential: each lbu comes after the previous sb, with a nop after every load, as if the byte loads and stores alias. Our sched1/sched2 interleaves them, because the offsets from the same base are provably distinct. Constant hoisting into t-regs also differs (the target also has 0x69 in t3).

**Tried:** a `POLY_G4 *pp` pointer with `pp->r0 = pp->r0 + ...` (74.2%). Not yet tried: a different loop shape for j, or a switch outside the j loop. This needs a form where the addresses are not base+const of the same pseudo at sched time.
