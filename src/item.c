#include "game.h"
#include "gtemac.h"

typedef struct {
    s16 cell[22][12];
} Field;
typedef struct {
    s16 count;
    Field field;
} SavedField;
typedef struct PlayerTask PlayerTask;
void Field_ClearItemBlocks(PlayerState *p);
void ItemTask_End(PlayerTask *task);
typedef struct {
    SPRT sprt[2][3];
    DR_TPAGE tpage[2][3];
} SprtSet2x3;
SprtSet2x3 g_vs_win_lamps[2];
u16 Tex_GetTPage(s32);
u16 Tex_GetClut(s32 id);
typedef struct {
    SPRT sprt[2];
    DR_TPAGE tpage[2];
} SprtSet2;
typedef struct {
    SPRT sprt[2][6];
    DR_TPAGE tpage[2];
} SprtSet2x6;
SprtSet2 g_vs_next_item_icons[2];
SprtSet2x6 g_vs_item_queue_icons[2];
s16 g_vs_next_item[2];
typedef struct {
    POLY_G4 bg[2];
    POLY_G4 bar[2];
    POLY_G4 back[2];
    POLY_G4 shade[2];
    LINE_F3 frame[2][2];
    LINE_F2 tick[2][3];
    SPRT icon[2][3];
    DR_TPAGE tpage0[2];
    DR_TPAGE tpage1[2];
    DR_TPAGE tpage2[2];
} Gauge;
typedef struct {
    u8 pad00[0xC];
    s16 unk0C;
    s16 unk0E;
    s16 unk10;
    u8 pad12[4];
} GaugeState;
typedef struct {
    u16 x;
    u16 pad02;
    u16 y;
    u16 pad06;
} GaugePos;
Gauge g_vs_gauges[2];
GaugeState g_vs_gauge_state[2];
u16 GetTPage(s32 tp, s32 abr, s32 x, s32 y);
void SetPolyG4(POLY_G4 *p);
void SetSemiTrans(void *p, s32 abe);
void SetSprt(SPRT *p);
u16 Tex_GetClutRow(s32 a, s32 b);
typedef struct {
    POLY_G4 poly0[2];
    POLY_G4 poly1[2];
    POLY_G4 poly2[2];
    u8 pad_D8[0x1B0];
} Unk8013DC48;
typedef struct {
    POLY_G4 bar[3][2];
    POLY_G4 frame[2];
    LINE_F3 l3[2][2];
    LINE_F2 l2[2][3];
    LINE_G2 lg[2][3];
    DR_TPAGE tp0[2];
    DR_TPAGE tp1[2];
    DR_TPAGE tp2[2];
} MeterPrims;
typedef struct {
    s16 state;
    s16 timer;
    s16 level;
    s16 unk6[6];
    s16 flag;
    s16 unk14;
} Meter;
typedef struct {
    s16 mode;
    u8 pad_02[10];
    s16 dir[3];
} BgColorAnim;
typedef struct ItemNode {
    u8 unk_00;
    u8 unk_01;
    u8 pad_02[0x0A];
    TaskWork work;
    PlayerState *player;
    struct ItemNode *prev;
    struct ItemNode *next;
} ItemNode;
TASK_LAYOUT(ItemNode, player);
typedef struct {
    SPRT sprt[2][6];
    DR_TPAGE tpage[2];
} ItemQueuePrims;
#define SP_I (*(s32 *)HW_PTR(0x1F800000))
#define SP_T (*(s32 *)HW_PTR(0x1F800008))
#define SP_RECT ((RECT *)HW_PTR(0x1F800010))
typedef struct {
    POLY_G4 g4[2][2];
    s32 frame;
    s16 x0;
    s16 x1;
} Wipe;
struct PlayerTask {
    u8 active;
    u8 type;
    s16 unk_02;
    s16 unk_04;
    s16 unk_06;
    u8 step;
    u8 pad_09[3];
    union {
        SavedField saved;
        Wipe w;
        TaskWork pad;
    } u;
    PlayerState *player;
};
TASK_LAYOUT(PlayerTask, player);
void Sound_Play(s32 bank, s32 id, s32 voice);
typedef struct {
    s32 a;
    s32 b;
    s32 c;
} Vec3;
typedef struct {
    u8 pad_000[0xAB];
    u8 unkAB;
    u8 pad_0AC[0x388 - 0xAC];
    Vec3 unk388;
} Obj;
void VsHud_InitWinLamps(void);
void VsHud_InitItemIcons(void);
void VsHud_InitGauges(void);
void VsHud_ResetGauges(void);
void VsHud_DrawGauges(void);
void Gauge_Animate(BgColorAnim *anim, POLY_G4 *poly, s16 idx, PlayerState *p);
void Gauge_Flash(s16 idx, POLY_G4 *p);
void VsHud_DrawNextItems(void);
s32 ItemTask_ShouldStop(PlayerTask *task);
s32 Item_IsAttackActive(PlayerState *p);
s32 Item_GetKind(u8 type);

u8 g_vs_round_counts[4] = { 1, 3, 5, 0 };

u8 g_vs_wins_needed[4] = { 1, 2, 3, 0 };

s32 g_win_lamp_x[2] = { 110, 202 };

s32 g_win_lamp_uv[2][2] = { { 224, 78 }, { 224, 70 } };

s32 g_next_item_x[2] = { 77, 279 };

