#include "game.h"

typedef struct {
    u8 pad_00[0x0C];
    s16 unk_0C;
    s16 unk_0E;
    s16 unk_10;
    u8 pad_12[0x04];
} Unk8013E158;

typedef struct {
    POLY_G4 poly0[2];
    POLY_G4 poly1[2];
    POLY_G4 poly2[2];
    u8 pad_D8[0x1B0];
} Unk8013DC48;

void func_80055EEC(void *dst, s32 val, s32 len);

extern Unk8013DC48 D_8013DC48[2];
extern Unk8013E158 D_8013E158[2];

void func_800484E8(void) {
    s32 i;
    s32 j;
    POLY_G4 *p;
    Unk8013DC48 *s;

    func_80055EEC(D_8013E158, 0, sizeof(D_8013E158));

    for (i = 0; i < 2; i++) {
        D_8013E158[i].unk_10 = -1;
        D_8013E158[i].unk_0E = -1;
        D_8013E158[i].unk_0C = -1;

        s = &D_8013DC48[i];
        for (j = 0; j < 2; j++) {
            p = &s->poly0[j];
            p->r0 = 0;
            p->g0 = 255;
            p->b0 = 0;
            p->r1 = 0;
            p->g1 = 255;
            p->b1 = 0;
            p->r2 = 0;
            p->g2 = 160;
            p->b2 = 0;
            p->r3 = 0;
            p->g3 = 160;
            p->b3 = 0;
            p->x0 = 0;
            p->y0 = 0;
            p->x1 = 0;
            p->y1 = 0;
            p->x2 = 0;
            p->y2 = 0;
            p->x3 = 0;
            p->y3 = 0;

            p = &s->poly1[j];
            func_800588E4(p);
            p->r0 = 200;
            p->g0 = 0;
            p->b0 = 0;
            p->r1 = 200;
            p->g1 = 0;
            p->b1 = 0;
            p->r2 = 200;
            p->g2 = 200;
            p->b2 = 0;
            p->r3 = 200;
            p->g3 = 200;
            p->b3 = 0;
            p->x0 = 0;
            p->y0 = 0;
            p->x1 = 0;
            p->y1 = 0;
            p->x2 = 0;
            p->y2 = 0;
            p->x3 = 0;
            p->y3 = 0;

            p = &s->poly2[j];
            func_800588E4(p);
            p->r0 = 255;
            p->g0 = 0;
            p->b0 = 0;
            p->r1 = 255;
            p->g1 = 0;
            p->b1 = 0;
            p->r2 = 255;
            p->g2 = 255;
            p->b2 = 0;
            p->r3 = 255;
            p->g3 = 255;
            p->b3 = 0;
            p->x0 = 0;
            p->y0 = 0;
            p->x1 = 0;
            p->y1 = 0;
            p->x2 = 0;
            p->y2 = 0;
            p->x3 = 0;
            p->y3 = 0;
        }
    }
}
