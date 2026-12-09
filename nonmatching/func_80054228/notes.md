# func_80054228

Best: 99.69%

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

## Update 2 (2026-12-09): 95.88% -> 99.69%
- Second pointer `p` for the erase commands, assigned chained in each arm (`erase_base = p = 0x1F000000;` / `erase_base = p = 0x1F400000; SET_BANK(next_bank - 1);`). The 6 command stores go through p and polling goes through erase_base. This reproduces the target's `lui v1; move s0,v1` (+3.5%).
- `SET_BANK(++bank);` instead of `bank++; SET_BANK(bank);` (+0.29%).
- Remaining: only s4/s5 swapped between bank and i. Global-alloc priority: bank 3658 (refs 10, live 82) > i 3076 (refs 8, live 78). The target needs src > i > bank, so i must land in (3658, 3750).
- Tried with no effect:
  - every declaration order
  - statement order in the init branches and in the bank-switch block
  - loop forms: for/while, increment placement
  - types for i and next_bank
  - plain stores vs macro at each SET_BANK site (only the middle one needs the barrier)
  - reusing i for the initial bank value (overshoots: i rises to 4814 and rotates base/src)