s32 g_item_icon_uv[][2] = {
    { 0, 0 },
    { 32, 0 },
    { 64, 0 },
    { 96, 0 },
    { 128, 0 },
    { 160, 0 },
    { 192, 0 },
    { 224, 0 },
    { 0, 18 },
    { 32, 18 },
    { 64, 18 },
    { 96, 18 },
    { 128, 18 },
    { 160, 18 },
    { 192, 18 },
    { 224, 18 },
    { 0, 36 },
    { 32, 36 },
    { 0, 0 },
};

s32 g_vs_round_over = 0;

GaugePos g_gauge_pos[] = { { 0x006E, 0, 0x008A, 0 }, { 0x00C8, 0, 0x008A, 0 } };

u8 g_gauge_flash[] = { 0, 0, 0, 0 };

s32 g_item_queue_x[2] = { 110, 180 };

u8 g_helper_items[] = { 4, 5, 6, 7, 8, 0x0F, 0, 0 };

u8 g_attack_items[] = { 1, 2, 3, 9, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F, 0x10, 0x11, 0x12, 0, 0, 0 };

void Item_Field180(PlayerTask *task) {
    PlayerState *p = task->player;
    PlayerState *other = p->other;
    SavedField *s = &task->u.saved;
    s32 i;
    s32 j;

    if (ItemTask_ShouldStop(task) != 0) {
        return;
    }

    switch (task->step) {
    case 0:
        Field_ClearItemBlocks(p);
        if (!(other->flags & 0x20) && p->active_item == 0 && Item_IsHelperActive(other) == 0) {
            p->active_item = 9;
            other->flags |= 0x2008;
            task->unk_02 = 50;
            task->step++;
        }
        break;
    case 2:
        task->unk_02 = 0;
        s->count = 0;
        s->field = *(Field *)other->field;
        for (i = 1; i < 21; i++) {
            for (j = 1; j < 11; j++) {
                s->field.cell[i][j] = other->field[i][j];
                if (other->field[i][j] & 0xF) {
                    s->count = i;
                }
            }
        }
        other->field_pivot_rot[2] = 0;
        task->step++;
        break;
    case 3:
        if ((p->flags & 0x10000000) || (other->flags & 0x10000000)) {
            other->field_pivot[1] = -0x9A;
            other->field_offset[1] = 0x9A;
            other->field_pivot_rot[2] += 0x40;
            if (other->field_pivot_rot[2] >= 0x800) {
                task->unk_04 = 20;
                task->step++;
            }
        } else {
            other->field_pivot[1] = 0x9A;
            other->field_offset[1] = -0x9A;
            other->field_pivot_rot[2] -= 0x40;
            if (other->field_pivot_rot[2] <= -0x800) {
                task->unk_04 = 20;
                task->step++;
            }
        }
        break;
    case 4:
        if (--task->unk_04 == 0) {
            task->unk_04 = 4;
            task->step++;
        }
        break;
    case 5:
        other->field_offset[1] -= 8;
        if (--task->unk_04 == 0) {
            task->unk_04 = 2;
            task->step++;
        }
        break;
    case 6:
        other->field_offset[1] += 16;
        if (--task->unk_04 == 0) {
            task->step++;
        }
        break;
    case 7:
        Sound_Play(0, 3, -1);
        if (s->count <= 0) {
            task->unk_02 = 50;
            task->step = 10;
            break;
        }
        memset(other->field, 0, sizeof(Field));
        for (i = 20; i > 0; i--) {
            for (j = 1; j < 11; j++) {
                other->field[i][j] = s->field.cell[s->count][j];
            }
            if (--s->count <= 0) {
                break;
            }
        }
        task->unk_04 = 20;
        task->step++;
        break;
    case 8:
        if (--task->unk_04 == 0) {
            task->step++;
        }
        break;
    case 9:
        for (i = 1; i < 21; i++) {
            for (j = 1; j < 11; j++) {
                s->field.cell[i][j] = 0;
            }
        }
        for (i = 1; i < 21; i++) {
            for (j = 1; j < 11; j++) {
                s->field.cell[i][j] = other->field[21 - i][11 - j];
            }
        }
        for (j = 1; j < 11; j++) {
            s->field.cell[21][j] = 0;
        }
        *(Field *)other->field = s->field;
        for (i = 0; i < 3; i++) {
            other->field_pivot_rot[i] = 0;
            other->field_rot[i] = 0;
            other->field_pivot[i] = 0;
            other->field_offset[i] = 0;
        }
        task->unk_02 = 50;
        task->step++;
        break;
    case 1:
    case 10:
        if (--task->unk_02 == 0) {
            task->step++;
        }
        break;
    case 11:
        p->active_item = 0;
        for (i = 0; i < 3; i++) {
            other->field_pivot_rot[i] = 0;
            other->field_rot[i] = 0;
            other->field_pivot[i] = 0;
            other->field_offset[i] = 0;
        }
        other->flags &= ~8;
        other->flags &= ~0x2000;
        ItemTask_End(task);
        break;
    }
}

void VsHud_Init(void) {
    VsHud_InitWinLamps();
    VsHud_InitItemIcons();
    VsHud_InitGauges();
}

