#include "game.h"
#include "gtemac.h"

typedef struct {
    PlayerState *owner;
    POLY_G3 poly[32][2];
    DR_TPAGE tpage[2];
} ItemActivateWork;

void SetPolyG3(POLY_G3 *p);

void Effect_ItemActivateInit(Task *task);
void Effect_ItemActivateUpdate(Task *task);

u8 g_item_activate_colors[][3] = {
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

void Effect_ItemActivate(Task *task) {
    switch (task->state) {
    case 0:
        Effect_ItemActivateInit(task);
        break;
    case 1:
        Effect_ItemActivateUpdate(task);
        break;
    case 2:
        task->state++;
        break;
    case 3:
        Object_Free(task);
        break;
    }
}

void Effect_ItemActivateInit(Task *task) {
    ItemActivateWork *work = (ItemActivateWork *)&task->owner;
    PlayerState *owner = work->owner;
    SVECTOR *sv;
    s32 i;
    s32 j;
    u8 r;
    u8 g;
    u8 b;
    s32 black;

    task->u.item_activate.radius = 2;
    task->state++;
    Sound_Play(0, 4, -1);
    SetRotMatrix(owner);
    SetTransMatrix(owner);
    g_scratch_svec->vx = (task->pos_x - 6) * 0xE + 7;
    g_scratch_svec->vy = task->pos_y * 0xE + 7;
    g_scratch_svec->vz = 5;
    sv = (SVECTOR *)HW_PTR(0x1F800000);
    gte_ldv0(g_scratch_svec);
    gte_rtps();
    gte_stsxy((u32 *)sv);
    task->pos_x = sv->vx;
    task->pos_y = sv->vy;
    r = g_item_activate_colors[task->arg - 1][0];
    g = g_item_activate_colors[task->arg - 1][1];
    b = g_item_activate_colors[task->arg - 1][2];
    black = 0;
    for (i = 0; i < 32; i++) {
        for (j = 0; j < 2; j++) {
            SetPolyG3(&work->poly[i][j]);
            SetSemiTrans(&work->poly[i][j], 1);
            setRGB0(&work->poly[i][j], black, 0, 0);
            setRGB1(&work->poly[i][j], r, g, b);
            setRGB2(&work->poly[i][j], r, g, b);
        }
    }
    SetDrawTPage(&work->tpage[0], 0, 1, 0x20);
    work->tpage[1] = work->tpage[0];
}

void Effect_ItemActivateUpdate(Task *task) {
    ItemActivateWork *work = (ItemActivateWork *)&task->owner;
    s16 cx = task->pos_x;
    s16 cy = task->pos_y;
    s16 r = task->u.item_activate.radius;
    s16 ang = 0;
    s32 i;
    POLY_G3 *p;

    for (i = 0; i < 32; i++) {
        p = &work->poly[i][g_db_index];
        p->x0 = cx;
        p->y0 = cy;
        p->x1 = cx + (r * rsin(ang)) / 4096;
        p->y1 = cy + (r * rcos(ang)) / 4096;
        ang += 0x80;
        p->x2 = cx + (r * rsin(ang)) / 4096;
        p->y2 = cy + (r * rcos(ang)) / 4096;
        Ot_AddPrim(&g_db->ot[5], p);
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
    Ot_AddPrim(&g_db->ot[5], &work->tpage[g_db_index]);
    task->u.item_activate.radius += 12;
    if ((s16)task->u.item_activate.radius > 280) {
        task->state++;
    }
}
