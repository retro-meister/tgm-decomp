# func_8003AC14

Best: 97.26%

Best match: 97.26% (same instruction count 124/124; 97.58% without the local `sv` variable, which moves `lui` after `rtps`).

Exact blocker:
In `local-alloc`, `sv = (SVECTOR *)0x1F800000` (pseudo 83, prio 4444) gets `v0` instead of `v1`, swapping `v0`/`v1` with the temp for `task->unk_AA = sv->vx` (pseudo 123, prio 3333). That false register dependency causes `sched2` to reorder 4 instructions (`e4..fc`) around `lui a0, %hi(D_80074164)`. Everything else (including `setRGB0`/`setRGB1`/`setRGB2` macro expansion, GTE `rtps`, stack spill of `work`, and all loops) matches 100%.

Tried and ruled out:
- Moving `sv = (SVECTOR *)0x1F800000` to top of function (97.26%, same `v0`).
- Moving `sv = (SVECTOR *)0x1F800000` after `gte_ldv0` / `gte_rtps` (95.71%).
- Inlining `((SVECTOR *)0x1F800000)` with no local `sv` (97.58%, emits `lui t0, 0x1f80` after `rtps` + extra `move v1, t0`).
- Reordering `D_80074164` loads or using a `u8 *c` pointer (97.09% / 94.02%).