void VsHud_InitWinLamps(void) {
    s16 i;
    s16 j;
    s16 k;
    s16 y;
    SprtSet2x3 *p;
    SPRT *s;

    for (i = 0; i < 2; i++) {
        p = &g_vs_win_lamps[i];
        for (j = 0; j < 2; j++) {
            for (k = 0; k < 3; k++) {
                SetDrawTPage(&p->tpage[j][k], 1, 0, Tex_GetTPage(2) & 0xFFFF);
                s = &p->sprt[j][k];
                SetSprt(s);
                p->sprt[j][k].clut = Tex_GetClut(2);
                y = k * 10 + 0x20;
                s->x0 = g_win_lamp_x[j];
                s->y0 = y;
                s->r0 = 0x80;
                s->g0 = 0x80;
                s->b0 = 0x80;
                s->u0 = g_win_lamp_uv[0][0];
                s->v0 = g_win_lamp_uv[0][1];
                s->w = 8;
                s->h = 8;
            }
        }
    }
}

void VsHud_InitItemIcons(void) {
    s16 i;
    s16 j;
    s16 k;
    SprtSet2 *p2;
    SprtSet2x6 *p6;
    SPRT *s;

    for (i = 0; i < 2; i++) {
        p2 = &g_vs_next_item_icons[i];
        for (j = 0; j < 2; j++) {
            SetDrawTPage(&p2->tpage[j], 1, 0, Tex_GetTPage(2) & 0xFFFF);
            s = &p2->sprt[j];
            SetSprt(s);
            s->clut = Tex_GetClut(2);
            s->x0 = g_next_item_x[j];
            s->y0 = 0xD;
            s->r0 = 0x80;
            s->g0 = 0x80;
            s->b0 = 0x80;
            s->w = 0x20;
            s->h = 0x12;
        }
    }
    VsHud_ClearNextItem(-1);
    for (i = 0; i < 2; i++) {
        p6 = &g_vs_item_queue_icons[i];
        for (j = 0; j < 2; j++) {
            SetDrawTPage(&p6->tpage[j], 1, 0, Tex_GetTPage(2) & 0xFFFF);
            for (k = 0; k < 6; k++) {
                SetSprt(&p6->sprt[j][k]);
                s = &p6->sprt[j][k];
                s->clut = Tex_GetClut(2);
                s->x0 = 0;
                s->y0 = 0;
                s->r0 = 0x80;
                s->g0 = 0x80;
                s->b0 = 0x80;
                s->w = 0x20;
                s->h = 0x12;
            }
        }
    }
}

void VsHud_Draw(void) {
    s16 i;
    s16 j;
    s16 n;
    s32 x;
    s32 y;
    u16 v;
    s16 cnt;
    s32 buf[16];
    OT_TYPE *ot;
    SprtSet2x3 *p;

    ot = &g_db->ot[0x64];
    p = &g_vs_win_lamps[g_db_index];
    n = Vs_GetWinsNeeded();
    for (i = 0; i < 2; i++) {
        cnt = g_scene.wins[i];
        for (j = 0; j < n; j++) {
            x = i;
            y = j;
            if (y < cnt) {
                p->sprt[x][y].clut = 0x43E;
                setUV0(&p->sprt[x][y], g_win_lamp_uv[1][0], g_win_lamp_uv[1][1]);
                setRGB0(&p->sprt[x][y], 0xA0, 0x80, 0x80);
                Ot_AddPrim(ot, &p->sprt[x][y]);
                Ot_AddPrim(ot, &p->tpage[x][y]);
            } else {
                p->sprt[x][y].clut = Tex_GetClut(2);
                setRGB0(&p->sprt[x][y], 0x80, 0x80, 0x80);
                Ot_AddPrim(ot, &p->sprt[x][y]);
                Ot_AddPrim(ot, &p->tpage[x][y]);
            }
        }
    }
    if (!(g_mode_flags_latched & 0x20000)) {
        for (i = 0; i < 2; i++) {
            v = g_players[i].next_piece;
            if (v & 0x100) {
                v >>= 11;
                if (v != 0) {
                    g_vs_next_item[i] = v;
                }
            }
        }
    }
    if (g_mode_flags_latched & 0x20000) {
        g_vs_round_over = 1;
    }
    if (g_vs_round_over != 0 && !(g_mode_flags_latched & 0x20000)) {
        VsHud_ClearNextItem(-1);
        VsHud_ResetGauges();
        g_vs_round_over = 0;
    }
    if (!(g_mode_flags_latched & 0x2000)) {
        VsHud_DrawNextItems();
        VsHud_DrawGauges();
    }
}

