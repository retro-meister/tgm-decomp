#include "game.h"

typedef struct {
    u32 owner;
    POLY_G3 poly[32][2];
    DR_TPAGE tpage[2];
    s16 cx;
    s16 cy;
    s16 angles[32];
} TriangleBurstInitWork;
typedef struct {
    u8 active;
    u8 pad_01;
    u8 type;
    u8 arg;
    u8 state;
    u8 pad_05[0x03];
    u16 timer;
    u16 radius;
    u8 pad_0C[0xAC];
    TriangleBurstInitWork work;
} TriangleBurstInitTask;
s32 rand(void);
void SetPolyG3(POLY_G3 *p);
typedef struct {
    PlayerState *owner;
    POLY_G3 poly[32][2];
    DR_TPAGE tpage[2];
    s16 cx;
    s16 cy;
    s16 ang[32];
} TriangleBurstWork;
typedef struct {
    s16 x;
    s16 y;
} Point;
typedef struct {
    Point p[32];
} Scratch;

void Effect_TriangleBurstInit(TriangleBurstInitTask *t);
void Effect_TriangleBurstUpdate(Task *task);

void Effect_TriangleBurst(Task *task) {
    switch (task->state) {
    case 0:
        Effect_TriangleBurstInit(task);
        break;
    case 1:
        Effect_TriangleBurstUpdate(task);
        break;
    case 2:
        task->state++;
        break;
    case 3:
        Object_Free(task);
        break;
    }
}

void Effect_TriangleBurstInit(TriangleBurstInitTask *t) {
    TriangleBurstInitWork *w;
    SVECTOR *sv;
    s32 i;

    w = &t->work;
    sv = (SVECTOR *)HW_PTR(0x1F800000);
    t->radius = 0x14;
    t->state++;
    for (i = 0; i < 32; i++) {
        w->angles[i] = rand() & 0x7FF;
    }
    for (i = 0; i < 32; i++) {
        SetPolyG3(&w->poly[i][0]);
        SetSemiTrans(&w->poly[i][0], 1);
        setRGB0(&w->poly[i][0], 0xC0, 0x20, 0x20);
        setRGB1(&w->poly[i][0], 0x10, 0x10, 0x10);
        setRGB2(&w->poly[i][0], 0x10, 0x10, 0x10);
        w->poly[i][1] = w->poly[i][0];
    }
    SetDrawTPage(&w->tpage[0], 0, 1, 0x20);
    w->tpage[1] = w->tpage[0];
    sv->vx = 0;
    sv->vy = 0x134;
    sv->vz = 0;
    SetRotMatrix(&g_players[t->arg]);
    SetTransMatrix(&g_players[t->arg]);
    gte_ldv0(sv);
    gte_rtps();
    gte_stsxy((u32 *)sv);
    w->cx = sv->vx;
    w->cy = sv->vy;
    Sound_Play(0, 0xD, -1);
}

void Effect_TriangleBurstUpdate(Task *task) {
    s16 tick;
    TriangleBurstWork *work;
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
    pt = (Scratch *)HW_PTR(0x1F800000);
    work = (TriangleBurstWork *)&task->owner;
    cx = work->cx;
    cy = work->cy;
    tick = 0;
    if (!(g_mode_flags_latched & 2)) {
        tick = 1;
    }
    r = task->u.burst.radius;
    amp = r >> 2;
    for (; i < 32; i++) {
        len = r + (amp * rsin(work->ang[i])) / 4096;
        pt->p[i].x = cx + (len * rsin(ang)) / 4096;
        pt->p[i].y = cy + (len * rcos(ang)) / 4096;
        ang += 0x80;
        work->ang[i] += 0x80;
    }
    if ((s16)task->u.burst.timer < 20) {
        fade = 1;
        if (tick && (s16)task->u.burst.radius >= 2) {
            task->u.burst.radius -= 2;
        }
    } else {
        fade = 0;
        if (tick && (s16)task->u.burst.radius < 40) {
            task->u.burst.radius += 1;
        }
    }
    for (i = 0; i < 32; i++) {
        work->poly[i][g_db_index].x0 = cx;
        work->poly[i][g_db_index].y0 = cy;
        work->poly[i][g_db_index].x1 = pt->p[i].x;
        work->poly[i][g_db_index].y1 = pt->p[i].y;
        work->poly[i][g_db_index].x2 = pt->p[(i + 1) & 31].x;
        work->poly[i][g_db_index].y2 = pt->p[(i + 1) & 31].y;
        if (fade) {
            cr = work->poly[i][g_db_index].r0;
            cg = work->poly[i][g_db_index].g0;
            r = work->poly[i][g_db_index].b0;
            cr += -cr >> 3;
            (work->poly[i] + g_db_index)->r0 = cr;
            cg += -cg >> 3;
            (work->poly[i] + g_db_index)->g0 = cg;
            r += -r >> 3;
            (work->poly[i] + g_db_index)->b0 = r;
        }
        Ot_AddPrim(&g_db->ot[4], &work->poly[i][g_db_index]);
    }
    Ot_AddPrim(&g_db->ot[4], &work->tpage[g_db_index]);
    if (tick) {
        task->u.burst.timer--;
        if ((s16)task->u.burst.timer == 0) {
            task->state++;
        }
    }
}
