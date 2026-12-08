#include "game.h"

extern RECT D_800741E0[2];
extern s32 D_800741F0;
extern SprtPair D_801857B8[2];

void func_80058A40(DR_TPAGE *p, s32 dfe, s32 dtd, s32 tpage);

void func_800404B4(void) {
    s16 i;
    s16 j;
    s16 x;
    SprtPair *p;
    SPRT *s;

    for (i = 0; i < 2; i++) {
        p = &D_801857B8[i];
        for (j = 0; j < 2; j++) {
            x = D_800741E0[j].x + D_800741F0 * 0xC0;
            func_80058A40(&p->tpage[j], 1, 0, func_8005863C(1, 1, j != 0 ? x - 0x80 : x, D_800741E0[j].y) & 0xFFFF);
            s = &p->sprt[j];
            func_80058934(s);
            s->clut = (D_800741F0 + 0x1E2) << 6;
            s->x0 = D_800741E0[j].x - 0x140;
            s->y0 = 0;
            if (D_800741F4 != 0) {
                s->r0 = 0x60;
                s->g0 = 0x60;
                s->b0 = 0x60;
            } else {
                s->r0 = 0x80;
                s->g0 = 0x80;
                s->b0 = 0x80;
            }
            (&p->sprt[j])->u0 = 0;
            (&p->sprt[j])->v0 = 0;
            (&p->sprt[j])->w = D_800741E0[j].w;
            (&p->sprt[j])->h = D_800741E0[j].h;
        }
    }
}