void VsHud_InitGauges(void) {
    s16 j, i;
    Gauge *g;
    POLY_G4 *pg;
    LINE_F3 *lf;
    LINE_F2 *ln;
    SPRT *sp;
    s16 y, x;

    memset(g_vs_gauges, 0, sizeof(g_vs_gauges));
    memset(g_vs_gauge_state, 0, sizeof(g_vs_gauge_state));
    for (i = 0; i < 2; i++) {
        g = &g_vs_gauges[i];
        g_vs_gauge_state[i].unk0C = g_vs_gauge_state[i].unk0E = g_vs_gauge_state[i].unk10 = -1;
        for (j = 0; j < 2; j++) {
            SetDrawTPage(&g->tpage1[j], 0, 1, GetTPage(1, 1, 0, 0));
            SetDrawTPage(&g->tpage2[j], 0, 1, GetTPage(0, 2, 0, 0));

            pg = &g->bg[j];
            SetPolyG4(pg);
            pg->r0 = 0;
            pg->g0 = 0xFF;
            pg->b0 = 0;
            pg->r1 = 0;
            pg->g1 = 0xFF;
            pg->b1 = 0;
            pg->r2 = 0;
            pg->g2 = 0xA0;
            pg->b2 = 0;
            pg->r3 = 0;
            pg->g3 = 0xA0;
            pg->b3 = 0;

            pg = &g->bar[j];
            SetPolyG4(pg);
            pg->r0 = 0xC8;
            pg->g0 = 0;
            pg->b0 = 0;
            pg->r1 = 0xC8;
            pg->g1 = 0;
            pg->b1 = 0;
            pg->r2 = 0xC8;
            pg->g2 = 0xC8;
            pg->b2 = 0;
            pg->r3 = 0xC8;
            pg->g3 = 0xC8;
            pg->b3 = 0;

            pg = &g->shade[j];
            SetPolyG4(pg);
            SetSemiTrans(pg, 1);
            pg->r0 = 0x78;
            pg->g0 = 0x78;
            pg->b0 = 0x78;
            pg->r1 = 0x78;
            pg->g1 = 0x78;
            pg->b1 = 0x78;
            pg->r2 = 0x78;
            pg->g2 = 0x78;
            pg->b2 = 0x78;
            pg->r3 = 0x78;
            pg->g3 = 0x78;
            pg->b3 = 0x78;

            SetPolyG4(&g->back[j]);

            lf = g->frame[j];
            x = g_gauge_pos[j].x;
            y = g_gauge_pos[j].y;
            SetLineF3(lf);
            lf->r0 = 0xC8;
            lf->g0 = 0xC8;
            lf->b0 = 0xC8;
            lf->x0 = x;
            lf->y0 = y;
            lf->x1 = x + 8;
            lf->y1 = y;
            lf->x2 = x + 8;
            lf->y2 = y + 0x3D;
            lf++;
            SetLineF3(lf);
            lf->r0 = 0xC8;
            lf->g0 = 0xC8;
            lf->b0 = 0xC8;
            lf->x0 = x;
            lf->y0 = y;
            lf->x1 = x;
            lf->y1 = y + 0x3D;
            lf->x2 = x + 8;
            lf->y2 = y + 0x3D;

            if (j == 0) {
                x = g_gauge_pos[0].x + 10;
            } else {
                x = g_gauge_pos[j].x - 5;
            }
            ln = &g->tick[j][0];
            y = g_gauge_pos[j].y;
            SetLineF2(ln);
            ln->r0 = 0xC8;
            ln->g0 = 0xC8;
            ln->b0 = 0xC8;
            ln->x0 = x;
            ln->y0 = y;
            ln->x1 = x + 3;
            ln->y1 = y;
            ln = &g->tick[j][1];
            SetLineF2(ln);
            y += 0x1F;
            ln->r0 = 0xC8;
            ln->g0 = 0xC8;
            ln->b0 = 0xC8;
            ln->x0 = x;
            ln->y0 = y;
            ln->x1 = x + 3;
            ln->y1 = y;
            ln = &g->tick[j][2];
            SetLineF2(ln);
            y += 0x1E;
            ln->r0 = 0xC8;
            ln->g0 = 0xC8;
            ln->b0 = 0xC8;
            ln->x0 = x;
            ln->y0 = y;
            ln->x1 = x + 3;
            ln->y1 = y;

            SetDrawTPage(&g->tpage0[j], 1, 0, Tex_GetTPage(0));

            sp = &g->icon[j][0];
            SetSprt(sp);
            sp->clut = Tex_GetClutRow(0, 0);
            sp->w = 0x14;
            sp->h = 0xE;
            sp->r0 = 0x80;
            sp->g0 = 0x80;
            sp->b0 = 0x80;
            x = g_gauge_pos[j].x;
            y = g_gauge_pos[j].y;
            if (j == 0) {
                sp->x0 = x;
                sp->y0 = y - 0x12;
                sp->u0 = 0;
                sp->v0 = 0xDF;
            } else {
                sp->x0 = x - 10;
                sp->y0 = y - 0x12;
                sp->u0 = 0x18;
                sp->v0 = 0xDF;
            }

            sp = &g->icon[j][1];
            SetSprt(sp);
            sp->clut = Tex_GetClutRow(0, 0);
            sp->u0 = 0x38;
            sp->v0 = 0xDF;
            sp->w = 4;
            sp->h = 6;
            sp->r0 = 0x80;
            sp->g0 = 0x80;
            sp->b0 = 0x80;
            if (j == 0) {
                sp->x0 = x + 0x10;
                sp->y0 = y;
            } else {
                sp->x0 = x - 0xB;
                sp->y0 = y;
            }

            sp = &g->icon[j][2];
            SetSprt(sp);
            sp->clut = Tex_GetClutRow(0, 0);
            sp->u0 = 0x30;
            sp->v0 = 0xDF;
            sp->w = 4;
            sp->h = 6;
            sp->r0 = 0x80;
            sp->g0 = 0x80;
            sp->b0 = 0x80;
            if (j == 0) {
                sp->x0 = x + 0x10;
                sp->y0 = y + 0x38;
            } else {
                sp->x0 = x - 0xB;
                sp->y0 = y + 0x38;
            }
        }
    }
}

