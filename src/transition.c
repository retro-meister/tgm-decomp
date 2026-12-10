#include "game.h"
#include "psyq.h"

typedef struct {
    TILE tile[2];
    s32 step;
    s32 level;
    s16 alpha;
} FadeWork;
void SetSemiTrans(void *p, s32 abe);
void SetTile(TILE *p);
typedef struct {
    POLY_G4 g4[2];
    POLY_F4 f4[2];
    s16 y;
    s16 timer;
} WipeWork;
typedef struct {
    EffectState state;
    DR_TPAGE tpage[2];
    union {
        FadeWork fade;
        WipeWork wipe;
    } work;
} Effect;
Effect g_transition;
void SetPolyF4(POLY_F4 *p);
void SetPolyG4(POLY_G4 *p);

void Transition_FadeOutBlack(void);
void Transition_FadeInBlack(void);
void Transition_FadeOutWhite(void);
void Transition_FadeInWhite(void);
void Transition_None(void);
void Transition_WipeBlack(void);

void (*g_transition_funcs[])(void) = {
    Transition_FadeOutBlack, Transition_FadeInBlack, Transition_FadeOutWhite, Transition_FadeInWhite, Transition_None, Transition_None,
    Transition_WipeBlack,
};

void Transition_None(void) {
}

void Transition_Reset(void)
{
    s32 i;

    g_transition.state.active = 0;
    g_transition.state.arg = 0;
    g_transition.state.type = 0;
    for (i = 0; i < 4; i++) {
        g_transition.state.unk_08[i] = 0;
        g_transition.state.unk_04[i] = 0;
    }
}

s32 Transition_Start(u8 type, u8 arg, s16 timer)
{
    if (g_transition.state.active == 0) {
        g_transition.state.active = 1;
        g_transition.state.step = 0;
        g_transition.state.type = type;
        g_transition.state.arg = arg;
        g_transition.state.unk_08[0] = timer;
        return 0;
    }
    return 1;
}

void Transition_Update(void)
{
    if (g_transition.state.active) {
        g_transition_funcs[g_transition.state.type]();
    }
}

void Transition_FadeOutBlack(void) {
    s32 i;
    FadeWork *w;

    w = &g_transition.work.fade;
    switch (g_transition.state.unk_04[0]) {
    case 0:
        g_transition.state.unk_04[0] = 1;
        SetDrawTPage(&g_transition.tpage[0], 0, 1, 0x40);
        SetDrawTPage(&g_transition.tpage[1], 0, 1, 0x40);
        g_transition.state.unk_08[1] = 0;
        if (g_transition.state.unk_08[0] > 0) {
            w->step = 0xFF0000 / g_transition.state.unk_08[0];
            w->level = 0xFF0000 % g_transition.state.unk_08[0];
            w->alpha = w->level >> 16;
            for (i = 0; i < 2; i++) {
                SetTile(&w->tile[i]);
                SetSemiTrans(&w->tile[i], 1);
                w->tile[i].x0 = 0;
                w->tile[i].y0 = 0;
                w->tile[i].w = 0x200;
                w->tile[i].h = 0xF0;
                w->tile[i].r0 = w->alpha;
                w->tile[i].g0 = w->alpha;
                w->tile[i].b0 = w->alpha;
            }
            AddPrim(g_db->ot, &w->tile[g_db_index]);
            AddPrim(g_db->ot, &g_transition.tpage[g_db_index]);
            break;
        }
        g_transition.state.step = 1;
        g_transition.state.unk_04[0]++;
        for (i = 0; i < 2; i++) {
            SetTile(&w->tile[i]);
            SetSemiTrans(&w->tile[i], 0);
            w->tile[i].x0 = 0;
            w->tile[i].y0 = 0;
            w->tile[i].w = 0x200;
            w->tile[i].h = 0xF0;
            w->tile[i].r0 = 0;
            w->tile[i].g0 = 0;
            w->tile[i].b0 = 0;
        }
        AddPrim(g_db->ot, &w->tile[g_db_index]);
        AddPrim(g_db->ot, &g_transition.tpage[g_db_index]);
        break;
    case 1:
        if (g_transition.state.unk_08[1]++ < g_transition.state.unk_08[0]) {
            w->level += w->step;
            w->alpha = w->level >> 16;
            w->tile[g_db_index].r0 = w->alpha;
            w->tile[g_db_index].g0 = w->alpha;
            w->tile[g_db_index].b0 = w->alpha;
            AddPrim(g_db->ot, &w->tile[g_db_index]);
            AddPrim(g_db->ot, &g_transition.tpage[g_db_index]);
            break;
        }
        g_transition.state.step = 1;
        g_transition.state.unk_04[0]++;
        SetSemiTrans(&w->tile[0], 0);
        SetSemiTrans(&w->tile[1], 0);
        w->tile[0].r0 = 0;
        w->tile[0].g0 = 0;
        w->tile[0].b0 = 0;
        w->tile[1].r0 = 0;
        w->tile[1].g0 = 0;
        w->tile[1].b0 = 0;
        AddPrim(g_db->ot, &w->tile[g_db_index]);
        AddPrim(g_db->ot, &g_transition.tpage[g_db_index]);
        break;
    case 2:
        AddPrim(g_db->ot, &w->tile[g_db_index]);
        AddPrim(g_db->ot, &g_transition.tpage[g_db_index]);
        break;
    }
}

