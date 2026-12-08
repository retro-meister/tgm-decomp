# func_8002CD10

Best: 95.93%

# func_8002CD10 — input test screen (best 95.93%)

Draft: `draft.c` (plausible C). Alternative: `alt_separate_pad.c` (95.89%) uses a separate `u32 pad` for the lever reads. It puts `sw` in s0 correctly, but `i` and `on` end up swapped (s1/s2).

## Structure (confirmed)
- `func_80059000(1)` followed by the static labels.
- `sw = func_8006DCC8()`: dip/switch bits 5, 4, 0 and 1 are printed at x=0xC8 or 0x168.
- Lever: the pad bits 12/14/15/13 are up/down/left/right, `lever[4..7]` hold the diagonals, and opposite directions are cancelled. Then 8 entries are printed using `LeverPos D_80072600[8]`. P1 is offset by 0x18 and P2 by 0x2C.
- Buttons: `(pad & 0xFA) & D_800725E8[i]` for 3 masks. P1 prints at x `(i%3+0x17)*8` and P2 at `(i%3+0x2B)*8`.
- Exit: `(D_801C2128[0] & 0x880) == 0x880` decrements `D_801711D4->unk48`-ish and clears 6 halfwords.

## Blockers
1. **Interior symbol:** the target's P2 lever read uses `%hi/%lo(D_801C212A)` (= `D_801C2128[1]`). The P2 button read and the exit check use `D_801C2128+2` / `D_801C2128`. This gives 2 reloc mismatches that C can't fix without a symbols.txt change. `D_801C2128` should be one `u16[2]` with no separate `D_801C212A`, or the original had two separate variables (P1 pad and P2 pad).
2. **Register allocation:**
   - The target keeps `sw`, the lever pad, `bits` and the final loop counter all in s0. The format-string temp and `i` are in s2, and `on` is in s1.
   - The target uses logical shifts (`srl`) on the pad but a signed `slt` for `(bits & mask) > 0`, and the final loop counter is signed (`slti`). So a single variable doesn't fit; tried s32, u32 and u16 for `sw`.
   - The lever conflict tests use `andi v0,reg,0xff` in the target, so the stored value is not known to be 0/1. Ours emits `move`.
   - Tried u8, s32 and u32 for the up/down/left/right locals, the array-only form, chained assignments, and a separate pad variable. All of these land at 95.8–95.93%.
