#include "game.h"

typedef struct {
    SPRT sprt[2];
    DR_TPAGE tpage[2];
} SprtSet2;

typedef struct {
    SPRT sprt[2][6];
    DR_TPAGE tpage[2];
} SprtSet2x6;

extern s32 D_8007481C[2];
extern SprtSet2 D_8013D9C8[2];
extern SprtSet2x6 D_8013DA48[2];

s32 func_80051DCC(s32 arg0);
u16 func_80051E10(s32 arg0);
void func_80058A40(DR_TPAGE *p, s32 dfe, s32 dtd, s32 tpage);
void func_80048ECC(s32 arg0);

void func_800479A0(void) {
    s16 i;
    s16 j;
    s16 k;
    SprtSet2 *p2;
    SprtSet2x6 *p6;
    SPRT *s;

    for (i = 0; i < 2; i++) {
        p2 = &D_8013D9C8[i];
        for (j = 0; j < 2; j++) {
            func_80058A40(&p2->tpage[j], 1, 0, func_80051DCC(2) & 0xFFFF);
            s = &p2->sprt[j];
            func_80058934(s);
            s->clut = func_80051E10(2);
            s->x0 = D_8007481C[j];
            s->y0 = 0xD;
            s->r0 = 0x80;
            s->g0 = 0x80;
            s->b0 = 0x80;
            s->w = 0x20;
            s->h = 0x12;
        }
    }
    func_80048ECC(-1);
    for (i = 0; i < 2; i++) {
        p6 = &D_8013DA48[i];
        for (j = 0; j < 2; j++) {
            func_80058A40(&p6->tpage[j], 1, 0, func_80051DCC(2) & 0xFFFF);
            for (k = 0; k < 6; k++) {
                func_80058934(&p6->sprt[j][k]);
                s = &p6->sprt[j][k];
                s->clut = func_80051E10(2);
                s->x0 = 0;
                s->y0 = 0;
                s->r0 = 0x80;
                s->g0 = 0x80;
                s->b0 = 0x80;
                s->w = 0x20;
                s->h = 0x12;
            }
        }
    }
}