void Transition_FadeInBlack(void) {
    s32 i;
    FadeWork *w;

    w = &g_transition.work.fade;
    switch (g_transition.state.unk_04[0]) {
    case 0:
        g_transition.state.unk_04[0] = 1;
        SetDrawTPage(&g_transition.tpage[0], 0, 1, 0x40);
        SetDrawTPage(&g_transition.tpage[1], 0, 1, 0x40);
        g_transition.state.unk_08[1] = 0;
        if (g_transition.state.unk_08[0] > 0) {
            w->step = 0xFF0000 / g_transition.state.unk_08[0];
            w->level = 0xFF0000 - 0xFF0000 % g_transition.state.unk_08[0];
            w->alpha = w->level >> 16;
            for (i = 0; i < 2; i++) {
                SetTile(&w->tile[i]);
                SetSemiTrans(&w->tile[i], 1);
                w->tile[i].x0 = 0;
                w->tile[i].y0 = 0;
                w->tile[i].w = 0x200;
                w->tile[i].h = 0xF0;
                w->tile[i].r0 = w->alpha;
                w->tile[i].g0 = w->alpha;
                w->tile[i].b0 = w->alpha;
            }
            AddPrim(g_db->ot, &w->tile[g_db_index]);
            AddPrim(g_db->ot, &g_transition.tpage[g_db_index]);
            break;
        }
        g_transition.state.step = 1;
        g_transition.state.unk_04[0]++;
        break;
    case 1:
        if (g_transition.state.unk_08[1]++ < g_transition.state.unk_08[0]) {
            w->level -= w->step;
            w->alpha = w->level >> 16;
            w->tile[g_db_index].r0 = w->alpha;
            w->tile[g_db_index].g0 = w->alpha;
            w->tile[g_db_index].b0 = w->alpha;
            AddPrim(g_db->ot, &w->tile[g_db_index]);
            AddPrim(g_db->ot, &g_transition.tpage[g_db_index]);
            break;
        }
        g_transition.state.step = 1;
        g_transition.state.unk_04[0]++;
        break;
    case 2:
        g_transition.state.active = 0;
        g_transition.state.arg = 0;
        g_transition.state.type = 0;
        {
            s32 j;
            for (j = 0; j < 4; j++) {
                g_transition.state.unk_08[j] = 0;
                g_transition.state.unk_04[j] = 0;
            }
        }
        break;
    }
}

