# func_8004EC7C

Best: 87.51%

# func_8004EC7C — stalled at 87.51%

Best plausible draft: `draft.c` (array-of-struct loop, Channel stride 0x418, `unk_00` at +0, `unk_08` at +8, `buf[0x100]` at +0xC, memset via func_80055EEC).

## Blocker (loop strength reduction)
The target has three induction pointers: s0 = &ch[i] (+0), s1 = &ch[i].unk_08 (+8), s2 = ch[i].buf (+0xC). GCC 2.7.2 here creates only two: the +8 store is folded as `8(s0)` onto the +0 giv (rtl.loop: "giv at 49 combined with giv at 51", and the +8 store uses reg 97+8 without its own giv). To match, the +8 address must reach loop.c as its own `i*0x418 + (sym+8)` DEST_REG/ADDR giv, not as `base+8` sharing the +0 base.

## Tried / ruled out
- Index vs pointer loops (v1, vA–vG), index types s16/u16/u8/u32 (vt_*), statement order and chained assignment (variants.py: all 87.51%).
- `s32 unk_00[3]` with `[0]`/`[2]` stores (w1.c): 87.51%.

## Ideas not yet tried
- A different element layout where +8 belongs to a separate sub-struct/array reached through another expression.
- Confirm the struct layout against func_8004ED18 (matched): it shows +0 is a `u8 active` flag and +0x410/+0x414 are prev/next pointers, but here +0 is cleared with `sw`.

## Coordinator review (100% version not promoted)
`draft_hack100.c` is 100% but clears a `u8 unk_08[4]` through `*(u32 *)` (type pun). With a real `u32 unk_08` field, `draft.c` scores 87.51%.
