# func_80040EB4

Best: 99.4%

# func_80040EB4 — best 99.40% (draft.c)

Camera view setup: copies D_801859C0 into cam->mat, applies a Z rotation by rz (`-(rz<<12)/360`),
then builds pitch and yaw matrices from the view vector (vp -> vr), then sets the translation and
computes `ang`/`rot` from D_80170608, like func_800412E0. The struct `CameraView` in the draft merges the
Unk80170608 and Camera412E0 layouts (mat at 0x0C, VECTOR at 0x2C, s16 vpx..vrz at 0x3E..0x52,
s32 rz at 0x54, MATRIX rot at 0x5C, SVECTOR ang at 0x7C). D_80170608 has this same type.

Things that were needed:
- Use a pointer `mp = &m` for the stack matrix: the target addresses it through s3.
- Reuse one variable (`flat`) for vpy-vry, then the horizontal length, then dx and dz. The target keeps all of these in s1.
- Inside the second branch, `if (flat != 0) { len = flat; ... }`. The divisor goes to s2.

Remaining blocker (yaw block): the target is
  c = (dz<<12)/len (mflo v1); s = (dx<<12)/len (mflo v0); then negu v0,v0; sh [0][2]; negu v0,v0; sh [2][0].
- `s = -s / len` (draft.c, 99.40%) gives the right div order and registers, but negates the dividend before the div.
- `s /= len; m[0][2] = -s; m[2][0] = s` (alt_9859.c, 98.59%) gets the div order right, but c and s swap v0/v1, and the negu goes to a new register.
- `s = -(s / len)` and `s = -s` after the division let combine/fold move s's div ahead of c's div (96.46%).
- Tried and ruled out: separate dx/dz variables, s16 types for s and c, chained or `-m[0][2]` stores, dividing inside the stores.
