#include "game.h"

void func_80060AFC(MATRIX *m, VECTOR *v);

void func_80031250(s32 x, s32 y, s32 z) {
    VECTOR v;

    v.vx = (x << 12) / 100;
    v.vy = (y << 12) / 100;
    v.vz = (z << 12) / 100;
    func_80060AFC(D_801C1218, &v);
}
