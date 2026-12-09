#include "game.h"

typedef struct {
    POLY_F4 poly[2];
    s32 unk30;
    SVECTOR v[4];
    u8 pad54[8];
} CubeFace;
typedef struct {
    s16 count;
    s16 unk02;
    CubeFace face[6];
    s32 end;
} CubeModel;
typedef struct {
    MATRIX *src;
    MATRIX m;
    s16 rot;
    u8 pad26[2];
    Fixed x;
    Fixed y;
    Fixed z;
    s32 vx;
    s32 vy;
    s32 vz;
    CubeModel model;
} CubeWork;
typedef struct {
    u8 pad00[3];
    u8 big;
    u8 timer;
    u8 pad05[3];
    s16 row;
    s16 col;
    s16 color;
    u8 pad0E[0xAA];
    CubeWork work;
} CubeObj;
extern u8 D_8007A0C8[][3];
s32 func_80055F1C(void);
void func_800588BC(POLY_F4 *p);
s32 func_8005FA5C(s32 a);
s32 func_8005FB2C(s32 a);
typedef struct {
    u8 pad_00[4];
    MATRIX mtx;
    s16 angle;
    u8 pad_26[2];
    s32 pos[3];
    s32 vel[3];
} Debris;
typedef struct {
    u8 pad_00[3];
    u8 unk_03;
    u8 state;
    u8 pad_05[0xB3];
    Debris debris;
    u8 obj[1];
} DebrisTask;
extern u8 *D_80179768;
void func_80031010(MATRIX *m);
void func_80031210(s32 x, s32 y, s32 z);
void func_800313D8(s32 angle, u8 axis);
void func_80060C3C(MATRIX *m);
void func_80060CCC(MATRIX *m);
void func_80050BD0(void *obj, void *ot, s32 idx);

void func_80031CCC(CubeObj *o);
void func_80032328(DebrisTask *t);

void func_80031C40(Task *task) {
    switch (task->state) {
    case 0:
        func_80031CCC(task);
        break;
    case 1:
        func_80032328(task);
        break;
    case 2:
        task->state++;
        break;
    case 3:
        func_8004FE30(task);
        break;
    }
}

