#include "game.h"

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u8 r1, g1, b1, p1;
    s16 x1, y1;
    u8 r2, g2, b2, p2;
    s16 x2, y2;
} POLY_G3;

typedef struct {
    PlayerState *owner;
    POLY_G3 poly[32][2];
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
