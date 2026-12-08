# func_80029BD4

Best: 99.65%

# func_80029BD4

Best: 99.43%

# func_80029BD4 (level number: panel sprite + digits)

Best: 99.43% (draft.c)

## Blockers
1. **Symbol (needs config):** the target's `sprintf` argument is `lbu %lo(D_80172310)`, i.e. `D_80172300.unk_10` (SceneState +0x10), the same byte the loop reads through `t0 = &D_80172300`. splat auto-named `D_80172310` because `D_80172300` has no size. Fix: add `// size:0x24` (or larger) to `D_80172300` in config/symbols.txt, then the natural `D_80172300.unk_10` should compare equal.
2. A register difference in `alt = (D_801C1208 & 0x400) > 0;`: the target uses `andi v0` + `sltu a1,zero,v0`, ours `andi a1`. `!= 0` gives srl/andi (worse), and `> 0` is the best found. There is also a small reordering of hoisted constants (`li a2,40` before `li a1,68`).

- Permuter (user run, 50 -> 40): `alt = 0; if (D_801C1208 & 0x400) alt = 1;` instead of `alt = (… & 0x400) > 0;` -> 99.65%.