void VsHud_ResetGauges(void) {
    s32 i;
    s32 j;
    POLY_G4 *p;
    Unk8013DC48 *s;

    memset(g_vs_gauge_state, 0, sizeof(g_vs_gauge_state));

    for (i = 0; i < 2; i++) {
        g_vs_gauge_state[i].unk10 = -1;
        g_vs_gauge_state[i].unk0E = -1;
        g_vs_gauge_state[i].unk0C = -1;

        s = &g_vs_gauges[i];
        for (j = 0; j < 2; j++) {
            p = &s->poly0[j];
            p->r0 = 0;
            p->g0 = 255;
            p->b0 = 0;
            p->r1 = 0;
            p->g1 = 255;
            p->b1 = 0;
            p->r2 = 0;
            p->g2 = 160;
            p->b2 = 0;
            p->r3 = 0;
            p->g3 = 160;
            p->b3 = 0;
            p->x0 = 0;
            p->y0 = 0;
            p->x1 = 0;
            p->y1 = 0;
            p->x2 = 0;
            p->y2 = 0;
            p->x3 = 0;
            p->y3 = 0;

            p = &s->poly1[j];
            SetPolyG4(p);
            p->r0 = 200;
            p->g0 = 0;
            p->b0 = 0;
            p->r1 = 200;
            p->g1 = 0;
            p->b1 = 0;
            p->r2 = 200;
            p->g2 = 200;
            p->b2 = 0;
            p->r3 = 200;
            p->g3 = 200;
            p->b3 = 0;
            p->x0 = 0;
            p->y0 = 0;
            p->x1 = 0;
            p->y1 = 0;
            p->x2 = 0;
            p->y2 = 0;
            p->x3 = 0;
            p->y3 = 0;

            p = &s->poly2[j];
            SetPolyG4(p);
            p->r0 = 255;
            p->g0 = 0;
            p->b0 = 0;
            p->r1 = 255;
            p->g1 = 0;
            p->b1 = 0;
            p->r2 = 255;
            p->g2 = 255;
            p->b2 = 0;
            p->r3 = 255;
            p->g3 = 255;
            p->b3 = 0;
            p->x0 = 0;
            p->y0 = 0;
            p->x1 = 0;
            p->y1 = 0;
            p->x2 = 0;
            p->y2 = 0;
            p->x3 = 0;
            p->y3 = 0;
        }
    }
}

void VsHud_DrawGauges(void) {
    s16 j;
    s16 i;
    s16 h;
    MeterPrims *p;
    OT_TYPE *ot;
    PlayerState *pl;
    Meter *m;
    POLY_G4 *poly;
    s16 lv;
    s32 x0, x1, y, y1;

    ot = &g_db->ot[0x65];
    p = &g_vs_gauges[g_db_index];
    for (i = 0; i < 2; i++) {
        pl = &g_players[i];
        m = &g_vs_gauge_state[i];
        if (g_vs_round_over != 0) {
            lv = m->level;
        } else {
            lv = m->level = pl->item_counter;
        }
        if (lv >= 2) {
            m->flag = 1;
        }
        for (;;) {
            switch (m->state) {
            case 0:
                h = lv * 3;
                if (m->flag == 1 && lv == 0) {
                    m->state = 1;
                    continue;
                }
                break;
            case 1:
                h = 60;
                if (m->flag == 1 && lv == 1) {
                    m->timer = 0;
                    m->state = 2;
                    continue;
                }
                break;
            case 2:
                h = 60;
                if (pl->active_item != 0 || (m->flag == 1 && lv != 1)) {
                    m->state = 0;
                    continue;
                }
                break;
            }
            break;
        }
        switch (m->state) {
        case 0:
            poly = &p->bar[0][i];
            break;
        case 1:
            poly = &p->bar[1][i];
            break;
        case 2:
            poly = &p->bar[2][i];
            break;
        }
        if (!(g_mode_flags_latched & 3)) {
            Gauge_Animate(m, poly, i, pl);
        }
        x0 = g_gauge_pos[i].x + 1;
        x1 = g_gauge_pos[i].x + 8;
        y = g_gauge_pos[i].y;
        y1 = y + 0x3D;
        poly->x0 = x0;
        poly->y0 = y - (s16)(h - 0x3D);
        poly->x1 = x1;
        poly->y1 = y - (s16)(h - 0x3D);
        poly->x2 = x0;
        poly->y2 = y1;
        poly->x3 = x1;
        poly->y3 = y1;
        Ot_AddPrim(ot, poly);
        Ot_AddPrim(ot, &p->tp1[i]);
        Ot_AddPrim(ot, &p->l3[i][0]);
        Ot_AddPrim(ot, &p->l3[i][1]);
        poly = &p->frame[i];
        poly->x0 = x0;
        poly->y0 = y + 1;
        poly->x1 = x1;
        poly->y1 = y + 1;
        poly->x2 = x0;
        poly->y2 = y1;
        poly->x3 = x1;
        poly->y3 = y1;
        Ot_AddPrim(ot + 1, poly);
        Ot_AddPrim(ot + 1, &p->tp2[i]);
        Ot_AddPrim(ot, &p->l2[i][0]);
        Ot_AddPrim(ot, &p->l2[i][1]);
        Ot_AddPrim(ot, &p->l2[i][2]);
        for (j = 0; j < 3; j++) {
            Ot_AddPrim(ot, &p->lg[i][j]);
        }
        Ot_AddPrim(ot, &p->tp0[i]);
    }
}

