#include "game.h"

void func_8004DAEC(POLY_G4 *poly, s16 amount) {
    u8 *colors[4];
    u8 *c;
    s32 i;
    s32 j;
    s32 v;

    colors[0] = &poly->r0;
    colors[1] = &poly->r1;
    colors[2] = &poly->r2;
    colors[3] = &poly->r3;
    for (i = 0; i < 4; i++) {
        c = colors[i];
        for (j = 0; j < 3; j++) {
            v = *c;
            if (v >= amount) {
                v -= amount;
            }
            *c++ = v;
        }
    }
}
