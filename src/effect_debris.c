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
    u8 state;
    u8 pad05[3];
    s16 row;
    s16 col;
    s16 color;
    u8 pad0E[0xAA];
    CubeWork work;
} CubeObj;
extern u8 g_block_colors[][3];
s32 rand(void);
void SetPolyF4(POLY_F4 *p);
s32 rsin(s32 a);
s32 rcos(s32 a);
void Matrix_Load(MATRIX *m);
void Matrix_Translate(s32 x, s32 y, s32 z);

void Effect_DebrisInit(CubeObj *o);
void Effect_DebrisUpdate(CubeObj *o);

void Effect_Debris(Task *task) {
    switch (task->state) {
    case 0:
        Effect_DebrisInit(task);
        break;
    case 1:
        Effect_DebrisUpdate(task);
        break;
    case 2:
        task->state++;
        break;
    case 3:
        Object_Free(task);
        break;
    }
}

void Effect_DebrisInit(CubeObj *o) {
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

    o->state++;
    w = &o->work;
    src = w->src;
    if (o->big) {
        sx = 0x1C;
        sz = 0x14;
    } else {
        sx = 0xE;
        sz = 0xA;
    }
    tbl = g_block_colors[0];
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
            SetPolyF4(&f->poly[j]);
            SetSemiTrans(&f->poly[j], 0);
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
    w->vx = rsin(i) * 12;
    w->vz = rcos(i) * 40;
    w->vy = (22 - row) * 0x3800 + rand() % 0x1200;
    w->vx += (22 - row) * w->vx / 22;
    w->m = *src;
    w->rot = 0;
}

void Effect_DebrisUpdate(CubeObj *o) {
    CubeWork *w = &o->work;
    s32 n = 14;

    if (o->big != 0) {
        n = 28;
    }
    if ((s16)(w->y.l >> 16) <= -n * 6) {
        o->state++;
        return;
    }
    Matrix_Load(&w->m);
    Matrix_Translate((s16)(w->x.l >> 16), (s16)(w->y.l >> 16), (s16)(w->z.l >> 16));
    Matrix_Rotate(w->rot, 'x');
    SetRotMatrix(g_matrix);
    SetTransMatrix(g_matrix);
    Model_Draw(&w->model, g_db->ot, g_db_index);
    if (!(g_mode_flags_latched & 3)) {
        w->rot -= 500;
        w->x.l += w->vx;
        w->y.l += w->vy;
        w->z.l += w->vz;
        w->vy -= 0x6000;
    }
}
