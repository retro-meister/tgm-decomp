# func_8001B3B8

Best: 99.9%

# func_8001B3B8

Best: 99.87%

# func_8001B3B8: versus-mode round state machine

**Best: 99.87%.** Draft: `build/match/func_8001B3B8/draft.c`. No goto, asm, pragma or volatile.

## Blockers

### 1. Interior-symbol relocations (C cannot fix these; they need `config/symbols.txt`)

| Target reloc | What our C emits | Real meaning |
|---|---|---|
| `D_80172302` | `D_80172300+2` | `D_80172300.state` |
| `D_80172304` | `D_80172300+4` | `.timer` |
| `D_8017695D` | `D_80176938+0x25` | `D_80176938[0].unk_25` |
| `D_80176F05` | `D_80176938+0x5CD` | `D_80176938[1].unk_25` |
| `D_801C1220+0xEFE` | `D_801C2120-2` | `D_801C2120[unk_06 - 1]` |

- `D_80172300` needs a size (the VsMatch struct, at least 0x24 bytes) so the interior symbols are dropped.
- `D_80176938` is the PlayerState array, 2 × 0x5A8 bytes.
- The `D_801C1220+0xEFE` case is a symbolization artifact. 0x801C211E lies just before `D_801C2120`, inside `D_801C1220`'s 0xF00 size, so splat names it from `D_801C1220`.
- Once these are fixed, the score should be close to 100% apart from item 2.

### 2. Case 7, second spawned object: `obj->arg = D_80172300.sub++;`

In the target:
- The `lui`/`addiu` of `&D_80172300` comes before the `sb type` store.
- The new `sub+1` is stored to the global before `obj->arg`.

Ours follows source order. Spellings tried:

| Spelling | Result |
|---|---|
| `obj->arg = D_80172300.sub; D_80172300.sub = obj->arg + 1;` | Fixes the lui order; register/order diff remains (99.88%, unnatural) |
| `i = sub++; obj->arg = i;` | No better |
| `obj->arg = sub; sub++;` | No better |
| `unk_0E` store before `arg` | No better |
| Swapping `active`/`type` | No better |

## Notable spellings that were needed
- The PsyQ comma-expression macros `setRGB0`, `setXY4`, `setXYWH` and `setUV4` are required. Separate statements change constant hoisting and store order.
- Primitive addresses are written directly: `setXY4(&vs->ft4[0][D_80179770], consts...)`. Taking a `p` pointer local flips the `addu` operand order.
- One shared temp `i` (s1) serves as loop counter, delta, colour, width, and `func_800491D0()` result.
- `val` (s3) serves as both the grey level and the spawned object's y.
- `j` (t0) serves as both height and the blink mode in case 7.
- An unused `RECT rect;` local is needed to reach the 56-byte frame.
- Case 6 uses block-local `PlayerState *a = &D_80176938[0], *b = &D_80176938[1];`, but `D_80176938[1].unk_54++` goes through the array, not `b`.
- Case 10's object loop is `Object *o = D_80185BE0; for (i = 0; i < 0x6A; i++, o++) o->state = 2;`.
- `D_801C005C` and-chains are written as separate `&=` statements, which gives a single store.
- Case 7 end-of-round: `if (wins[0] >= n || wins[1] >= n) {...} else {round 99}`. The `unk_06 == 0` path is `else if (wins[0] >= n) { if (wins[1] >= n) draw; else P1-loses } else P2-loses`.

## Permuter hit (2026-12-09)
- `do { obj->arg = D_80172300.sub++; obj->unk_0E = 0xCC; obj->unk_AA = x; } while (0); obj->unk_AE = val;` (loop-note scheduling barrier) gives 99.92 (score 60). Probably a spawn macro in the original; not applied yet.

## 2026-12-09 BFM sched.md S2 pass (subagent): still 99.90%
- Residual: in case 7's 2nd spawn, the target schedules `lui/addiu &D_80172300` above `sb 6,2(s0)` (obj->type); ours keeps the sb first.
- S2 "create the boost" with a fresh single-set block local (`u8/s32 n = sub; sub = n + 1; obj->arg = n;`, `n = sub++`, `n = sub + 1` and others): 99.90–99.91%. No real fix (a5/a6, which store arg before updating sub, are +0.01).
- All 24 orders of the active/type/arg/unk_0E stores: best is the current order.