void Gauge_Animate(BgColorAnim *anim, POLY_G4 *poly, s16 idx, PlayerState *p) {
    s32 dir;
    s32 next;
    s32 step;

    dir = anim->dir[anim->mode];
    switch (anim->mode) {
    case 0:
        step = dir * 3;
        next = poly->g0 + step;
        if (dir == -1 && next < 0xB4) {
            dir = 1;
        }
        if (dir == 1 && next > 0xFF) {
            dir = -1;
        }
        step = dir * 3;
        poly->g0 += step;
        poly->g1 += step;
        poly->g2 += step;
        poly->g3 += step;
        break;
    case 1:
        next = poly->r0;
        step = dir * 10;
        next += step;
        if (dir == -1 && next < 0xA0) {
            dir = 1;
        }
        if (dir == 1 && next > 0xC8) {
            dir = -1;
        }
        step = dir * 10;
        poly->r0 += step;
        poly->r1 += step;
        poly->r2 += step;
        poly->r3 += step;
        poly->g2 += step;
        poly->g3 += step;
        break;
    case 2:
        Gauge_Flash(idx, poly);
        break;
    }
    anim->dir[anim->mode] = dir;
}

void Gauge_Flash(s16 idx, POLY_G4 *p) {
    if (g_gauge_flash[idx] ^= 1) {
        p->r0 = 0xFF;
        p->g0 = 0;
        p->b0 = 0;
        p->r1 = 0xFF;
        p->g1 = 0;
        p->b1 = 0;
        p->r2 = 0xFF;
        p->g2 = 0xFF;
        p->b2 = 0;
        p->r3 = 0xFF;
        p->g3 = 0xFF;
        p->b3 = 0;
    } else {
        p->r0 = 0;
        p->g0 = 0xFF;
        p->b0 = 0;
        p->r1 = 0;
        p->g1 = 0xFF;
        p->b1 = 0;
        p->r2 = 0xFF;
        p->g2 = 0xFF;
        p->b2 = 0xFF;
        p->r3 = 0xFF;
        p->g3 = 0xFF;
        p->b3 = 0xFF;
    }
}

void VsHud_DrawNextItems(void) {
    s32 i;
    s16 val;
    OT_TYPE *ot;
    SprtPair *pair;

    ot = &g_db->ot[0x64];
    pair = &g_vs_next_item_icons[g_db_index];
    for (i = 0; i < 2; i++) {
        val = g_vs_next_item[i];
        if (val != 0) {
            pair->sprt[i].u0 = g_item_icon_uv[val - 1][0];
            pair->sprt[i].v0 = g_item_icon_uv[val - 1][1];
            Ot_AddPrim(ot, &pair->sprt[i]);
            Ot_AddPrim(ot, &pair->tpage[i]);
        }
    }
}

void VsHud_ClearNextItem(s16 player) {
    if (player == -1) {
        g_vs_next_item[1] = 0;
        g_vs_next_item[0] = 0;
    } else {
        g_vs_next_item[player] = 0;
    }
}

void VsHud_DrawItemQueue(ItemNode *node) {
    u8 cnt[2];
    u8 kind[2];
    u8 slot[2];
    OT_TYPE *ot;
    ItemQueuePrims *prims;
    u8 type;
    u8 i;
    u8 drawn;
    ItemNode *cur;
    u8 side;
    SPRT *s;
    PlayerState *p;
    s32 k;

    cnt[1] = 0;
    cnt[0] = 0;
    kind[1] = 0;
    kind[0] = 0;
    slot[1] = 0;
    slot[0] = 0;
    ot = &g_db->ot[0x46];
    prims = &g_vs_item_queue_icons[g_db_index];
    type = side = Item_GetKind(node->unk_01);
    if (type != 0) {
        drawn = 0;
        p = node->player;
        cnt[p->index]++;
        kind[p->index] = type;
        cur = node->next;
        for (i = 0; i < 5 && cur != NULL; i++) {
            node = cur;
            cur = cur->next;
            side = Item_GetKind(node->unk_01);
            type = side;
            if (type != 0) {
                p = node->player;
                side = p->index;
                cnt[p->index]++;
                kind[p->index] = type;
                side ^= type - 1;
                if (!(cnt[0] == 1 && cnt[1] == 1 && kind[0] == kind[1])) {
                    if (!(cnt[p->index] == 1 && p->active_item == node->unk_01)) {
                        slot[side]++;
                        s = &prims->sprt[side][i];
                        k = node->unk_01;
                        if (k != 0) {
                            s->u0 = g_item_icon_uv[k - 1][0];
                            s->v0 = g_item_icon_uv[k - 1][1];
                            s->x0 = g_item_queue_x[side];
                            s->y0 = 0x64 - (slot[side] - 1) * 0x14;
                            Ot_AddPrim(ot, s);
                            drawn = 1;
                        }
                    }
                }
            }
        }
        if (drawn != 0) {
            Ot_AddPrim(ot, &prims->tpage[drawn]);
        }
    }
}

s32 Vs_GetMaxRounds(void) {
    return g_vs_round_counts[g_game_settings & 3];
}

u8 Vs_GetWinsNeeded(void) {
    return g_vs_wins_needed[g_game_settings & 3];
}

