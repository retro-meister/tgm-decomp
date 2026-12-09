#include "game.h"
#include "gtemac.h"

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
void func_80058894(POLY_G3 *p);
void func_80058A40(DR_TPAGE *p, s32 dfe, s32 dtd, u16 tpage);
void func_80060C3C(void *m);
void func_80060CCC(void *m);
extern u8 *D_80179768;
void func_8005018C(u8 *ot, void *prim);

void func_8003AC14(Task *task);
void func_8003AE0C(Task *task);

u8 D_80074164[][3] = {
    { 0xC0, 0, 0 },
    { 0xC0, 0, 0 },
    { 0xC0, 0, 0 },
    { 0, 0, 0xC0 },
    { 0, 0, 0xC0 },
    { 0, 0, 0xC0 },
    { 0, 0, 0xC0 },
    { 0, 0, 0xC0 },
    { 0xC0, 0, 0 },
    { 0xC0, 0, 0 },
    { 0xC0, 0, 0 },
    { 0xC0, 0, 0 },
    { 0xC0, 0, 0 },
    { 0xC0, 0, 0 },
    { 0, 0xC0, 0 },
    { 0xC0, 0, 0 },
    { 0, 0xC0, 0 },
    { 0xC0, 0, 0 },
    { 0xC0, 0, 0 },
    { 0, 0, 0 },
    { 2, 4, 6 },
    { 1, 0xE0, 0x2E },
    { 0, 0, 0x88 },
    { 0x13, 0, 0 },
};

void func_8003AB88(Task *task) {
    switch (task->state) {
    case 0:
        func_8003AC14(task);
        break;
    case 1:
        func_8003AE0C(task);
        break;
    case 2:
        task->state++;
        break;
    case 3:
        func_8004FE30(task);
        break;
    }
}

void func_8003AC14(Task *task) {
    Work3AE0C *work = (Work3AE0C *)&task->owner;
    PlayerState *owner = work->owner;
    SVECTOR *sv;
    s32 i;
    s32 j;
    u8 r;
    u8 g;
    u8 b;
    s32 black;

    task->unk_08 = 2;
    task->state++;
    func_8003F028(0, 4, -1);
    func_80060C3C(owner);
    func_80060CCC(owner);
    D_80185BC8->vx = (task->unk_AA - 6) * 0xE + 7;
    D_80185BC8->vy = task->unk_AE * 0xE + 7;
    D_80185BC8->vz = 5;
    sv = (SVECTOR *)0x1F800000;
    gte_ldv0(D_80185BC8);
    gte_rtps();
    gte_stsxy((u32 *)sv);
    task->unk_AA = sv->vx;
    task->unk_AE = sv->vy;
    r = D_80074164[task->arg - 1][0];
    g = D_80074164[task->arg - 1][1];
    b = D_80074164[task->arg - 1][2];
    black = 0;
    for (i = 0; i < 32; i++) {
        for (j = 0; j < 2; j++) {
            func_80058894(&work->poly[i][j]);
            func_8005881C(&work->poly[i][j], 1);
            setRGB0(&work->poly[i][j], black, 0, 0);
            setRGB1(&work->poly[i][j], r, g, b);
            setRGB2(&work->poly[i][j], r, g, b);
        }
    }
    func_80058A40(&work->tpage[0], 0, 1, 0x20);
    work->tpage[1] = work->tpage[0];
}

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
