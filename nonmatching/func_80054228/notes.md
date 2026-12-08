# func_80054228

Best: 83.96%

# func_80054228 (83.96% - stalled on `break 1` inline asm)

## Summary
Sony ZN-2 flash ROM writer (`0x1F000000` / `0x1F400000` flash ROM, `0x1FB00000` bank select register, AMD/Fujitsu 29Fxxx unlock/erase/program sequences).

## Blockers
1. **Two `break 1` (`0x0001000D`) instructions** at `0x80054398` (erase polling loop) and `0x800543FC` (program polling loop). GCC 2.7.2 cannot emit `break 1` from pure C (division emits `break 7`); the original source used an inline `asm("break 1")` macro (forbidden by project rules).
2. **Bank register `0x1FB00000` hoisting / stack frame size**: Target uses `lui $at, 0x1fb0; sh reg, 0($at)` at each store (frame `-0x38`), whereas our pure-C draft hoists `0x1FB00000` into `$a1` and spills it across `func_8006289C(0)` (frame `-0x40`).
3. **Erase timeout branch layout**: Because `break 1` is missing, the `(*erase_base & 0x2020) == 0x2020` branch inverts and places the dummy read inline rather than jumping back to `0x80054324`.

## Notes
- `volatile u16 *` is genuinely required for the hardware MMIO flash ROM registers (`0x1F000000`, `0x1F400000`, `0x1FB00000`).
- Sibling `func_80054074` (flash chip erase) is inlined inside `func_80054228` and likely shares the same `break 1` macro.
