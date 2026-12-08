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
} Work3AE0C;

extern u8 *D_80179768;

void func_8005018C(u8 *ot, void *prim);

void func_8003AE0C(Task *task) {
    Work3AE0C *work = (Work3AE0C *)&task->owner;
    s16 cx = task->unk_AA;
    s16 cy = task->unk_AE;
    s16 r = task->unk_08;
    s16 ang = 0;
    s32 i;
    POLY_G3 *p;

    for (i = 0; i < 32; i++) {
        p = &work->poly[i][D_80179770];
        p->x0 = cx;
        p->y0 = cy;
        p->x1 = cx + (r * func_8005FA5C(ang)) / 4096;
        p->y1 = cy + (r * func_8005FB2C(ang)) / 4096;
        ang += 0x80;
        p->x2 = cx + (r * func_8005FA5C(ang)) / 4096;
        p->y2 = cy + (r * func_8005FB2C(ang)) / 4096;
        func_8005018C(D_80179768 + 0x84, p);
        p->r0 -= p->r0 >> 3;
        p->g0 -= p->g0 >> 3;
        p->b0 -= p->b0 >> 3;
        p->r1 -= p->r1 >> 3;
        p->g1 -= p->g1 >> 3;
        p->b1 -= p->b1 >> 3;
        p->r2 -= p->r2 >> 3;
        p->g2 -= p->g2 >> 3;
        p->b2 -= p->b2 >> 3;
    }
    func_8005018C(D_80179768 + 0x84, &work->tpage[D_80179770]);
    task->unk_08 += 12;
    if ((s16)task->unk_08 > 280) {
        task->state++;
    }
}
