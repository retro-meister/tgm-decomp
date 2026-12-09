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
