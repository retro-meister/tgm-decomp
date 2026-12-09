#include "game.h"

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u8 r1, g1, b1, pad1;
    s16 x1, y1;
    u8 r2, g2, b2, pad2;
    s16 x2, y2;
} POLY_G3;
typedef struct {
    u32 unk00;
    POLY_G3 poly[32][2];
    DR_TPAGE tpage[2];
    s16 cx;
    s16 cy;
    s16 angles[32];
} Work8003C1F4;
typedef struct {
    u8 active;
    u8 unk_01;
    u8 type;
    u8 arg;
    u8 state;
    u8 pad_05[0x03];
    u16 unk_08;
    u16 unk_0A;
    u8 pad_0C[0xAC];
    Work8003C1F4 work;
} Task8003C1F4;
s32 func_80055F1C(void);
void func_80058894(POLY_G3 *p);
void func_80058A40(DR_TPAGE *p, s32 dfe, s32 dtd, s32 tpage);
void func_80060C3C(void *m);
void func_80060CCC(void *m);
typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u8 r1, g1, b1, p1;
    s16 x1, y1;
    u8 r2, g2, b2, p2;
    s16 x2, y2;
} POLY_G3_2;
typedef struct {
    PlayerState *owner;
    POLY_G3_2 poly[32][2];
    DR_TPAGE tpage[2];
    s16 cx;
    s16 cy;
    s16 ang[32];
} Work3C40C;
typedef struct {
    s16 x;
    s16 y;
} Point;
typedef struct {
    Point p[32];
} Scratch;
extern u8 *D_80179768;
void func_8005018C(u8 *ot, void *prim);

void func_8003C1F4(Task8003C1F4 *t);
void func_8003C40C(Task *task);

void func_8003C168(Task *task) {
    switch (task->state) {
    case 0:
        func_8003C1F4(task);
        break;
    case 1:
        func_8003C40C(task);
        break;
    case 2:
        task->state++;
        break;
    case 3:
        func_8004FE30(task);
        break;
    }
}

void func_8003C1F4(Task8003C1F4 *t) {
    Work8003C1F4 *w;
    SVECTOR *sv;
    s32 i;

    w = &t->work;
    sv = (SVECTOR *)0x1F800000;
    t->unk_0A = 0x14;
    t->state++;
    for (i = 0; i < 32; i++) {
        w->angles[i] = func_80055F1C() & 0x7FF;
    }
    for (i = 0; i < 32; i++) {
        func_80058894(&w->poly[i][0]);
        func_8005881C(&w->poly[i][0], 1);
        setRGB0(&w->poly[i][0], 0xC0, 0x20, 0x20);
        setRGB1(&w->poly[i][0], 0x10, 0x10, 0x10);
        setRGB2(&w->poly[i][0], 0x10, 0x10, 0x10);
        w->poly[i][1] = w->poly[i][0];
    }
    func_80058A40(&w->tpage[0], 0, 1, 0x20);
    w->tpage[1] = w->tpage[0];
    sv->vx = 0;
    sv->vy = 0x134;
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

void func_8003C40C(Task *task) {
    s16 tick;
    Work3C40C *work;
    Scratch *pt;
    s16 cx;
    s16 cy;
    s16 r;
    s32 amp;
    s16 ang;
    s16 len;
    s16 fade;
    s32 i;
    s16 cr;
    s16 cg;

    ang = 0;
    i = 0;
    pt = (Scratch *)0x1F800000;
    work = (Work3C40C *)&task->owner;
    cx = work->cx;
    cy = work->cy;
    tick = 0;
    if (!(D_801C1208 & 2)) {
        tick = 1;
    }
    r = task->unk_0A;
    amp = r >> 2;
    for (; i < 32; i++) {
        len = r + (amp * func_8005FA5C(work->ang[i])) / 4096;
        pt->p[i].x = cx + (len * func_8005FA5C(ang)) / 4096;
        pt->p[i].y = cy + (len * func_8005FB2C(ang)) / 4096;
        ang += 0x80;
        work->ang[i] += 0x80;
    }
    if ((s16)task->unk_08 < 20) {
        fade = 1;
        if (tick && (s16)task->unk_0A >= 2) {
            task->unk_0A -= 2;
        }
    } else {
        fade = 0;
        if (tick && (s16)task->unk_0A < 40) {
            task->unk_0A += 1;
        }
    }
    for (i = 0; i < 32; i++) {
        work->poly[i][D_80179770].x0 = cx;
        work->poly[i][D_80179770].y0 = cy;
        work->poly[i][D_80179770].x1 = pt->p[i].x;
        work->poly[i][D_80179770].y1 = pt->p[i].y;
        work->poly[i][D_80179770].x2 = pt->p[(i + 1) & 31].x;
        work->poly[i][D_80179770].y2 = pt->p[(i + 1) & 31].y;
        if (fade) {
            cr = work->poly[i][D_80179770].r0;
            cg = work->poly[i][D_80179770].g0;
            r = work->poly[i][D_80179770].b0;
            cr += -cr >> 3;
            (work->poly[i] + D_80179770)->r0 = cr;
            cg += -cg >> 3;
            (work->poly[i] + D_80179770)->g0 = cg;
            r += -r >> 3;
            (work->poly[i] + D_80179770)->b0 = r;
        }
        func_8005018C(D_80179768 + 0x80, &work->poly[i][D_80179770]);
    }
    func_8005018C(D_80179768 + 0x80, &work->tpage[D_80179770]);
    if (tick) {
        task->unk_08--;
        if ((s16)task->unk_08 == 0) {
            task->state++;
        }
    }
}
