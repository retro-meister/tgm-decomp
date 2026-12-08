#include "game.h"

typedef struct {
    u32 unk00;
    POLY_FT4 ring[1][2];
    POLY_FT4 disc[1][2];
    DR_TPAGE tpage[2];
    s16 cx;
    s16 cy;
} RingPrims;

typedef struct {
    u8 active;
    u8 unk_01;
    u8 type;
    u8 arg;
    u8 state;
    u8 inner;
    u8 outer;
    u8 pad07;
    s16 timer;
    u8 pad0A[2];
    s16 angA;
    s16 angB;
    u8 pad10[0xA8];
    RingPrims prims;
} RingEffect;

void func_80058A40(DR_TPAGE *p, s32 dfe, s32 dtd, s32 tpage);
void func_80060C3C(void *m);
void func_80060CCC(void *m);

void func_8003C7F4(RingEffect *t) {
    RingPrims *w;
    SVECTOR *sv;
    s32 i;

    w = &t->prims;
    t->angB = 0x100;
    t->angA = 0;
    t->inner = 0x2C;
    t->outer = 0x2C;
    t->state++;
    for (i = 0; i < 1; i++) {
        func_800588D0(&w->ring[i][0]);
        func_8005881C(&w->ring[i][0], 1);
        w->ring[i][0].r0 = 0x40;
        w->ring[i][0].g0 = 0x40;
        w->ring[i][0].b0 = 0x40;
        w->ring[i][1] = w->ring[i][0];
    }
    for (i = 0; i < 1; i++) {
        func_800588D0(&w->disc[i][0]);
        func_8005881C(&w->disc[i][0], 1);
        w->disc[i][0].r0 = 0x2C;
        w->disc[i][0].g0 = 0x2C;
        w->disc[i][0].b0 = 0x2C;
        w->disc[i][1] = w->disc[i][0];
    }
    func_80058A40(&w->tpage[0], 0, 1, 0x20);
    w->tpage[1] = w->tpage[0];
    sv = (SVECTOR *)0x1F800000;
    sv->vx = 0;
    sv->vy = 0x142;
    sv->vz = 0;
    func_80060C3C(&D_80176938[t->arg]);
    func_80060CCC(&D_80176938[t->arg]);
    gte_ldv0(sv);
    gte_rtps();
    gte_stsxy((u32 *)sv);
    w->cx = sv->vx;
    w->cy = sv->vy;
    func_8003F028(0, 0xD, -1);
}
