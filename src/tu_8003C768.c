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
typedef struct {
    u32 unk00;
    POLY_FT4 ring[2];
    POLY_FT4 disc[2];
    DR_TPAGE tpage[2];
    s16 cx;
    s16 cy;
} RingPrims_2;
typedef struct {
    u8 pad00[4];
    u8 state;
    u8 inner;
    u8 outer;
    u8 pad07;
    s16 timer;
    u8 pad0A[2];
    s16 angA;
    s16 angB;
    u8 pad10[0xA8];
    RingPrims_2 prims;
} RingEffect_2;
extern u8 *D_80179768;
void func_8005018C(void *ot, void *prim);

void func_8003C7F4(RingEffect *t);
void func_8003CA6C(RingEffect_2 *e);

void func_8003C768(Task *task) {
    switch (task->state) {
    case 0:
        func_8003C7F4(task);
        break;
    case 1:
        func_8003CA6C(task);
        break;
    case 2:
        task->state++;
        break;
    case 3:
        func_8004FE30(task);
        break;
    }
}

void func_8003C7F4(RingEffect *t) {
    RingPrims *w;
    SVECTOR *sv;
    s32 i;

    sv = (SVECTOR *)0x1F800000;
    w = &t->prims;
    t->angB = 0x100;
    t->angA = 0;
    t->inner = 0x2C;
    t->outer = 0x2C;
    t->state++;
    for (i = 0; i < 1; i++) {
        func_800588D0(&w->ring[i][0]);
        func_8005881C(&w->ring[i][0], 1);
        setRGB0(&w->ring[i][0], 0x40, 0x40, 0x40);
        w->ring[i][1] = w->ring[i][0];
    }
    for (i = 0; i < 1; i++) {
        func_800588D0(&w->disc[i][0]);
        func_8005881C(&w->disc[i][0], 1);
        setRGB0(&w->disc[i][0], 0x2C, 0x2C, 0x2C);
        w->disc[i][1] = w->disc[i][0];
    }
    func_80058A40(&w->tpage[0], 0, 1, 0x20);
    w->tpage[1] = w->tpage[0];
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

void func_8003CA6C(RingEffect_2 *e) {
    RingPrims_2 *p;
    s32 tick;
    s32 ang;
    s16 r;
    s16 cx;
    s16 cy;
    s16 c;

    p = &e->prims;
    tick = D_801C1208 & 2;
    tick = !tick;
    p->ring[D_80179770].tpage = 0x25;
    p->ring[D_80179770].clut = 0x2B94;
    setUV4(&p->ring[D_80179770], 0, 0x82, 0x2B, 0x82, 0, 0xAD, 0x2B, 0xAD);
    p->disc[D_80179770].tpage = 0x25;
    p->disc[D_80179770].clut = 0x2B94;
    setUV4(&p->disc[D_80179770], 0, 0x82, 0x2B, 0x82, 0, 0xAD, 0x2B, 0xAD);

    ang = e->angB;
    r = e->outer;
    cx = p->cx;
    cy = p->cy;
    c = 0x84 - r;
    setRGB0(&p->disc[D_80179770], c, c, c);
    p->disc[D_80179770].x0 = cx + (((r >> 1) * func_8005FA5C(ang)) >> 12);
    p->disc[D_80179770].y0 = cy + (((r >> 1) * func_8005FB2C(ang)) >> 12);
    ang -= 0x400;
    p->disc[D_80179770].x1 = cx + (((r >> 1) * func_8005FA5C(ang)) >> 12);
    p->disc[D_80179770].y1 = cy + (((r >> 1) * func_8005FB2C(ang)) >> 12);
    ang -= 0x400;
    p->disc[D_80179770].x3 = cx + (((r >> 1) * func_8005FA5C(ang)) >> 12);
    p->disc[D_80179770].y3 = cy + (((r >> 1) * func_8005FB2C(ang)) >> 12);
    ang -= 0x400;
    p->disc[D_80179770].x2 = cx + (((r >> 1) * func_8005FA5C(ang)) >> 12);
    p->disc[D_80179770].y2 = cy + (((r >> 1) * func_8005FB2C(ang)) >> 12);

    ang = e->angA;
    r = e->inner;
    p->ring[D_80179770].x0 = cx + (((r / 2) * func_8005FA5C(ang)) >> 12);
    p->ring[D_80179770].y0 = cy + (((r / 2) * func_8005FB2C(ang)) >> 12);
    ang -= 0x400;
    p->ring[D_80179770].x1 = cx + (((r / 2) * func_8005FA5C(ang)) >> 12);
    p->ring[D_80179770].y1 = cy + (((r / 2) * func_8005FB2C(ang)) >> 12);
    ang -= 0x400;
    p->ring[D_80179770].x3 = cx + (((r / 2) * func_8005FA5C(ang)) >> 12);
    p->ring[D_80179770].y3 = cy + (((r / 2) * func_8005FB2C(ang)) >> 12);
    ang -= 0x400;
    p->ring[D_80179770].x2 = cx + (((r / 2) * func_8005FA5C(ang)) >> 12);
    p->ring[D_80179770].y2 = cy + (((r / 2) * func_8005FB2C(ang)) >> 12);

    func_8005018C(D_80179768 + 0x84, &p->disc[D_80179770]);
    func_8005018C(D_80179768 + 0x84, &p->tpage[D_80179770]);

    if (tick) {
        e->angA = (e->angA - 0x28) & 0xFFF;
        e->angB = (e->angB - 0x38) & 0xFFF;
        e->outer += 2;
        if (--e->timer == 0) {
            e->state++;
        }
    }
    if (e->outer == 0x84) {
        e->state++;
    }
}
