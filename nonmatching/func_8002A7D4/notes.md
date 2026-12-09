# func_8002A7D4

Best: 99.62%

# func_8002A7D4: level gauge and level counter HUD (best 99.62%)

Draws the level gauge for each player: two POLY_G4 in D_8012B428[buf][4], where [i] is the background and [i+2]
is the fill bar. The bar flashes green/yellow via D_80072548 when level >= 20 or flags & 0x800000. Then it draws
the current level (ps->unk_62) and the section limit as digits.

## Fixes in this session (97.50 -> 99.62)
- `D_80176EE0` is `&D_80176938[1]`, held in a local `ps1 = &D_80176938[1];` that is set AFTER pos[0]/pos[1].
  ps1 gets spilled with REG_EQUIV, so reload rematerialises it as `lui t0/addiu t0` in the prologue and as
  `lui s3/addiu s3` in the loop. That fixed both the prologue delay slot (`move s5,zero`) and the loop lui.
  If ps1 is assigned first, a stray dead `lui` stays behind (97.57).
- The level clamp is a `static inline s32 clamp(s32 v) { return v < 0 ? 0 : v > 20 ? 20 : v; }` called with the
  quotient. The inline gives the extra result register (v1) before `lv` (a3).
- `if (ps->unk_62 > lim)` rather than `lim < ps->unk_62` (fixes the lhu/sll order near the end).

## Remaining blocker (one instruction)
Target: `sra v0 ; move a0,v0 ; bltz a0 ; move v1,v0 ; slti v0,a0,21`. The inline param copy P (a0) survives and
both compares use it, while the result R is copied from the quotient D (v0).
Ours: cse removes P (D stays the canonical register because P does not live outside the cse basic block), so
the compares use D and then R. In cse.c make_regs_eqv, P only becomes canonical if it lives past the cse block
and longer than D. The original probably makes the compared value live longer or come from another block.
Not found yet.

Tried with no gain (all <= 99.62): if/return and if/assign inline bodies, two-param clamp(v, lo, hi), const
param, s16 return/param, `long`/`int` types, nested min20 inline, division inside the inline, user var `v` in
the caller (`v = ...; lv = clamp(v)`, `v /= 0x10000`), non-inline ternary or if chains, `>= 21`, `20 < v`,
casts on the arms.

## 2026-12-09 retry (coordinator): still 99.62%
More ruled out: quotient stored first in `n`, `lim` or `lv` before `clamp()` (99.62%, no change); caller-side ternary/if chains on `n`/`lv` (98.1–99.3%); the flags check folded into the clamp statement as if/else or ternary (96.2%); the full expression written three times as a macro (98.1%); `>> 16` (97.7%); `ps->unk_62` without the s16 cast (99.4%); inline bodies with a separate result `r = v` and if chains (96.8–98.9%).
Theory still open: P has to be used past a label (outside cse's extended block) so make_regs_eqv keeps it canonical.
