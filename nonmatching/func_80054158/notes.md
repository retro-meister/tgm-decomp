# func_80054158

Best: 98.08%

# func_80054158

Best: 98.08% (blocked on inline `asm("break 1")` — unmatchable under no-asm rule)

## Blocker
Every instruction in `draft.c` matches the target except a single `break 0x1` (`0x0001000D`) at `+0x94` inside the DQ5|DQ13 polling loop (which shifts 4 branch offsets). GCC 2.7.2 never emits `break 1` from pure C, and there is no `break` macro in `include/`.
