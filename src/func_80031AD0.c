#include "game.h"

void func_8005FF68(VECTOR *v, s16 *out);
void func_80031B98(s32 i, s32 enable);

void func_80031AD0(s32 i, s32 x, s32 y, s32 z, s32 r, s32 g, s32 b) {
    VECTOR v;

    v.vx = -x;
    v.vy = -y;
    v.vz = -z;
    func_8005FF68(&v, D_801C1214->m[i]);
    D_8012B568[i][0] = r * 16;
    D_8012B568[i][1] = g * 16;
    D_8012B568[i][2] = b * 16;
    func_80031B98(i, D_80072C78[i]);
}
