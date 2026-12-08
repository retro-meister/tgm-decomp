# func_80031CCC

Best: 96.26%

# func_80031CCC — 96.26% (stalled)

Best plausible draft: `draft.c`. It shares the CubeFace/CubeModel layout with func_80019938.

## Blockers
- Head: the target moves `o` into a2 and loads the `D_8007A0C8` base first. It reads color with `lh` (ours uses `lhu`). Every color-expression variant tried gave the same code.
- Tail: the target keeps the sin/cos angle `(col - 6) * 160` in s7, the poly-loop counter `i`'s register. We only get that by reusing `i`.

## Tried
- Local declaration order (`s32 col, row;` is the best).
- Color expression forms.
- Field types.

## Hacks
- `draft_reuse.c`: 97.11%. It uses `i = (col - 6) * 160;` as the angle, i.e. it reuses the counter.
- Same pattern as func_80019938: the original probably reused `i`.
