# func_80028688

Best: 94.19%

# func_80028688 (draw big digit string, ':' allowed)

Best: 94.19% (draft.c)

## Blocker
The same as func_80028518. In the target, x stays in a0 and str is copied to t1 (`move t1,a2`), along with cx in t2 and cy in t3. That leaves a1/a2 free for the address temps (p in a1). In ours, str stays in a2 and p takes a0. There is also one load-scheduling difference (`lbu v1,0(str)` comes before the w/h stores in the target).

## Tried
Statement order of the cx/cy/p initialisation, s16/s32 parameter types, and a `u8 c` local. None changed anything.