void Item_ExchangeField(PlayerTask *task) {
    PlayerState *p = task->player;
    PlayerState *other = p->other;
    Wipe *w = &task->u.w;
    s32 i;
    s32 k;

    if (ItemTask_ShouldStop(task) != 0) {
        return;
    }

    switch (task->step) {
    case 0:
        Field_ClearItemBlocks(p);
        if (!(other->flags & 0x20) && p->active_item == 0 && Item_IsHelperActive(other) == 0 && Item_IsAttackActive(other) == 0) {
            p->active_item = 0x11;
            for (i = 0; i < 2; i++) {
                SetPolyG4(&w->g4[0][i]);
                SetSemiTrans(&w->g4[0][i], 1);
                setRGB0(&w->g4[0][i], 0, 0, 0);
                setRGB1(&w->g4[0][i], 0xF0, 0xF0, 0xF0);
                setRGB2(&w->g4[0][i], 0, 0, 0);
                setRGB3(&w->g4[0][i], 0xF0, 0xF0, 0xF0);
                w->g4[1][i] = w->g4[0][i];
            }
            task->unk_04 = 1;
            w->x0 = -70;
            w->frame = 0;
            w->x1 = -56;
            other->flags |= 0x2000;
            p->flags |= 8;
            other->flags |= 8;
            p->flags |= 0x2000;
            task->unk_02 = 50;
            task->step++;
        }
        break;
    case 1:
        if (--task->unk_02 == 0) {
            task->step++;
            Sound_Play(0, 6, -1);
        }
        break;
    case 2:
        if (w->frame++ & 1) {
            for (SP_I = 1; SP_I < 21; SP_I++) {
                SP_T = other->field[SP_I][task->unk_04];
                if (!(SP_T & 0x100)) {
                    other->field[SP_I][task->unk_04] = p->field[SP_I][task->unk_04];
                }
                p->field[SP_I][task->unk_04] = SP_T & ~0x100;
            }
            task->unk_04++;
        }
        SP_RECT[0].w = 10;
        SP_RECT[0].x = w->x0;
        SP_RECT[0].y = 0x126;
        SP_RECT[1].w = 10;
        SP_RECT[1].x = w->x1;
        SP_RECT[1].y = 0x126;
        SP_RECT[2].w = 10;
        SP_RECT[2].x = w->x0;
        SP_RECT[2].y = 0xE;
        SP_RECT[3].w = 10;
        SP_RECT[3].x = w->x1;
        SP_RECT[3].y = 0xE;
        SP_T = g_db_index;
        Item_ProjectQuad(&p->mat, &w->g4[SP_T][0]);
        Item_ProjectQuad(&other->mat, &w->g4[SP_T][1]);
        w->x0 += 7;
        w->x1 += 7;
        for (k = 1; k < 11; k++) {
            other->field[21][k] = 0;
            p->field[21][k] = 0;
        }
        if (task->unk_04 == 11) {
            task->unk_02 = 50;
            task->step++;
        }
        break;
    case 3:
        if (--task->unk_02 == 0) {
            p->flags &= ~8;
            other->flags &= ~8;
            other->flags &= ~0x2000;
            p->active_item = 0;
            ItemTask_End(task);
        }
        break;
    }
}

void Item_NegaField(PlayerTask *task) {
    PlayerState *p = task->player;
    PlayerState *other = p->other;
    s32 i;
    s32 j;
    s32 found;
    s16 v;

    if (ItemTask_ShouldStop(task) != 0) {
        return;
    }

    switch (task->step) {
    case 0:
        Field_ClearItemBlocks(p);
        if (!(other->flags & 0x20) && p->active_item == 0 && Item_IsHelperActive(other) == 0) {
            p->active_item = 2;
            other->flags |= 0x2008;
            task->unk_02 = 50;
            task->step++;
        }
        break;
    case 1:
        task->unk_02--;
        if (task->unk_02 == 0) {
            task->step++;
        }
        break;
    case 2:
        task->unk_02 = 0;
        for (i = 1; i < 21; i++) {
            for (j = 1; j < 11; j++) {
                if (other->field[i][j] & 0xF) {
                    task->unk_02 = i;
                }
            }
        }
        if (task->unk_02 <= 0) {
            other->flags &= ~8;
            p->active_item = 0;
            ItemTask_End(task);
        } else {
            task->unk_04 = 1;
            task->unk_06 = 4;
            Sound_Play(0, 5, -1);
            task->step++;
        }
        break;
    case 3:
        if (task->unk_04 > task->unk_02) {
            task->unk_04 = 1;
            task->unk_06 = 4;
            Sound_Play(0, 5, -1);
            task->step++;
            break;
        }
        if (task->unk_06 == 4) {
            for (j = 1; j < 11; j++) {
                v = other->field[task->unk_04][j];
                if (!(v & 0x100) && (v & 0xF)) {
                    other->field[task->unk_04][j] = 1;
                }
            }
        }
        for (j = 1; j < 11; j++) {
            other->field[21][j] = 0;
        }
        if (--task->unk_06 == 0) {
            task->unk_06 = 4;
            task->unk_04++;
            Sound_Play(0, 5, -1);
        }
        break;
    case 4:
        if (task->unk_04 > task->unk_02) {
            task->unk_04 = 1;
            task->unk_06 = 4;
            Sound_Play(0, 5, -1);
            task->step++;
            break;
        }
        if (task->unk_06 == 4) {
            found = 0;
            for (j = 1; j < 11; j++) {
                if (other->field[task->unk_04][j] & 0xF) {
                    found = 1;
                    break;
                }
            }
            if (found) {
                for (j = 1; j < 11; j++) {
                    v = other->field[task->unk_04][j];
                    if (!(v & 0x100)) {
                        if (v & 0xF) {
                            other->field[task->unk_04][j] = 0;
                        } else {
                            other->field[task->unk_04][j] = 1;
                        }
                    }
                }
            }
        }
        if (--task->unk_06 == 0) {
            task->unk_06 = 4;
            task->unk_04++;
            Sound_Play(0, 5, -1);
        }
        break;
    case 5:
        if (task->unk_04 > task->unk_02) {
            task->unk_04 = 1;
            task->unk_06 = 4;
            task->step++;
            Sound_Play(0, 5, -1);
            break;
        }
        if (task->unk_06 == 4) {
            for (j = 1; j < 11; j++) {
                if ((other->field[task->unk_04][j] & 0xF) == 1) {
                    other->field[task->unk_04][j] = task->unk_04 % 7 + 2;
                }
            }
        }
        if (--task->unk_06 == 0) {
            task->unk_06 = 4;
            task->unk_04++;
            Sound_Play(0, 5, -1);
        }
        break;
    case 6:
        task->unk_02 = 0;
        for (i = 1; i < 21; i++) {
            for (j = 1; j < 11; j++) {
                if (!(other->field[i][j] & 0xF)) {
                    break;
                }
            }
            if (j >= 11) {
                task->unk_02 = 1;
                break;
            }
        }
        task->unk_04 = 50;
        task->step++;
        break;
    case 7:
        task->unk_04--;
        if (task->unk_04 == 0) {
            task->step++;
        }
        break;
    case 8:
        other->flags &= ~8;
        other->flags &= ~0x2000;
        if (task->unk_02 != 0) {
            other->phase = 30;
        }
        task->step++;
        p->active_item = 0;
        ItemTask_End(task);
        break;
    }
}

