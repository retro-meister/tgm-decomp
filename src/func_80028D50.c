#include "game.h"

typedef struct {
    SPRT a[10];
    SPRT b[10];
    SPRT c;
    SPRT d[2];
    DR_TPAGE tpage0;
    DR_TPAGE tpage1;
    DR_TPAGE tpage2;
} Panel;

typedef struct {
    u16 active;
    s16 x;
    s16 y;
} PanelPos;

extern Panel D_8012B058[2];
extern PanelPos D_80072294[2][2][10];
extern s16 D_8012B04C;
extern PlayerState D_80176EE0;

void func_80028D50(u8 arg0) {
    s32 j;
    s32 i;
    PanelPos *p1;
    PanelPos *p2;
    SPRT *a;
    SPRT *b;

    for (j = 0; j < 2; j++) {
        p1 = D_80072294[arg0][0];
        p2 = D_80072294[arg0][1];
        if (arg0 == 0 && (D_801C1208 & 0x400)) {
            p1 = D_80072294[arg0][1];
        }
        a = D_8012B058[j].a;
        b = D_8012B058[j].b;
        for (i = 0; i < 10; i++, a++, b++, p1++, p2++) {
            if (p1->active != 0) {
                if (i == 0 && (D_80176938[0].flags & 0x10000000)) {
                    a->x0 = p1->x;
                    a->y0 = p1->y + 0xC3;
                } else {
                    a->x0 = p1->x;
                    a->y0 = p1->y + 0xA;
                }
            }
            if (arg0 != 0 && p2->active != 0) {
                if (i == 0 && (D_80176EE0.flags & 0x10000000)) {
                    b->x0 = p2->x;
                    b->y0 = p2->y + 0xC3;
                } else {
                    b->x0 = p2->x;
                    b->y0 = p2->y + 0xA;
                }
            }
        }
    }
    D_8012B04C = arg0;
}
