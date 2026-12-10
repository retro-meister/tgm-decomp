#include "game.h"

typedef struct {
    SPRT sprt[2];
    DR_TPAGE tpage[2];
    s16 grade_up_spawned;
} SprtWork;

typedef struct {
    u8 active;
    u8 pad_01;
    u8 type;
    u8 arg;
    u8 state;
    u8 pad_05[0x03];
    u16 unused_08;
    u16 pad_0A;
    u8 pad_0C[0x02];
    s16 play_flag;
    u8 pad_10[0x9A];
    s16 pos_x;
    u8 pad_AC[0x02];
    s16 pos_y;
    u8 pad_B0[0x08];
    SprtWork work;
} SprtTask;

s32 Tex_GetTPage(s32 id);
u16 Tex_GetClutRow(s32 id, s32 row);

void Effect_SecretGradeInit(SprtTask *t);
void Effect_SecretGradeUpdate(SprtTask *t);

void Effect_SecretGrade(Task *task) {
    switch (task->state) {
    case 0:
        Effect_SecretGradeInit(task);
        break;
    case 1:
        Effect_SecretGradeUpdate(task);
        break;
    case 2:
        task->state++;
        break;
    case 3:
        Object_Free(task);
        break;
    }
}

void Effect_SecretGradeInit(SprtTask *t) {
    s32 i;
    SprtWork *w;
    SPRT *s;

    w = &t->work;
    w->grade_up_spawned = 0;
    t->unused_08 = 2;
    t->state++;
    for (i = 0; i < 2; i++) {
        s = &w->sprt[i];
        SetSprt(s);
        SetShadeTex(s, 1);
        s->w = 0x1C;
        s->h = 0x1A;
        s->r0 = 0x80;
        s->g0 = 0x80;
        s->b0 = 0x80;
    }
    SetDrawTPage(&w->tpage[0], 0, 1, Tex_GetTPage(0) & 0xFFFF);
    w->tpage[1] = w->tpage[0];
}

void Effect_SecretGradeUpdate(SprtTask *t) {
    SprtWork *w;
    SPRT *s;
    OT_TYPE *ot;
    s32 arg;
    s32 x;
    s32 y;
    u8 u;
    u8 v;
    s32 mod;
    Object *obj;

    w = &t->work;
    arg = t->arg;
    x = t->pos_x;
    y = t->pos_y;
    ot = &g_db->ot[5];
    s = &w->sprt[g_db_index];
    if (arg >= 18) {
        u = 0xBE;
        v = 0x41;
    } else {
        u = (arg % 9) * 0x1C;
        v = 0;
        if (arg >= 9) {
            v = 0x1A;
        }
    }
    mod = arg % 9;
    if (arg >= 9) {
        s->clut = ((mod + 0x1E7) << 6) | 0xC;
    } else {
        s->clut = Tex_GetClutRow(0, mod);
    }
    s->x0 = x;
    s->y0 = y;
    s->u0 = u;
    s->v0 = v;
    Ot_AddPrim(ot, s);
    Ot_AddPrim(ot, &w->tpage[g_db_index]);
    if (w->grade_up_spawned == 0) {
        w->grade_up_spawned = 1;
        obj = Object_Alloc();
        if (obj != NULL) {
            obj->type = 0xA;
            obj->active = 1;
            obj->arg = arg;
            obj->u.grade_up.x = x;
            obj->u.grade_up.y = y - 10;
            obj->owner = NULL;
        }
    }
    if (!(g_mode_flags_latched & t->play_flag)) {
        t->state++;
    }
}
