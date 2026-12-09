# func_8005326C

Best: 96.98%

# func_8005326C — MATCHED (100%)

Things that made it match:
- Swapped `setRGB*/setXY4` for the PsyQ macros. Before that the file had no macros, so they compiled as implicit calls.
- One `s32 y` holds three things: the POLY_G4 pointer in the case 0 loop (through `(POLY_G4 *)y` casts), y in case 1, and the 100 in cases 2/3. That keeps it in s0 and pushes `p` onto its stack arg slot. This is the "one variable reused" lesson. The int/pointer cast is a bit ugly, but no cleaner spelling gives the same pseudo.
- `i` is shared by: the inner loop of case 0's first loop, the g4 loops, case 1's sprite loop, and the `8 - unk_10` delta in case 3. `j` is only the outer loop counter in case 0 (t0).
- The prologue is an inlined `func_80053144(p->unk_34)` (static inline copy).
- `SET_SPEED` is an if/else store, which makes GCC re-read `unk_10`. Clamp is `v < 0 ? 0 : v > 255 ? 255 : v`.
- Case 1: `y = i * 8 + (200 - s->unk_0A) + sum`. Each arm calls `func_8005018C` itself, and x/y are set with `setXY0`.
- Case 3: r/g/b are loaded first and `i` is subtracted afterwards. x/y are set with `setXY0`.
- Case 2's final colour stores use `q = D_801606E0; ... q++;`.

## Coordinator review (100% version not promoted)
`draft_hack100.c` reaches 100.0%, but in case 0 it stores the primitive pointer in the int `y`
(`y = (s32)&s->g4[i]; ... (POLY_G4 *)y`). That is not plausible original C.
`draft.c` uses a real `POLY_G4 *g` local and scores 96.98%. Its declaration position makes no difference.
The match needs the pointer and `y` to share one pseudo/register. Find a natural spelling that makes them share
(for example a reused generic pointer local, or a restructured case 0) or accept the reuse with a note.
