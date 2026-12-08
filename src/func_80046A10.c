#include "game.h"

typedef struct {
    SPRT sprt[6];
    DR_TPAGE tpage;
} SprtGroup6;

u16 func_80051DCC(s32 arg0);
u16 func_80051E48(s32 arg0, s32 arg1);
void func_80058844(void *p, s32 tge);
void func_80058A40(DR_TPAGE *p, s32 dfe, s32 dtd, s32 tpage);

extern SprtGroup6 D_8013D8C8[2];

void func_80046A10(void) {
    s32 i;
    s32 j;
    SprtGroup6 *g;
    SPRT *s;

    for (i = 0; i < 2; i++) {
        g = &D_8013D8C8[i];
        func_80058A40(&g->tpage, 0, 1, func_80051DCC(0));
        for (j = 0; j < 6; j++) {
            s = &g->sprt[j];
            func_80058934(s);
            func_80058844(s, 1);
            s->h = 0xC;
            s->w = 0xC;
            s->u0 = 0x10;
            s->v0 = 0xCF;
            s->b0 = 0x80;
            s->g0 = 0x80;
            s->r0 = 0x80;
            s->clut = func_80051E48(0, 0);
        }
    }
}
