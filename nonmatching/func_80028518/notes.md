# func_80028518

Best: 98.37%

# func_80028518 (draw small digit string)

Best: 98.37% (draft.c, params `s32 x, s32 y`)

## Blocker
Register allocation only. In the target, x stays in a0 for the whole function, cx goes to t1, cy to t2, and the sprite pointer p (with its +0xE giv) gets a1. In ours, p's giv takes a0 (rank 2, "prefers a0" through the block-0 local-alloc temp), and x is copied to t4. Everything else is identical.

## Tried and ruled out
- Every s16/s32/u16 combination for x and y (s32 x is best).
- Reordering the `cx = x; cy = y;` and `p = ...` statements.
- `p++` and the counter increment in either order.
- `char *` vs `u8 *` for str, and a `void *` ps.
- Modifying x/y in place while saving `x0`: 94-96%.
- A `u8 c = *str` local (in the sibling func_80028688): no change.

func_80028688 has the same blocker, so a fix for one probably fixes both.
