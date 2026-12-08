#include "game.h"

extern POLY_G4 D_8012B428[2][4];

void func_800588E4(POLY_G4 *p);

void func_8002A63C(void) {
    s16 i;
    s16 j;
    POLY_G4 *p;
    POLY_G4 *row;

    for (j = 0; j < 2; j++) {
        row = D_8012B428[j];
        for (i = 0; i < 2; i++) {
            p = &row[i];
            func_800588E4(p);
            p->r0 = 0xC8;
            p->g0 = 0xC8;
            p->b0 = 0xC8;
            p->r1 = 0xC8;
            p->g1 = 0xC8;
            p->b1 = 0xC8;
            p->r2 = 0;
            p->g2 = 0;
            p->b2 = 0;
            p->r3 = 0;
            p->g3 = 0;
            p->b3 = 0;
            p->x0 = 0;
            p->y0 = 0;
            p->x1 = 0;
            p->y1 = 0;
            p->x2 = 0;
            p->y2 = 0;
            p->x3 = 0;
            p->y3 = 0;
            p = &row[i + 2];
            func_800588E4(p);
            p->r0 = 0x60;
            p->g0 = 0xC0;
            p->b0 = 0x60;
            p->r1 = 0x60;
            p->g1 = 0xC0;
            p->b1 = 0x60;
            p->r2 = 0;
            p->g2 = 0;
            p->b2 = 0;
            p->r3 = 0;
            p->g3 = 0;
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
