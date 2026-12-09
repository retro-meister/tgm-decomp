# func_80020F30

Best: 74.0%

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

## Retry 2026-12-09 (coordinator)
- Inlined per-player helper `chk(flags, i)`: 74.00%. Inline helper returning the test (`chk(&D_80176968)`): 51.58%.
- Early `return` on `s->unk_06`: 74.00%. Swapped s/p init: 74.12%.
- Labels or `do { } while (0)` inside each if body (to stop cse path-following over the skipped block): 74.00%.
- Bitfield flags (`u32 b19 : 1`): 70.22%, but the frame becomes -24 with only s0 saved, like the target. So the constant not being shared is the whole register problem; the bitfield gives srl/andi instead of lui/and.
- Still open: why the target's `&D_801C0068` address is not folded into `lbu 6(a0)`.