void Transition_FadeOutWhite(void) {
    s32 i;
    FadeWork *w;

    w = &g_transition.work.fade;
    switch (g_transition.state.unk_04[0]) {
    case 0:
        g_transition.state.unk_04[0] = 1;
        SetDrawTPage(&g_transition.tpage[0], 0, 1, 0x20);
        SetDrawTPage(&g_transition.tpage[1], 0, 1, 0x20);
        g_transition.state.unk_08[1] = 0;
        if (g_transition.state.unk_08[0] > 0) {
            w->step = 0xFF0000 / g_transition.state.unk_08[0];
            w->level = 0xFF0000 % g_transition.state.unk_08[0];
            w->alpha = w->level >> 16;
            for (i = 0; i < 2; i++) {
                SetTile(&w->tile[i]);
                SetSemiTrans(&w->tile[i], 1);
                w->tile[i].x0 = 0;
                w->tile[i].y0 = 0;
                w->tile[i].w = 0x200;
                w->tile[i].h = 0xF0;
                w->tile[i].r0 = w->alpha;
                w->tile[i].g0 = w->alpha;
                w->tile[i].b0 = w->alpha;
            }
            AddPrim(g_db->ot, &w->tile[g_db_index]);
            AddPrim(g_db->ot, &g_transition.tpage[g_db_index]);
            break;
        }
        g_transition.state.step = 1;
        g_transition.state.unk_04[0]++;
        for (i = 0; i < 2; i++) {
            SetTile(&w->tile[i]);
            SetSemiTrans(&w->tile[i], 0);
            w->tile[i].x0 = 0;
            w->tile[i].y0 = 0;
            w->tile[i].w = 0x200;
            w->tile[i].h = 0xF0;
            w->tile[i].r0 = 0;
            w->tile[i].g0 = 0;
            w->tile[i].b0 = 0;
        }
        AddPrim(g_db->ot, &w->tile[g_db_index]);
        AddPrim(g_db->ot, &g_transition.tpage[g_db_index]);
        break;
    case 1:
        if (g_transition.state.unk_08[1]++ < g_transition.state.unk_08[0]) {
            w->level += w->step;
            w->alpha = w->level >> 16;
            w->tile[g_db_index].r0 = w->alpha;
            w->tile[g_db_index].g0 = w->alpha;
            w->tile[g_db_index].b0 = w->alpha;
            AddPrim(g_db->ot, &w->tile[g_db_index]);
            AddPrim(g_db->ot, &g_transition.tpage[g_db_index]);
            break;
        }
        g_transition.state.step = 1;
        g_transition.state.unk_04[0]++;
        SetSemiTrans(&w->tile[0], 0);
        SetSemiTrans(&w->tile[1], 0);
        w->tile[0].r0 = 0xFF;
        w->tile[0].g0 = 0xFF;
        w->tile[0].b0 = 0xFF;
        w->tile[1].r0 = 0xFF;
        w->tile[1].g0 = 0xFF;
        w->tile[1].b0 = 0xFF;
        AddPrim(g_db->ot, &w->tile[g_db_index]);
        AddPrim(g_db->ot, &g_transition.tpage[g_db_index]);
        break;
    case 2:
        AddPrim(g_db->ot, &w->tile[g_db_index]);
        AddPrim(g_db->ot, &g_transition.tpage[g_db_index]);
        break;
    }
}

