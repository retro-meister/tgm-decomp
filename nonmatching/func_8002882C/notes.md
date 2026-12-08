# func_8002882C

Best: 90.6%

# func_8002882C — 90.60% (stalled: needs config + more work)

## Symbol issue (coordinator)
splat auto-split these globals into per-field symbols:
- D_801C1720 = D_801C1220 + 0x500
- D_8012B120, D_8012B1E8, D_8012B1FC, D_8012B224, all inside the panel block at D_8012B058

objdiff compares relocations by symbol name, so natural struct C (`D_8012B058[j].b[i]`) can't score 100% until symbols.txt gives the parent symbols a size, the way `D_80185BE0` has `// size:` today. Then splat emits `sym + 0x..`. Suggested entries:
- `D_801C1220 = 0x801C1220; // size:0xF00` — 2 × { SPRT a[64]; SPRT b[32]; } (0x780 each)
- `D_8012B058 = 0x8012B058; // size:0x3C8` — Panel[2], 0x1E4 each

Until then, `draft.c` declares the split symbols as separate externs. This produces the same codegen, but the C is not plausible as final. Rewrite to the Panel struct once the symbols are fixed.

## Types
- `Panel` (0x1E4): `SPRT a[10]; SPRT b[10]; SPRT c; SPRT d[2]; DR_TPAGE tpage[3];`
- `D_80072244`: `SprDef[10]`, `{ s16 w, h, u, v; }`
- Globals: `D_8012B048` = tpage (u16), `D_8012B04A` = clut (u16), `D_8012B050[2]` and `D_8012B054[2]` (s16, zeroed per panel).
- Tail: OpenTIM/ReadTIM (func_8005BCBC/func_8005BCCC) on buffer `0x801C9000`, retrying func_8003F4F4 (file load) up to 10 times, then `LoadImage(tim.crect, tim.caddr)` with crect->x/y = 0xC0/0x1E7.

## Progress
- Loops 1–2 must walk pointers (`a = arr[0]; b = arr[1]; for (...; i++, a++, b++)`). This gives the target's +0xE field givs and took the score from 85.8% to 90.6%.
- Index forms merge everything into one giv. They score worse (84–85%).

## Remaining
- Loop 1: register rotation, and `a` is not copied from the memset arg register first.
- Stack frame: 0x58 vs the target's 0x60. The target spills two pointers, `&D_8012B054[j]` and `&D_8012B050[j]`, to 0x30/0x34 in loop 3.
- Loop 3 (panel a/b) probably also wants the pointer-walk form.
- Loops 4–5 and the retry loop haven't been checked yet.
