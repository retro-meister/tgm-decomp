# func_80034508

Best: 95.63%

# func_80034508 — attract-mode demo playback (suggested name: `demo_play`)

Best: **95.63%** (`draft.c`). No goto. Size is 0x14 bytes short of the target (5 insns).

NOTE: draft.c includes `"../build/match/func_80034508/game.h"`. That is a copy of include/game.h with this diff
(needed for Process +0x60/+0x62 and PlayerState +0x26/+0x27). Once the diff is in include/game.h, switch back to `#include "game.h"`:

```
 PlayerState:
-    u8 pad_26[0x02];
+    u8 unk_26;
+    u8 unk_27;
 Process:
     s16 unk_5E;
+    u16 unk_60;   /* demo frame counter */
+    s16 unk_62;   /* demo caption timer */
```

## Structure
- Outer `switch (D_801711D4->state[2])`, 7 cases (jtbl_8006F62C):
  - 0: init. Loads TIM/SOUSA.TIM and TIM/T_ROGO8.TIM into 0x801C9000, clears 0x80200000, loads PLYD00.HEX (pad recording) to 0x80201000.
  - 1: builds prims in `DemoWork` at 0x801C9000 (same layout as func_80033DA4's PadView: SPRT dir/btnA/btnB/btnC/pad at 0xE0..0x1A8, DR_TPAGE[2] 0x1A8, TILEs at 0x00/0x20/0x1C8/0x1E8, POLY_FT4 bgL/bgR at 0x40/0x90, `u16 *demo` at 0x1C0). Sets up P1 (field border loop), copies the 32-byte header `D_80200000 = D_80073EC0`, loads MAP00.DAT into P1's field. Falls through to 2.
  - 2/4/6: one replay frame (DEMO_FRAME macro: feed the recorded pad word into D_801C2128/D_801C2120/D_801C42C8, run P1, draw), then an inner caption state machine on `state[3]` (case 2: jtbl 8 entries; case 4: 3-way if-tree; case 6: jtbl 14 entries with 2..9 = default).
  - 3/5: reset P1, load PLYD01.HEX + MAP01.DAT (header D_80073EE0) or PLYD03.HEX + MAP02.DAT (header D_80073F20 = D_80073EC0[3]).
- The caption text block is func_80033CC4 inlined: `static inline demo_text(index)` reproduces it exactly.
- The shared tails (unk_62 = N; state[3]++; D_801C005C |= 1; P1 flags |= 8) are cross-jumped by GCC; the DEMO_NEXT/DEMO_TIMER macros match them.

## Remaining blockers
1. **Interior-symbol relocations** (expected, not a draft problem): D_801769D2/D_8017695D/D_801769F4 (inside D_80176938), D_8007A4B4..D_8007A4FC (rows of D_8007A4B0/D_8007A4D8), D_80073EE0/D_80073F20 (D_80073EC0[1]/[3]), D_80200003.. (header bytes). Most of the remaining % comes from these.
2. **The 32-byte struct copy `D_80200000 = D_80073EC0`** (3 places): the target keeps the destination as `%lo(D_80200000+n)($s0)` and uses 3 data registers. Ours turns both src and dest into pointer temps and uses 2 data registers. In RTL both src and dest are `lo_sum` in `movstrsi_internal`. Tried: align-2 header (same result), align-4 (worse), reading data[0] before the call (+0.3%, but that's the wrong order), and a `hdr` pointer (worse). Next step: read output_block_move in GCC 2.7.2 mips.c to see when dest is turned into a temp.
3. Case 1: `lui s2,%hi(D_801769D2)` is hoisted before `func_80059000(1)` in the target (the high part lives across the call). Not reproduced yet.
4. Case 1: the constants 0xF0, 0x74, 0x7C54, 0x80 and 0x10 sit in s0..s3 right after the init calls. Try named locals set just before each block (the "constant reused from a register" lesson).
5. Inner jump-table dispatch: the target puts `sll v1,v1,2` in the beqz delay slot, ours puts `lui`. Run schedtrace.
6. Small store-order differences in btnB/btnC x0/y0 (chained assignment variants) and `li v1,30` placement in inner case 5.
7. The pad read: the target does `lw v1; move v0,v1; lhu a0,0(v1)` (post-increment copy). Ours skips the move. Tried s32/u32/s16 `pad` and split `w->demo++`, with no gain.
