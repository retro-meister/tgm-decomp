# func_80054074

Best: 98.25%

# func_80054074 — best 98.25% (draft.c)

Cartridge flash routine (AMD-style command sequence 0xAAAA/0x5555 to 0x1F000AAA/0x1F000554 window,
bank select via *(u16 *)0x1FB00000 = bank - 1; chip erase 0x8080/0x1010, then func_8006289C(0) wait),
polling DQ5|DQ13 (0x2020) for timeout.

Blocker: a single `break 1` (0x0001000D) instruction in the polling loop's "not done yet" path.
GCC 2.7.2 never emits break code 1 (div checks are break 7 / 6), so the original had an inline
`asm("break 1")` debug trap there. Everything else in draft.c is instruction-identical; the only diff is
the missing break (and the branch offsets it shifts). Cannot be matched under the no-asm rule;
the C with an `asm("break 1");` after the inner `if` would match.