void func_80031CCC(CubeObj *o) {
    CubeWork *w;
    MATRIX *src;
    CubeFace *f;
    u8 *c;
    u8 *tbl;
    s32 color;
    u8 r, g, b;
    s32 i, j;
    s32 sx, sz;
    s32 col, row;

    o->timer++;
    w = &o->work;
    src = w->src;
    if (o->big) {
        sx = 0x1C;
        sz = 0x14;
    } else {
        sx = 0xE;
        sz = 0xA;
    }
    tbl = D_8007A0C8[0];
    color = o->color;
    c = tbl + (color & 0xF) * 3;
    row = o->row;
    col = o->col;
    r = c[0] * 3 / 4 + 0x40;
    g = c[1] * 3 / 4 + 0x40;
    b = c[2] * 3 / 4 + 0x40;

    w->model.count = 6;
    w->model.unk02 = 0x28;

    f = &w->model.face[0];
    f->v[0].vx = -sx / 2;
    f->v[0].vy = sx / 2;
    f->v[0].vz = sz / 2;
    f->v[1].vx = sx / 2;
    f->v[1].vy = sx / 2;
    f->v[1].vz = sz / 2;
    f->v[2].vx = -sx / 2;
    f->v[2].vy = -sx / 2;
    f->v[2].vz = sz / 2;
    f->v[3].vx = sx / 2;
    f->v[3].vy = -sx / 2;
    f->v[3].vz = sz / 2;
    f->poly[0].r0 = r;
    f->poly[0].g0 = g;
    f->poly[0].b0 = b;

    f = &w->model.face[1];
    f->v[0].vx = sx / 2;
    f->v[0].vy = sx / 2;
    f->v[0].vz = -sz / 2;
    f->v[1].vx = -sx / 2;
    f->v[1].vy = sx / 2;
    f->v[1].vz = -sz / 2;
    f->v[2].vx = sx / 2;
    f->v[2].vy = -sx / 2;
    f->v[2].vz = -sz / 2;
    f->v[3].vx = -sx / 2;
    f->v[3].vy = -sx / 2;
    f->v[3].vz = -sz / 2;
    f->poly[0].r0 = r * 75 / 100;
    f->poly[0].g0 = g * 75 / 100;
    f->poly[0].b0 = b * 75 / 100;

    f = &w->model.face[2];
    f->v[0].vx = sx / 2;
    f->v[0].vy = sx / 2;
    f->v[0].vz = sz / 2;
    f->v[1].vx = -sx / 2;
    f->v[1].vy = sx / 2;
    f->v[1].vz = sz / 2;
    f->v[2].vx = sx / 2;
    f->v[2].vy = sx / 2;
    f->v[2].vz = -sz / 2;
    f->v[3].vx = -sx / 2;
    f->v[3].vy = sx / 2;
    f->v[3].vz = -sz / 2;
    f->poly[0].r0 = r * 85 / 100;
    f->poly[0].g0 = g * 85 / 100;
    f->poly[0].b0 = b * 85 / 100;

    f = &w->model.face[3];
    f->v[0].vx = sx / 2;
    f->v[0].vy = -sx / 2;
    f->v[0].vz = -sz / 2;
    f->v[1].vx = -sx / 2;
    f->v[1].vy = -sx / 2;
    f->v[1].vz = -sz / 2;
    f->v[2].vx = sx / 2;
    f->v[2].vy = -sx / 2;
    f->v[2].vz = sz / 2;
    f->v[3].vx = -sx / 2;
    f->v[3].vy = -sx / 2;
    f->v[3].vz = sz / 2;
    f->poly[0].r0 = r * 30 / 100;
    f->poly[0].g0 = g * 30 / 100;
    f->poly[0].b0 = b * 30 / 100;

    f = &w->model.face[4];
    f->v[0].vx = -sx / 2;
    f->v[0].vy = sx / 2;
    f->v[0].vz = -sz / 2;
    f->v[1].vx = -sx / 2;
    f->v[1].vy = sx / 2;
    f->v[1].vz = sz / 2;
    f->v[2].vx = -sx / 2;
    f->v[2].vy = -sx / 2;
    f->v[2].vz = -sz / 2;
    f->v[3].vx = -sx / 2;
    f->v[3].vy = -sx / 2;
    f->v[3].vz = sz / 2;
    f->poly[0].r0 = r * 40 / 100;
    f->poly[0].g0 = g * 40 / 100;
    f->poly[0].b0 = b * 40 / 100;

    f = &w->model.face[5];
    f->v[0].vx = sx / 2;
    f->v[0].vy = sx / 2;
    f->v[0].vz = sz / 2;
    f->v[1].vx = sx / 2;
    f->v[1].vy = sx / 2;
    f->v[1].vz = -sz / 2;
    f->v[2].vx = sx / 2;
    f->v[2].vy = -sx / 2;
    f->v[2].vz = sz / 2;
    f->v[3].vx = sx / 2;
    f->v[3].vy = -sx / 2;
    f->v[3].vz = -sz / 2;
    f->poly[0].r0 = r * 60 / 100;
    f->poly[0].g0 = g * 60 / 100;
    f->poly[0].b0 = b * 60 / 100;

    f = w->model.face;
    for (i = 0; i < 6; i++) {
        for (j = 0; j < 2; j++) {
            func_800588BC(&f->poly[j]);
            func_8005881C(&f->poly[j], 0);
        }
        f->poly[1].r0 = f->poly[0].r0;
        f->poly[1].g0 = f->poly[0].g0;
        f->poly[1].b0 = f->poly[0].b0;
        f++;
    }

    i = (col - 6) * 160;
    f->poly[0].tag = -1;
    w->x.w.lo = w->y.w.lo = w->z.w.lo = 0;
    w->x.w.hi = (col - 6) * 14 + 7;
    w->y.w.hi = row * 14 + 7;
    w->z.l = 0;
    w->vx = func_8005FA5C(i) * 12;
    w->vz = func_8005FB2C(i) * 40;
    w->vy = (22 - row) * 0x3800 + func_80055F1C() % 0x1200;
    w->vx += (22 - row) * w->vx / 22;
    w->m = *src;
    w->rot = 0;
}

void func_80032328(DebrisTask *t) {
    Debris *d = &t->debris;
    s32 n = 14;

    if (t->unk_03 != 0) {
        n = 28;
    }
    if ((s16)(d->pos[1] >> 16) <= -n * 6) {
        t->state++;
        return;
    }
    func_80031010(&d->mtx);
    func_80031210((s16)(d->pos[0] >> 16), (s16)(d->pos[1] >> 16), (s16)(d->pos[2] >> 16));
    func_800313D8(d->angle, 'x');
    func_80060C3C(D_801C1218);
    func_80060CCC(D_801C1218);
    func_80050BD0(t->obj, D_80179768 + 0x70, D_80179770);
    if (!(D_801C1208 & 3)) {
        d->angle -= 500;
        d->pos[0] += d->vel[0];
        d->pos[1] += d->vel[1];
        d->pos[2] += d->vel[2];
        d->vel[1] -= 0x6000;
    }
}
