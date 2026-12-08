# func_8002EC34

Best: None%

Best match: 84.13% (up from 76.66%).

Exact blockers:
1. In loops 1 and 2 (`func_8006DA14(buf, 4, 0)` and `func_8006DA14(buf, 4, 4)`), target hoists `lui s3, %hi(D_8006EE28)` into both loop preheaders (`0x80` and `0xd0`) and shares `0xfc: jal sprintf; addiu a1, s3, %lo(D_8006EE28)`. Our code only loads `lui a1, %hi(D_8006EE28)` at the shared `sprintf` block (`0xec`), which also avoids needing `s4` (target saves `s0..s4`, ours saves `s0..s3`).
2. In loops 3-6 (`func_8006DA14(&D_801859F0 / &D_801C1204, 2, ...)`), target keeps `li v1, 2; beq v0, v1, ...` inside each loop instead of hoisting `li s1, 2` before the loop, whereas GCC hoists `li s1, 2` in our draft.
3. In the `ok:` block (`0x270`), our `D_801C007A = 0;` is scheduled before `D_801711D4->state[2] = 3;` instead of after `D_801711D4->state[3] = 0;`.

Tried and ruled out:
- `break; if (i == 3)` (adds explicit `bne s0, 3`, drops to 68.02%).
- `if (i == 2)` inside the loop (drops to 78.21%).
- `while (func_8006DA14(...) != 2)` (drops to 82.22%).
- `u32`/`s16` return types for `func_8006DA14`.
- Moving `buf = (char *)0x1F800100` before vs after the `if`.
