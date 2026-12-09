# func_80020F30

Best: 74.0%

# func_80020F30

Best: 74.00% (permuter candidate / CSE mystery)

## Blockers
1. CSE shares the `0x80000` constant (`lui s0, 0x8`) across `if (!(D_80176968 & 0x80000)) func_80022D74(0);` via `-fcse-skip-blocks`, adding `$s1` and growing frame `-24` -> `-32`. Target rematerializes `lui v1, 0x8` twice.
2. Target materializes `lui v1, %hi(D_801C0068); addiu a0, v1, %lo(D_801C0068); lbu v1, 6(a0)` without CSE folding `&D_801C0068 + 6`, and emits `addu a1, s0, a1` (ours: `addu a1, a1, s1`).

## Tried
- Using `game.h` types (`D_80176938[0/1].flags`, `HudPrims *h = &D_80172394`, `D_801C0068.unk_06`): 58.50% (CSE also shares `&D_80176938` into `$s1`).
- `else {}`, `do {} while (0)`, `goto` label between the two `if`s, swapping `p`/`s` init order: 74.00%–74.12% (none break `-fcse-skip-blocks` or stop `&D_801C0068 + 6` folding).
