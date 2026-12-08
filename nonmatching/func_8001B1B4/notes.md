# func_8001B1B4

Best: 94.81%

# func_8001B1B4: best 94.81%

This is the in-game main step: `D_80172300` scene sub-state 0 is gameplay and 1 is the exit to func_800325D0.

**Blocker:** scheduling at the very end of case 1. The target order is:
`lw D_801711D4; li a0,1; sh zero,0x48(v0); lui; jal func_8004F724; sw s0,D_801C0070 (delay slot)`.

Ours puts `sw D_801C0070` before `sh state[0]`. In sched1 the `sh` gets priority 2 and the `sw` gets 1 (see `schedtrace.py`).

**Tried:**
- swapping the two statements
- `D_801C0070 = 1`
- `u8`/`s32`/`u32` for `state`
- `u32`/array declarations of `D_801C0070`

**What the earlier fixes were:** `PlayerState *p1 = &D_80176938[0], *p2 = &D_80176938[1];` locals. The second-player `unk_54++` has to go through `D_80176938[1].unk_54` directly, not `p2`.

**Ideas not yet tried:** `D_801711D4` may be a different type (the `sh` to +0x48 could be a different struct member or a `u16*`). Also worth trying the permuter.
