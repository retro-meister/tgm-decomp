#include "game.h"

extern u8 D_800748D0[];

void func_80048D40(s16 idx, POLY_G4 *p) {
    if (D_800748D0[idx] ^= 1) {
        p->r0 = 0xFF;
        p->g0 = 0;
        p->b0 = 0;
        p->r1 = 0xFF;
        p->g1 = 0;
        p->b1 = 0;
        p->r2 = 0xFF;
        p->g2 = 0xFF;
        p->b2 = 0;
        p->r3 = 0xFF;
        p->g3 = 0xFF;
        p->b3 = 0;
    } else {
        p->r0 = 0;
        p->g0 = 0xFF;
        p->b0 = 0;
        p->r1 = 0;
        p->g1 = 0xFF;
        p->b1 = 0;
        p->r2 = 0xFF;
        p->g2 = 0xFF;
        p->b2 = 0xFF;
        p->r3 = 0xFF;
        p->g3 = 0xFF;
        p->b3 = 0xFF;
    }
}
