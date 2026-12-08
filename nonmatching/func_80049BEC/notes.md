# func_80049BEC

Best: 90.73%

# func_80049BEC (88.07% - blocked on `include/gtemac.h` `gte_stszotz`)

## Blockers
1. **`include/gtemac.h` `gte_stszotz` mismatch**: Currently `include/gtemac.h` defines `gte_stszotz(r0)` without `move $12, %0` and using `$12` (`$t4`) for `mfc2`/`sra`/`sw`:
   ```c
   #define gte_stszotz(r0) __asm__ volatile( \
       "mfc2 $12, $19\n\t" \
       "nop\n\t" \
       "sra $12, $12, 2\n\t" \
       "sw $12, 0(%0)" \
       : : "r"(r0) : "$12", "memory")
   ```
   Target emits the standard PsyQ `gte_stszotz(r0)` form using `$12` (`$t4`) for the address and `$13` (`$t5`) for the value:
   ```c
   #define gte_stszotz(r0) __asm__ volatile( \
       "move $12, %0\n\t" \
       "mfc2 $13, $19\n\t" \
       "nop\n\t" \
       "sra $13, $13, 2\n\t" \
       "sw $13, 0($12)" \
       : : "r"(r0) : "$12", "$13", "memory")
   ```
   Because the current macro omits `move $12, %0`, GCC hoists `0x1F800030` into `$v1` at the top of the function instead of materializing it in `$a2` before each `gte_stszotz` and in `$v1` before the final load.
2. **Stack frame size (`-0x28` vs `-0x20`)**: Target reserves 8 extra bytes (`0x10($sp)..0x17($sp)` unused) before `$s0`/`$s1`/`$ra`. Once `gte_stszotz` is updated in `include/gtemac.h`, check whether the extra 8 bytes come from an unused local or a macro/clobber side effect.

- After the include/gtemac.h update (gte_stszotz now move $12 + $13 form): 90.73%. Remaining: the 8 extra stack bytes (frame -0x28 vs -0x20) and scheduling.
