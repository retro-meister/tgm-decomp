# func_80031558

Best: 98.64%

# func_80031558

Best: 98.3%

# func_80031558 (0x80031558)

- Best match: **98.30%** (`build/match/func_80031558/draft.c`), exact insn count (149/149).
- Exact blocker: In block 4 (`0x1cc`–`0x1f4`, between zeroing `D_80170298` and zeroing `D_801C1214`), `sched1` places `li i, 8` (insn 293, prio 1) before `li 4096` (insn 270, prio 1) and `lui D_801C1214` (insn 287, prio 1), which causes `i` to get `a0`, `p` to get `v1`, and `4096` to get `v0` instead of target's `4096` in `v1`, `p` in `a0`, and `i` in `v0` (with `li v0, 8` scheduled after `lw a0, 0(v0)`).
- Everything from `0x0`–`0x1c8` and `0x1f8`–`0x250` matches 100%.
- Tried and ruled out:
  - Reordering `p` vs `i` in `mat_zero` (`s32 i = 8; s32 *p = ...` matches `0x1f8`–`0x250` 100%, `p` before `i` drops to 96.98%).
  - `for (i = 8; i != 0; i--)`, `for (i = 0; i < 8; i++)` with `u32 i`, `while (i--)`.
  - Different store orders for `m->m[0][0]`, `m->m[2][2]`, `m->m[1][1]` and `s32 one = 0x1000`.

- Permuter (user run, 260 -> 60): load 0x1000 into a register once (reusing loop counter i) for the second diagonal init -> 98.64%. Reusing i is a placeholder; a dedicated local may be more natural.
