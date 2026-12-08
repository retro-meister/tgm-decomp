# func_8004E908

Best: 96.21%

# func_8004E908 (87.96% - blocked on `include/gtemac.h` `gte_ldv3` & `gte_stsxy3_ft4`)

## Blockers
Every instruction outside the two GTE macro expansions matches 100%. The only differences are in `include/gtemac.h`:
1. **`gte_ldv3(r0, r1, r2)`**: Target loads all three pointers into `$12`, `$13`, `$14` (`$t4`, `$t5`, `$t6`) first and then executes the six `lwc2` instructions:
   ```c
   #define gte_ldv3(r0, r1, r2) __asm__ volatile( \
       "move $12, %0\n\t" \
       "move $13, %1\n\t" \
       "move $14, %2\n\t" \
       "lwc2 $0, 0($12)\n\t" \
       "lwc2 $1, 4($12)\n\t" \
       "lwc2 $2, 0($13)\n\t" \
       "lwc2 $3, 4($13)\n\t" \
       "lwc2 $4, 0($14)\n\t" \
       "lwc2 $5, 4($14)" \
       : : "r"(r0), "r"(r1), "r"(r2) : "$12", "$13", "$14")
   ```
   Currently `include/gtemac.h` reuses `$12` three times interleaved with `lwc2`.
2. **Missing `gte_stsxy3_ft4(p)`**: Target uses the official PsyQ `gte_stsxy3_ft4` macro (storing `$12/$13/$14` to offsets `+8/+16/+24` of a `POLY_FT4 *` via a single `move $12, %0`):
   ```c
   #define gte_stsxy3_ft4(p) __asm__ volatile( \
       "move $12, %0\n\t" \
       "swc2 $12, 8($12)\n\t" \
       "swc2 $13, 16($12)\n\t" \
       "swc2 $14, 24($12)" \
       : : "r"(p) : "$12", "memory")
   ```
   Currently `draft.c` falls back to `gte_stsxy3(&p->x0, &p->x1, &p->x2)`. Once `include/gtemac.h` has `gte_ldv3` updated and `gte_stsxy3_ft4` added, `func_8004E908` should reach 100.0%.

- GTE macros in include/gtemac.h were updated to the forms the target uses (gte_ldv3 loads $12/$13/$14 up front, gte_stszotz uses move $12 + $13, new gte_stsxy3_ft4). With those this draft went 87.96% -> 96.21%; the rest is scheduling of the sh stores/addiu around the struct setup before the GTE block.
