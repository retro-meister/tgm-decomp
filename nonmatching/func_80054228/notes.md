# func_80054228

Best: 84.37%

# func_80054228

Best: 83.96%

# func_80054228

Best: 83.96% (blocked on two inline `asm("break 1")` — unmatchable under no-asm rule)

## Blocker
- Two `break 0x1` (`0x0001000D`) instructions at `+0x170` (erase polling loop) and `+0x1d4` (program polling loop). GCC 2.7.2 cannot emit `break 1` from pure C.
- Secondary diff: target uses `lui $at, 0x1fb0; sh reg, 0($at)` at each bank-register store (frame `-0x38`), whereas pure C hoists `0x1FB00000` into `$a1` and spills across `func_8006289C(0)` (frame `-0x40`). Removing `volatile` on `0x1FB00000` only moved score to 84.03%; kept original `volatile` MMIO form.

## Update
`BREAK(0x400)` (include/common.h) now emits the target `break 1` (maspsx splits N into N>>10, N&0x3FF). With both breaks placed, draft.c scores 84.37%. What remains is the frame size (0x38 vs 0x40) and the `lui at,0x1fb0` bank-register stores.
