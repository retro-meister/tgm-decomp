# func_80054158

Best: 97.98%

# func_80054158 — best 97.98% (draft.c)

Cartridge flash routine (AMD-style command sequence 0xAAAA/0x5555 to 0x1F000AAA/0x1F000554 window,
bank select via *(u16 *)0x1FB00000 = bank - 1; word program 0xA0A0, src u16 array, size in bytes),
polling DQ5|DQ13 (0x2020) for timeout.

Blocker: a single `break 1` (0x0001000D) instruction in the polling loop's "not done yet" path.
GCC 2.7.2 never emits break code 1 (div checks are break 7 / 6), so the original had an inline
`asm("break 1")` debug trap there. Everything else in draft.c is instruction-identical; the only diff is
the missing break (and the branch offsets it shifts). Cannot be matched under the no-asm rule;
the C with an `asm("break 1");` after the inner `if` would match.

Note: target.s shows the dst increment as `addiu a3,a3,%lo(D_1F400002)` — a bogus splat reloc on a plain
`addiu a3,a3,2`; the symbol D_1F400002 should be removed from symbols so the diff is clean.