void func_80049BD4(Obj *obj) {
    Vec3 *v = &obj->unk388;
    v->a = 0;
    v->b = 0;
    v->c = 0;
    obj->unkAB = 0;
}

void Item_ProjectQuad(MATRIX *m, POLY_G4 *p) {
    SVECTOR unused;

    SetRotMatrix(m);
    SetTransMatrix(m);

    gte_ldv0((SVECTOR *)HW_PTR(0x1F800010));
    gte_rtps();
    gte_ldv0((SVECTOR *)HW_PTR(0x1F800018));
    gte_stsxy(&p->x0);
    gte_stszotz((s32 *)HW_PTR(0x1F800030));
    gte_rtps();
    gte_ldv0((SVECTOR *)HW_PTR(0x1F800020));
    gte_stsxy(&p->x1);
    gte_rtps();
    gte_ldv0((SVECTOR *)HW_PTR(0x1F800028));
    gte_stsxy(&p->x2);
    gte_rtps();
    gte_stsxy(&p->x3);
    gte_stszotz((s32 *)HW_PTR(0x1F800030));

    *(s32 *)HW_PTR(0x1F800030) = (*(s32 *)HW_PTR(0x1F800030) << 1) >> 1;
    Ot_AddPrim(&g_db->ot[*(s32 *)HW_PTR(0x1F800030) / 4], p);
}

s32 Field_Collapse(PlayerState *p) {
    s32 *sp = (s32 *)HW_PTR(0x1F800000);
    s32 moved = 0;

    for (sp[0] = 1; sp[0] < 22; sp[0]++) {
        sp[1] = 1;
    loop_x:
        if (p->field[sp[0]][sp[1]] == 0) {
            sp[2] = sp[0] + 1;
        loop_y2:
            if (sp[2] < 22) {
                if (p->field[sp[2]][sp[1]] != 0) {
                    p->field[sp[0]][sp[1]] = p->field[sp[2]][sp[1]];
                    moved = 1;
                    p->field[sp[2]][sp[1]] = 0;
                } else {
                    sp[2]++;
                    goto loop_y2;
                }
            }
        }
        sp[1]++;
        if (sp[1] < 11) {
            goto loop_x;
        }
    }
    return moved;
}

s32 ItemTask_ShouldStop(PlayerTask *task) {
    PlayerState *p = task->player;
    s32 i;

    if (g_mode_flags_latched & 3) {
        return 1;
    }
    if (!(p->flags & 1) || (g_mode_flags_latched & 0x40)) {
        for (i = 0; i < 3; i++) {
            p->field_pivot_rot[i] = 0;
            p->field_rot[i] = 0;
            p->field_pivot[i] = 0;
            p->field_offset[i] = 0;
        }
        p->active_item = 0;
        ItemTask_End(task);
        return 1;
    }
    return 0;
}

s32 Item_IsHelperActive(PlayerState *p) {
    s32 i;

    for (i = 0; i < 6; i++) {
        if (g_helper_items[i] == p->active_item) {
            return 1;
        }
    }
    return 0;
}

s32 Item_IsAttackActive(PlayerState *p) {
    s32 i;

    for (i = 0; i < 13; i++) {
        if (g_attack_items[i] == p->active_item) {
            return 1;
        }
    }
    return 0;
}

s32 Item_GetKind(u8 type) {
    s32 i;
    for (i = 0; i < 6; i++) {
        if (g_helper_items[i] == type) {
            return 1;
        }
    }
    for (i = 0; i < 13; i++) {
        if (g_attack_items[i] == type) {
            return 2;
        }
    }
    return 0;
}
