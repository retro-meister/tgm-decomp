#include "game.h"

s16 func_80051ABC(s32 x);
s16 func_8006201C(s32 y, s32 x);

void func_800314BC(SVECTOR *rot, MATRIX *m) {
    rot->vy = func_80051ABC(m->m[0][2]);
    if (m->m[0][0] == 0 && m->m[0][1] == 0) {
        if (m->m[1][1] > 0) {
            rot->vx = 0;
        } else {
            rot->vx = 0x800;
        }
        rot->vz = 0;
    } else {
        rot->vx = func_8006201C(-m->m[1][2], m->m[2][2]);
        rot->vz = func_8006201C(-m->m[0][1], m->m[0][0]);
    }
}
