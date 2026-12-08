# func_8002A7D4

Best: 97.5%

# func_8002A7D4 — level gauge / level counter HUD (best 97.50%)

Draws per player the level gauge (two POLY_G4 in D_8012B428[buf][4]: [i] = background, [i+2] = fill bar,
flashing green/yellow via D_80072548 when level >= 20 or flags & 0x800000), then the current level
(ps->unk_62) and section limit (D_80073CC4[min(unk_66, 9)] clamped by D_80073CC4[9]) as digits.

## Blockers
1. Clamp of `v = D_80072C84[lvl] / 0x10000` to 0..20: target keeps the division result (v0), a copy for the
   compares (a0) and the ternary result (v1) before copying into lv (a3). Ours merges them (v used directly,
   arms write lv directly). Tried ternary nests (`v >= 0 ? (v <= 20 ? v : 20) : 0`, `v < 0 ? 0 : ...`),
   if/else chains, clamp on v then `lv = v`, `v /= 0x10000`, inline division repeated in the ternary,
   s16/u16 casts on arms — all 96.5–97.5%.
2. Prologue: `if (arg0 == 0 && (D_801C1208 & 0x400))` then-block uses t0 in target (v0 in ours), and the
   beqz delay slot steals `move s5,zero` (ours fills with the lui). Tried `if (arg0 == 0) { if (...) }`-style
   orderings of the initial assignments; best is ps0, ot, pos[0], pos[1].
3. `ps = &D_80176EE0` in the loop: ours hoists the lui into a delay slot (lui v0 / addiu s3,v0).

## Confirmed
- D_800724DC: `HudPos D_800724DC[][2][3]` with `HudPos { u16 enable, x, y; }` (0x24 per player).
- `lim` spelling that matches: `s16 n = ps->unk_66; if (D_80073CC4[(s16)(n < 10 ? n : 9)] > D_80073CC4[9]) lim = D_80073CC4[9]; else lim = D_80073CC4[(s16)(n < 10 ? n : 9)];`
- D_80072548 is an s16 blink counter (`(x + 1) % 4`); D_8006E524 is a "%d"-style format.
