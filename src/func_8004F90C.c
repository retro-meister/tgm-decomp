#include "game.h"

extern SprtPair D_801793F8[2];

void func_80058A40(DR_TPAGE *p, s32 dfe, s32 dtd, s32 tpage);

void func_8004F90C(void) {
    s16 i;
    s16 j;
    s16 h;
    SprtPair *pair;
    SPRT *sp;

    for (i = 0; i < 2; i++) {
        pair = &D_801793F8[i];
        for (j = 0; j < 2; j++) {
            func_80058A40(&pair->tpage[j], 1, 0, func_8005863C(1, 1, 0x2C0, 0x100));
            sp = &pair->sprt[j];
            func_80058934(sp);
            sp->clut = 0x7900;
            h = 0x40;
            if (j != 0) {
                h = 0x28;
            }
            sp->x0 = 0x20;
            sp->y0 = (0xF0 - h) >> 1;
            sp->w = 0x100;
            sp->h = h;
            sp->r0 = 0x80;
            sp->g0 = 0x80;
            sp->b0 = 0x80;
            sp->u0 = 0;
            sp->v0 = j * 64;
        }
    }
}
