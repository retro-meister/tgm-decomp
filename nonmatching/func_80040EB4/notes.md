# func_80040EB4

Best: 99.4%

# func_80040EB4

Best plausible: 99.40% (draft.c, unchanged from the previous attempt; the C is correct).

## Remaining blocker: the yaw block
The target computes q = (dx<<12)/len after c's division, then does `negu v0,v0; sh [0][2]; negu v0,v0; sh [2][0]`.
That is a real double negation of one register: m[0][2] = -q and m[2][0] = -(-q).

## What this attempt found (from RTL dumps)
- When s is SImode, **CSE** folds -(-q) back to q. This happens with `t=-s; ..-t`, with `s=-s; store; s=-s; store`, and with `-mp->m[0][2]`.
- When the intermediate is s16 (HI), CSE keeps both negs, but **combine** then folds them. It does this even when the first neg's result is used between the two negs, by splitting a 2-set PARALLEL.
- Combine is blocked only when the second neg's operand is not a fresh copy:
  * `s16 t; s32 u; t = -s; u = -t; m[0][2] = t; m[2][0] = u;` scores 99.25%. Both negu are present and in the right order, and the divs are in the right order. The only problem is an extra `sll/sra 16` sign extension of t before the second negu.
  * The double negu comes out exactly, in place, if the yaw sine is a **user variable that is still live after the inner if**. CSE then keeps that variable as the canonical register instead of the div temp, so `t = -t; store; t = -t; store` survives. See t2.c: it uses a separate `s32 t` for the yaw sine and reuses `t = func_8006201C(...)` for ang.vx later. It scores 96.57%. It now has the exact `negu a3,a3 / sh / negu a3,a3 / sh` shape, but sched1 hoists t's div (`t /= len`, which combine merges into `div t,t`) ahead of c's div. The register allocation shifts from that.
- Next step: in the t2.c approach, find a spelling that keeps t's div after c's div. A file of candidates is in v8.txt (not yet run): `t = -(t/len)`, the neg placed before the D_80179788 copy, `c = flat<<12; c /= len;`, and similar. Also try other later uses of the yaw variable that keep it live (for example the sqrt result `flat`-style reuse).
- A trap to avoid: variant_best.c / s2.a1 scored 99.63%, but it stores +q into m[0][2], which is semantically wrong. Do not use it.

## 2026-12-09 retry (coordinator): still 99.40%
Target semantics confirmed: q = (dx<<12)/len computed after c's div; `negu v0,v0; sh [0][2]; negu v0,v0; sh [2][0]`, so v0 is dead after the second store.
Ruled out:
- do-while(0) barriers between or around the two negations (`s = -s; store; do{}while(0); s = -s; store`, `do { s = -s; } while (0)` twice, and similar): 94.9–97.3%. CSE still folds -(-q).
- positive `s /= len` then `s = -s` with the stores `s, -s` / `-s, s`, or `s = -(s / len)`: 96.5–98.6%. The div result goes into a temp, and CSE stores the temp instead of re-negating.
- the v8.txt candidates on t2.c: all 96.57% or lower. Also `t = flat; … t = (t << 12) / len;`, `t = s / len`, `flat <<= 12`: 96.1–96.6%. In every t2 form, sched1 places t's div before the dz loads (schedtrace: our div sits at `t = flat << 12`'s source position).
- the current `s` draft with a double negate and `s` reused later for ang.vx (three tails): 95.3–95.6%.

## 2026-12-09 enumerator run (enum_yaw.py, about 17k variants in 3 runs, about 80 s each at -j16)
`uv run python nonmatching/func_80040EB4/enum_yaw.py --c <draft> -j16 [--mode gaps|named]` enumerates the inner yaw block:
sine variable s/t, dx form, c form, 9 negation forms, div position, store order, a later reuse of the sine variable, and do-while(0) barriers (named positions, or every subset of 1–3 statement gaps). Each result is flagged when our code has the target's `negu X,X; …sh X…; negu X,X` shape.
Findings:
- No variant beats 99.40%. Where the div sits in the source has no effect: sched1 decides the div order.
- **Why our t div comes first:** `divmodsi4` only clobbers scratch registers, so sched1 sees no dependency between the two divs. q's chain (`negu, sh, negu, sh`) is longer than c's (`sh`), so q's div gets higher priority and is placed first. A do-while(0) barrier between the divs and the negations gives both divs one common successor, so they get equal priority and source order wins. That fixes the div order (variant t-N1-1-chain-cfirst-A-before_negs).
- **Why the double negu needs t to be live later:** cse1 ends a block at NOTE_INSN_LOOP_END (cse.c `cse_end_of_basic_block`, `! after_loop` check), but cse2 runs with after_loop=1 and ignores those notes. Without a later use of t, **cse2** folds -(-q) (the RTL neg count drops from 8 to 7 at cse2).
- **Why that conflicts with the target:** the target keeps q in v0, ahead of the block-local temps, which all shift down one register (swap cycle a2→a3→v0→v1→a0→a1). That looks like q was local-allocated (used in one basic block only), not a global t used after the if. With t global, local-alloc gives v0 to the temps first, and t ends up in a3.
- Best with the double negu: 98.65% (t, barrier before the c line, later reuse kept), but its div order is wrong. Best with barrier plus correct div order: 96.3–97%.
- **Open lead:** the target RTL may be `D = div; B = -D (D dies); store B; C = -B (B dies); store C`, with local-alloc tying D/B/C to v0. That needs a spelling where cse2 and combine don't fold -(-D): for example a real CODE_LABEL between the m[0][2] store and the second neg (a label ends both the cse2 block and the combine block).
