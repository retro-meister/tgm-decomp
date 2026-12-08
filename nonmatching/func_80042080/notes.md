# func_80042080

Best: 99.85%

# func_80042080 — best 99.85%

Instruction stream is identical to the target (412/412 insns, no structural hunks). What's left is one register swap
in case 4 (the GTE block):
- target: `lui a1,%hi(D_80185BC8)`, then `addiu a2,a1,%lo` (the full address used as the gte_ldv0 asm input)
- ours: hi in a2, address in a1.

Both are local-alloc pseudos in block 32: 210 = address (5 refs over 82 insns, prio 1219) and 211 = hi
(6 refs over 100 insns, prio 1200). Ours allocates the address first, so it gets a1. To match, hi has to rank
first: about 2 fewer insns between the hi birth (insn 521) and the address birth (insn 522, which sched1 sinks
to just before the first ldv0 asm), or a longer address lifetime.

## What fixed things (in order)
- Task struct: player at 0x40C, so `Flash w` is at 0xC with f4[4], count, top, hit (Flash is 0x68 bytes because it's aligned)
- case 3: `w->top = w->count/2; w->count -= w->top; w->top++;`
- k reused as the D_80179770 buffer index and as the case-4 row loop variable. This puts it in t0 like the target.
- f/f2 assigned after rtps, with f2 assigned between the two stsxy calls
- case 4 stores in order vz, vy, vx
- the f4 colour loop sets b0 in both if/else arms (cross-jumped later). This raised the 250 constant's priority above w (s2/s3 swap fixed).

## Tried with no effect on the a1/a2 swap
- every order of the k/vz/vy/vx statements
- temp locals for w->top / w->top*14
- inlining f/f2 (scores the same)
- the `gte_ldv0(&D_80185BC8[0])` and `->vx` forms
- `vy = vy + ...` and (s16) casts
- long/int for z0/z1
- `vx -= 140` (worse)
- putting the f assignment before ldv0 (worse)

The column variable in case 4 really does share z0's stack slot (sp+0x10), so z0 is reused for it.
