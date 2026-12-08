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

typedef union {
    s32 l;
    struct {
        s16 lo;
        s16 hi;
    } s;
} Fixed;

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
void func_8005881C(POLY_F4 *p, s32 abe);
void func_800588BC(POLY_F4 *p);
s32 func_8005FA5C(s32 a);
s32 func_8005FB2C(s32 a);

void func_80031CCC(CubeObj *o) {
    CubeWork *w;
    MATRIX *src;
    CubeFace *f;
    u8 *c;
    u8 r, g, b;
    s32 i, j;
    s32 sx, sz;
    s32 col, row;
    s32 ang;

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
    c = D_8007A0C8[o->color & 0xF];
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

    ang = (col - 6) * 160;
    f->poly[0].tag = -1;
    w->x.s.lo = w->y.s.lo = w->z.s.lo = 0;
    w->x.s.hi = (col - 6) * 14 + 7;
    w->z.l = 0;
    w->y.s.hi = row * 14 + 7;
    w->vx = func_8005FA5C(ang) * 12;
    w->vz = func_8005FB2C(ang) * 40;
    w->vy = (22 - row) * 0x3800 + func_80055F1C() % 0x1200;
    w->vx += (22 - row) * w->vx / 22;
    w->m = *src;
    w->rot = 0;
}