void Transition_FadeInWhite(void) {
    s32 i;
    FadeWork *w;

    w = &g_transition.work.fade;
    switch (g_transition.state.unk_04[0]) {
    case 0:
        g_transition.state.unk_04[0] = 1;
        SetDrawTPage(&g_transition.tpage[0], 0, 1, 0x20);
        SetDrawTPage(&g_transition.tpage[1], 0, 1, 0x20);
        g_transition.state.unk_08[1] = 0;
        if (g_transition.state.unk_08[0] > 0) {
            w->step = 0xFF0000 / g_transition.state.unk_08[0];
            w->level = 0xFF0000 - 0xFF0000 % g_transition.state.unk_08[0];
            w->alpha = w->level >> 16;
            for (i = 0; i < 2; i++) {
                SetTile(&w->tile[i]);
                SetSemiTrans(&w->tile[i], 1);
                w->tile[i].x0 = 0;
                w->tile[i].y0 = 0;
                w->tile[i].w = 0x200;
                w->tile[i].h = 0xF0;
                w->tile[i].r0 = w->alpha;
                w->tile[i].g0 = w->alpha;
                w->tile[i].b0 = w->alpha;
            }
            AddPrim(g_db->ot, &w->tile[g_db_index]);
            AddPrim(g_db->ot, &g_transition.tpage[g_db_index]);
            break;
        }
        g_transition.state.step = 1;
        g_transition.state.unk_04[0]++;
        break;
    case 1:
        if (g_transition.state.unk_08[1]++ < g_transition.state.unk_08[0]) {
            w->level -= w->step;
            w->alpha = w->level >> 16;
            w->tile[g_db_index].r0 = w->alpha;
            w->tile[g_db_index].g0 = w->alpha;
            w->tile[g_db_index].b0 = w->alpha;
            AddPrim(g_db->ot, &w->tile[g_db_index]);
            AddPrim(g_db->ot, &g_transition.tpage[g_db_index]);
            break;
        }
        g_transition.state.step = 1;
        g_transition.state.unk_04[0]++;
        break;
    case 2:
        g_transition.state.active = 0;
        g_transition.state.arg = 0;
        g_transition.state.type = 0;
        {
            s32 j;
            for (j = 0; j < 4; j++) {
                g_transition.state.unk_08[j] = 0;
                g_transition.state.unk_04[j] = 0;
            }
        }
        break;
    }
}

void Transition_WipeBlack(void) {
    s32 i;
    WipeWork *w;

    w = &g_transition.work.wipe;
    switch (g_transition.state.unk_04[0]) {
    case 0:
        g_transition.state.unk_04[0] = 1;
        SetDrawTPage(&g_transition.tpage[0], 0, 1, 0x40);
        SetDrawTPage(&g_transition.tpage[1], 0, 1, 0x40);
        w->y = -0x40;
        w->timer = 0;
        for (i = 0; i < 2; i++) {
            SetPolyG4(&w->g4[i]);
            SetSemiTrans(&w->g4[i], 1);
            setRGB0(&w->g4[i], 0xFF, 0xFF, 0xFF);
            setRGB1(&w->g4[i], 0xFF, 0xFF, 0xFF);
            setRGB2(&w->g4[i], 0, 0, 0);
            setRGB3(&w->g4[i], 0, 0, 0);
            SetPolyF4(&w->f4[i]);
            setRGB0(&w->f4[i], 0, 0, 0);
        }
    case 1:
        w->y += 2;
        if (w->y < 0xF0) {
            setXY4(&w->g4[g_db_index], 0, w->y, 0x200, w->y, 0, w->y + 0x40, 0x200, w->y + 0x40);
            setXY4(&w->f4[g_db_index], 0, 0, 0x200, 0, 0, w->y, 0x200, w->y);
            AddPrim(g_db->ot, &w->g4[g_db_index]);
            AddPrim(g_db->ot, &w->f4[g_db_index]);
            AddPrim(g_db->ot, &g_transition.tpage[g_db_index]);
        } else {
            g_transition.state.step = 1;
            w->timer = 0x10;
            g_transition.state.unk_04[0]++;
            setXY4(&w->f4[g_db_index], 0, 0, 0x200, 0, 0, 0xF0, 0x200, 0xF0);
            AddPrim(g_db->ot, &w->f4[0]);
        }
        break;
    case 2:
        w->timer--;
        if (w->timer == 0) {
            g_transition.state.unk_04[0] = 0;
            g_transition.state.step = 0;
        } else {
            setXY4(&w->f4[g_db_index], 0, 0, 0x200, 0, 0, 0xF0, 0x200, 0xF0);
            AddPrim(g_db->ot, &w->f4[0]);
        }
        break;
    }
}
