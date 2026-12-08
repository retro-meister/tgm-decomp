#include "game.h"

typedef struct {
    SPRT sprt[2][3];
    DR_TPAGE tpage[2][3];
} SprtSet2x3;

extern s32 D_80074804[2];
extern s32 D_8007480C[2];
extern SprtSet2x3 D_80185850[2];

s32 func_80051DCC(s32 arg0);
u16 func_80051E10(s32 arg0);
void func_80058A40(DR_TPAGE *p, s32 dfe, s32 dtd, s32 tpage);

void func_800477D0(void) {
    s16 i;
    s16 j;
    s16 k;
    s16 y;
    SprtSet2x3 *p;
    SPRT *s;

    for (i = 0; i < 2; i++) {
        p = &D_80185850[i];
        for (j = 0; j < 2; j++) {
            for (k = 0; k < 3; k++) {
                func_80058A40(&p->tpage[j][k], 1, 0, func_80051DCC(2) & 0xFFFF);
                s = &p->sprt[j][k];
                func_80058934(s);
                p->sprt[j][k].clut = func_80051E10(2);
                y = k * 10 + 0x20;
                s->x0 = D_80074804[j];
                s->y0 = y;
                s->r0 = 0x80;
                s->g0 = 0x80;
                s->b0 = 0x80;
                s->u0 = D_8007480C[0];
                s->v0 = D_8007480C[1];
                s->w = 8;
                s->h = 8;
            }
        }
    }
}
