# func_8001AC1C

Best: 99.06%

# func_8001AC1C — stalled at 99.06%

Best: `draft.c` (99.06%, unk_11 store before D_801C006E). Everything matches except the last block: target emits
`sh zero,0x22(a0); sh zero,0x20(a0)` (D_80172300.unk_22/unk_20 = 0) right before `sb zero,0xC(a0)`,
ours has sched2 sink them below `li v1,-0x4001` (schedtrace: equal priority 1, sched2 "greater
potential hazard" tie-break; sched1 order was already the target order).

Tried / ruled out:
- all 120 permutations of the 5 D_80172300/D_801C006E stores (best 99.06%, unk_0C first-ish orders, still not 100)
- all 125 interleavings of those stores with the 4 D_801C005C ops (no change)
- D_801C005C as one expression / `|= 0x820` / reordered ops (no gain)
- accessing D_80172300 through a local `SceneState *s` pointer (no change)
Untried: D_801C006E as `D_801C0068.unk_06` (would change the reloc symbol), different SceneState
field types, permuter.
