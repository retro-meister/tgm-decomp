# func_80042F88

Best: 96.69%

# func_80042F88 — best 96.69% (draft.c)

NVRAM boot loader: reads ID at scratch 0x1F800038, compares, then 8 retry loops (sibling of func_80043358 / func_800434BC).

## Blocker
Register allocation only in the first loop. Target hoists base(D_801C0068)=s4, 1=s5, 3=s6, 0xE9=s7 and does NOT
hoist 0xE0 nor %hi(D_801C1204). Ours (draft.c, check2 written as `if (r==1) E9; else if (r==3) E9; else E0`)
gets the hoisting right (loop insn_count 59 makes 0xE0 "not desirable") but 0xE9 then has 3 uses -> refs 7 ->
highest global-alloc priority -> s4 instead of s7 (swap cycle s4..s7).

With both checks written `if (r==1 || r==3) E9 else E0` (draft_eq.c, 94.53%) 0xE9 has the right priority but the
loop has only 55 insns, so 0xE0 is also hoisted (extra s-reg, s8 used). Need ~4 extra loop RTL insns that
vanish later while keeping two 0xE9 stores.

## Tried / ruled out
- `!=`/`&&` order, switch(region), ternary in either check (all combos), goto + for-loop with check2 outside the loop (65%).
- temp `ret` for strncmp results, `u8 region` local, `i++; if (i >= 100)`, `++i > 99`.
- buf/id init order (current: i, buf, id is best), hbuf as separate pointer (adds a register copy; use casts of buf).
