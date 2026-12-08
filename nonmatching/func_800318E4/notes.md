# func_800318E4

Best: 95.62%

# func_800318E4 (camera look-at: set rotation from eye/target, build view matrix)

Best: 95.62% (draft.c). The only difference is instruction scheduling in the tail: the target does the `sw -x0 -> t[0]` store before loading `D_801C2150`, and puts `move a2,a0` in the jal delay slot. Ours loads `D_801C2150` first and puts `sw v0,28(a1)` in the delay slot.

Tried: a local `MATRIX *t`, reversed store order (worse), and a `MATRIX *` return type on func_8006038C.
