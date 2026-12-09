# func_8003E8F8

Best: 99.86%

# func_8003E8F8

Best: 99.86% (permuter candidate)

## Blocker
Single instruction swap around `jal func_8005881C` (`+0xe0` / `+0xe8`):
- Target: `sb a2, 36(s0)` (`u3`), `jal`, `sb v0, 37(s0)` (`v3`).
- Ours: `sb v0, 37(s0)` (`v3`), `jal`, `sb a2, 36(s0)` (`u3`).

## Analysis
- In `rtl.loop`, the loop has 45 real insns, and three earlier movables move (`0x50`, `0x96`, `0x24`), lowering `threshold` to 20.
- With `p->v2 = 0xB8; p->v3 = 0xB8; p->u3 = 0x24;`, `0xB8` has `life = 2` (`2 * 20 < 45` -> `not desirable`, stays in `$v0`), matching 81/83 insns, except `sched2` puts `v3` before `u3` due to source order.
- With natural `p->v2 = 0xB8; p->u3 = 0x24; p->v3 = 0xB8;` (or `setUV4`), `0xB8` has `life = 3` (`3 * 20 >= 45` -> hoisted and spilled to reload, dropping to 93.67%).
- Also tested real PsyQ `setRGB0`/`setXY4`/`setUV4` macros (93.67%), direct `&work->poly[i]` (82.70%), and local `u8`/`s32 v = 0xB8` (93.67%, constant-propagated by CSE).
