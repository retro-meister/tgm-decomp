#include "game.h"

typedef struct {
    PlayerState *owner;
    POLY_G4 poly[2];
    DR_TPAGE tpage[2];
    s16 unk_5C;
    s16 unk_5E;
} Work8003E3BC;

typedef struct {
    u8 active;
    u8 unk_01;
    u8 type;
    u8 arg;
    u8 state;
    u8 unk_05;
    u8 pad_06[0x02];
    s16 unk_08;
    u16 unk_0A;
    s16 unk_0C;
    s16 unk_0E;
    u8 pad_10[0xA8];
    Work8003E3BC work;
} Task8003E3BC;

void func_80058844(void *p, s32 tge);
void func_80058A40(DR_TPAGE *p, s32 dfe, s32 dtd, s32 tpage);

void func_8003E3BC(Task8003E3BC *t) {
    Work8003E3BC *w;
    PlayerState *owner;
    POLY_G4 *p;
    s16 x;
    s16 y;
    s32 i;

    t->unk_05 = 0;
    t->state++;
    w = &t->work;
    owner = w->owner;
    if (!(D_801C1208 & 0x100)) {
        x = 0x78;
    } else {
        if (owner->unk_34 == 0) {
            x = 0xA;
        } else {
            x = 0xE9;
        }
    }
    y = 0xC9 - t->unk_08 * 8;
    for (i = 0; i < 2; i++) {
        p = &w->poly[i];
        func_800588E4(p);
        func_8005881C(p, 1);
        func_80058844(p, 0);
        p->r0 = 0;
        p->g0 = 0;
        p->b0 = 0;
        p->r1 = 0;
        p->g1 = 0;
        p->b1 = 0;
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
    func_80058A40(&w->tpage[0], 0, 1, func_8005863C(0, 2, 0, 0) & 0xFFFF);
    func_80058A40(&w->tpage[1], 0, 1, func_8005863C(0, 2, 0, 0) & 0xFFFF);
    w->unk_5C = 0;
    w->unk_5E = -0x10;
    t->unk_0C = x;
    t->unk_0E = y;
}
