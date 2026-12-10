#include "game.h"

typedef struct {
    u8 active;
    u8 unk_01;
    u8 type;
    u8 arg;
    u8 state;
    u8 pad_05[0x03];
    s16 unk_08;
    s16 unk_0A;
    u8 pad_0C[0xAC];
    PlayerState *owner;
} GradeUpInitTask;
typedef struct {
    PlayerState *owner;
    POLY_FT4 poly[2];
    s16 unk_54;
    s16 unk_56;
    s16 unk_58;
} GradeUpInitWork;
u16 Tex_GetTPage(s32 id);
u16 Tex_GetClutRow(s32 id, s32 row);
typedef struct {
    PlayerState *owner;
    POLY_FT4 poly[2];
    s16 unk_54;
    s16 unk_56;
    s16 unk_58;
    s16 unk_5A;
} GradeUpWork;
typedef struct {
    u8 active;
    u8 unk_01;
    u8 type;
    u8 arg;
    u8 state;
    u8 pad_05[0xB3];
    GradeUpWork work;
} GradeUpTask;

void Effect_GradeUpInit(GradeUpInitTask *task);
void Effect_GradeUpUpdate(GradeUpTask *t);

void Effect_GradeUp(Task *task) {
    switch (task->state) {
    case 0:
        Effect_GradeUpInit(task);
        break;
    case 1:
        Effect_GradeUpUpdate(task);
        break;
    case 2:
        task->state++;
        break;
    case 3:
        Object_Free(task);
        break;
    }
}

void Effect_GradeUpInit(GradeUpInitTask *task) {
    GradeUpInitWork *work;
    POLY_FT4 *p;
    s32 x;
    s32 y;
    s32 i;

    work = (GradeUpInitWork *)&task->owner;
    work->unk_54 = 0x50;
    work->unk_58 = 0;
    work->unk_56 = -1;
    x = task->unk_08;
    y = task->unk_0A;
    task->state++;
    for (i = 0; i < 2; i++) {
        p = &work->poly[i];
        SetPolyFT4(p);
        p->r0 = 0x50;
        p->g0 = 0x50;
        p->b0 = 0x50;
        p->x0 = x - 5;
        p->y0 = y + 5;
        p->x1 = x + 0x20;
        p->y1 = y + 5;
        p->x2 = x - 5;
        p->y2 = y + 0x28;
        p->x3 = x + 0x20;
        p->y3 = y + 0x28;
        p->u0 = 0;
        p->v0 = 0x96;
        p->u1 = 0x24;
        p->v1 = 0x96;
        p->u2 = 0;
        p->v2 = 0xB8;
        p->u3 = 0x24;
        p->v3 = 0xB8;
        SetSemiTrans(p, 1);
        p->tpage = Tex_GetTPage(1);
        p->clut = Tex_GetClutRow(1, 0);
    }
}

void Effect_GradeUpUpdate(GradeUpTask *t) {
    GradeUpWork *w;
    POLY_FT4 *p;
    OT_TYPE *ot;

    w = &t->work;
    ot = &g_db->ot[2];
    p = &w->poly[g_db_index];
    switch (w->unk_58) {
    case 0:
        w->unk_58++;
        w->unk_54 = 0x50;
        p->r0 = w->unk_54;
        p->g0 = w->unk_54;
        p->b0 = w->unk_54;
        w->unk_5A = 0;
        break;
    case 1:
        p->r0 = w->unk_54;
        p->g0 = w->unk_54;
        p->b0 = w->unk_54;
        if (!(g_mode_flags_latched & 3)) {
            w->unk_58++;
        }
        break;
    case 2:
        if (!(g_mode_flags_latched & 3)) {
            w->unk_54 += w->unk_56 * (w->unk_5A == 2 ? 2 : 20);
        }
        if (w->unk_54 <= 0) {
            w->unk_54 = 0;
        }
        p->r0 = w->unk_54;
        p->g0 = w->unk_54;
        p->b0 = w->unk_54;
        if (w->unk_54 <= 0) {
            w->unk_54 = 0x50;
            w->unk_5A++;
            if (w->unk_5A >= 3) {
                w->unk_58++;
            } else {
                w->unk_58--;
            }
        }
        break;
    default:
        t->state++;
        break;
    }
    Ot_AddPrim(ot, p);
}
