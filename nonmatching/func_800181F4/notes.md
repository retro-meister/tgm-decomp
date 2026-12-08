# func_800181F4

Best: 81.84%

# func_800181F4: best 81.84% (draft.c)

Twin of func_80018808 (see its notes.md). It differs in the colours (0x80/0x60 cells, bars 0x40/8/0x10/0x20), the OT offset (+0x80), and the uv mirror test: `p->flags & 0x10000000 ? p->unk_88[2] != 0x800 : p->unk_88[2] == -0x800` (offset 0x8C, an `lh`; game.h has it inside `s16 unk_88[4]`). In the target, x0 is t3 and x1 is t2.

**Blocker:** the same hoisting/spill pattern as func_80018808. The target hoists base, base+1, base+9 and base+10 (addiu, spilled) and `(int)item`, but this time it does NOT hoist `&D_80079E88[type]` (recomputed every j iteration). `item` is a stack byte. pc goes in s6 and p stays on the stack (ours keeps p in s8). The draft is just the 80018808 draft adapted. Fix 80018808 first and port the result here.
