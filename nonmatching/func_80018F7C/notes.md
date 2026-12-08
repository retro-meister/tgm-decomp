# func_80018F7C

Best: 81.44%

# func_80018F7C — piece collision test (stalled, 81.44%)

Best: `draft.c` (81.44%). Signature `s32 func_80018F7C(PlayerState *p, s16 x, s16 y, s16 rot)`,
shape table `u8 D_80079E88[type][4 rows][4 rot][4 cols]`; big mode (`(unk_9C & 0xF0) == 0x50`) checks 8x8 with `[i/2][rot][j/2]`.

Blocker: the row variable. Target sign-extends `y` (or `y+1`) ONCE before the outer loop and then
decrements it as a plain int (`addiu a2,a2,-1`, no re-extension), yet does NOT strength-reduce
`row*24 + p` nor hoist the `(s16)rot` extension out of the outer loop. x stays un-extended and is
extended at each use (consistent with s16 param).
- y as s16 (draft.c): re-extends inside the loop → 81%.
- int `r = y` / `r = (s16)(y+1)` (for loop): GCC strength-reduces row*24 and table row → 58%.
- `r = y - i`: 66%.
- goto-shaped outer loop (`alt_goto_71.c`, not plausible anyway): 71%.
Untried: different arg types (s32 y with explicit cast), wrapping the row check in a helper, permuter.
