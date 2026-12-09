# func_8004E908

Best: 96.21%

# func_8004E908

Best: 96.21% (blocked on `include/gtemac.h` `gte_ldv3` definition)

## Blocker
In target (`0x8004E9C0`–`0x8004E9E8`):
```
move  t4, s1
addiu v0, s1, 8
move  t5, v0
addiu v0, s1, 16
move  t6, v0
lwc2  $0..$5
```
`addiu v0, s1, 8` sits BETWEEN `move t4, s1` and `move t5, v0`, and `addiu v0, s1, 16` sits BETWEEN `move t5, v0` and `move t6, v0`. That cannot happen when `gte_ldv3` is a single `__asm__` block taking `"r"(r0), "r"(r1), "r"(r2)` (GCC must materialize all three inputs before the asm, so `addiu v1, s1, 8` and `addiu v0, s1, 16` float above the `sh` stores and perturb `sh a0, 8(s1)` / `sh a0, 24(s1)`).

The real PsyQ `inline_c.h` splits `gte_ldv3` into separate asm statements for each `move $12/%0`, `move $13/%1`, `move $14/%2` followed by the `lwc2` block (note: check other `gte_ldv3` callers in `src/` if updating `include/gtemac.h`).
