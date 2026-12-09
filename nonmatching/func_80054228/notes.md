# func_80054228

Best: 95.88%

# func_80054228

Best: 83.96%

# func_80054228

Best: 83.96% (blocked on two inline `asm("break 1")` — unmatchable under no-asm rule)

## Blocker
- Two `break 0x1` (`0x0001000D`) instructions at `+0x170` (erase polling loop) and `+0x1d4` (program polling loop). GCC 2.7.2 cannot emit `break 1` from pure C.
- Secondary diff: target uses `lui $at, 0x1fb0; sh reg, 0($at)` at each bank-register store (frame `-0x38`), whereas pure C hoists `0x1FB00000` into `$a1` and spills across `func_8006289C(0)` (frame `-0x40`). Removing `volatile` on `0x1FB00000` only moved score to 84.03%; kept original `volatile` MMIO form.

## Update
`BREAK(0x400)` (include/common.h) now emits the target `break 1` (maspsx splits N into N>>10, N&0x3FF). With both breaks placed, draft.c scores 84.37%. What remains is the frame size (0x38 vs 0x40) and the `lui at,0x1fb0` bank-register stores.

## Update (2026-12-09): 84.37% -> 95.88%
- The bank register is a plain (non-volatile) store `*(u16 *)0x1FB00000 = b` wrapped in `#define SET_BANK(b) do { ... } while (0)`. Without the do-while, cse shares one address pseudo between the two in-loop stores, and loop.c then hoists it into a1 and spills it across func_8006289C. That spill also caused the 0x40 vs 0x38 frame size. With the barrier, each store becomes `lui at; sh` as in the target, and the frame is 0x38.
- In the `next_bank != 0` arm, put `SET_BANK(next_bank - 1)` before `erase_base = 0x1F400000` (+5%).
- Initial bank: `SET_BANK((addr - 0x1F400000) >> 22); bank = (addr - 0x1F400000) >> 22;` (+2.7%), so the store takes the unmasked value.
- Remaining:
  - The target builds erase_base in a temp (`lui v1; move s0,v1`) and does the 6 command stores through v1, with polling through s0. Ours stores through s0. Inline helpers for the wait or for the whole erase sequence made no difference.
  - The then/else layout of `next_bank == 0` (target: 0x1F00 arm falls through).
  - s2..s5 register rotation.
