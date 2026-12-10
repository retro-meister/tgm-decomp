#include "game.h"
#include "gtemac.h"

s32 g_grade_kanji_streams[2];
s32 KanjiFntOpen(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7, s32 a8, s32 a9);
typedef struct PlayerTask PlayerTask;
void Field_ClearItemBlocks(PlayerState *p);
s32 ItemTask_ShouldStop(PlayerTask *task);
void ItemTask_End(PlayerTask *task);
typedef struct {
    POLY_G4 poly[10];
    LINE_F3 line0[4];
    LINE_F3 line1[4];
    LINE_F3 trail[2][6];
    DR_TPAGE tpage[2];
    s16 col;
    s16 cursorX;
    s16 reticle_size;
    u8 trail_count;
    u8 trail_head;
    u8 right_presses;
    u8 left_presses;
} LaserBlockWork;
struct PlayerTask {
    u8 active;
    u8 type;
    s16 unk_02;
    s16 unk_04;
    s16 unk_06;
    u8 step;
    u8 pad_09[3];
    union {
        LaserBlockWork work;
        TaskWork pad;
    } u;
    PlayerState *player;
};
TASK_LAYOUT(PlayerTask, player);
void Sound_PlayScaled(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4);
void LaserBlock_DrawBeam(LaserBlockWork *w, MATRIX *m);
void Poly_DarkenG4(POLY_G4 *poly, s16 amount);
s16 LaserBlock_GetColumn(PlayerState *p);

char *g_grade_names_ja[] = {
    "\x82\x58\x8B\x89", "\x82\x57\x8B\x89", "\x82\x56\x8B\x89", "\x82\x55\x8B\x89", "\x82\x54\x8B\x89",
    "\x82\x53\x8B\x89", "\x82\x52\x8B\x89", "\x82\x51\x8B\x89", "\x82\x50\x8B\x89", "\x8F\x89\x92\x69",
    "\x93\xF1\x92\x69", "\x8E\x4F\x92\x69", "\x8E\x6C\x92\x69", "\x8C\xDC\x92\x69", "\x98\x5A\x92\x69",
    "\x8E\xB5\x92\x69", "\x94\xAA\x92\x69", "\x8B\xE3\x92\x69", "\x96\xBC\x90\x6C",
};

u8 g_laser_beam_colors[5][12] = {
    { 0, 0, 0, 0, 0xC8, 0, 0, 0, 0, 0, 0xC8, 0 },
    { 0, 0xC8, 0, 0xFF, 0xFF, 0xFF, 0, 0xC8, 0, 0xFF, 0xFF, 0xFF },
    { 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { 0xFF, 0xFF, 0xFF, 0, 0xC8, 0, 0xFF, 0xFF, 0xFF, 0, 0xC8, 0 },
    { 0, 0xC8, 0, 0, 0, 0, 0, 0xC8, 0, 0, 0, 0 },
};

u8 g_laser_beam_x[] = { 0, 0x0A, 0x0D, 0x0F, 0x12, 0, 0, 0 };

u8 g_laser_beam_w[] = { 0x0A, 3, 2, 3 OVERREAD(0x0C) };

void Grade_OpenKanjiFont(void) {
    s32 r;
    KanjiFntClose();
    r = KanjiFntOpen(0x78, 0x9C, 0x60, 0x40, 0x3C0, 0x100, 0x3C0, 0x200, 0, 0x40);
    g_grade_kanji_streams[1] = r;
    g_grade_kanji_streams[0] = r;
}

void Grade_PrintKanji(void) {
    s32 sel[2];
    s32 i;

    for (i = 0; i < 2; i++) {
        sel[i] = g_players[i].grade;
        sel[i] = (sel[i] < 0) ? 0 : (sel[i] > 18) ? 18 : sel[i];
    }
    KanjiFntPrint("%s %s", g_grade_names_ja[sel[0]], g_grade_names_ja[sel[1]]);
    KanjiFntFlush(-1);
}

void Item_HardBlock(PlayerTask *task) {
    PlayerState *p = task->player;
    PlayerState *other = p->other;
    Object *obj;

    if (ItemTask_ShouldStop(task) != 0) {
        return;
    }

    switch (task->step) {
    case 0:
        Field_ClearItemBlocks(p);
        if (!(other->flags & 0x20) && p->active_item == 0 && Item_IsHelperActive(other) == 0) {
            p->active_item = 11;
            obj = Object_Alloc();
            if (obj != NULL) {
                obj->active = 1;
                obj->type = 2;
                obj->arg = other->index;
                obj->unk_08 = 45;
            }
            other->flags |= 0x2008;
            task->unk_02 = 60;
            task->step++;
        }
        break;
    case 1:
        task->unk_02--;
        if (task->unk_02 == 0) {
            other->next_piece = (other->next_piece & 0xFF0F) | 0x20;
            task->step++;
        }
        break;
    case 2:
        other->flags |= 0x04000000;
        task->step++;
        break;
    case 3:
        other->flags &= ~0x2000;
        other->flags &= ~8;
        p->active_item = 0;
        ItemTask_End(task);
        break;
    }
}

void Item_LaserBlock(PlayerTask *task) {
    PlayerState *p = task->player;
    PlayerState *other = p->other;
    LaserBlockWork *w = &task->u.work;
    s32 i;
    s32 buf;
    s32 z0;
    s32 z1;
    LINE_F3 *l0;
    LINE_F3 *l1;
    POLY_G4 *g;
    Object *obj;
    s32 x;
    s32 t;

    if (ItemTask_ShouldStop(task) != 0) {
        return;
    }

    switch (task->step) {
    case 0:
        Field_ClearItemBlocks(p);
        if (!(other->flags & 0x20) && p->active_item == 0 && Item_IsHelperActive(other) == 0) {
            p->active_item = 12;
            other->flags |= 0x2008;
            SetDrawTPage(&w->tpage[0], 0, 1, GetTPage(1, 1, 0, 0) & 0xFFFF);
            SetDrawTPage(&w->tpage[1], 0, 1, GetTPage(1, 1, 0, 0) & 0xFFFF);
            for (i = 0; i < 10; i++) {
                u8 *c = g_laser_beam_colors[i % 5];
                g = &w->poly[i];
                SetPolyG4(g);
                SetSemiTrans(g, 1);
                g->r0 = c[0];
                g->g0 = c[1];
                g->b0 = c[2];
                g->r1 = c[3];
                g->g1 = c[4];
                g->b1 = c[5];
                g->r2 = c[6];
                g->g2 = c[7];
                g->b2 = c[8];
                g->r3 = c[9];
                g->g3 = c[10];
                g->b3 = c[11];
            }
            for (i = 0; i < 4; i++) {
                SetLineF3(&w->line0[i]);
                setRGB0(&w->line0[i], 0x10, 0xFF, 0x10);
                SetLineF3(&w->line1[i]);
                setRGB0(&w->line1[i], 0xFF, 0xFF, 0x10);
            }
            for (buf = 0; buf < 2; buf++) {
                for (i = 0; i < 6; i++) {
                    SetLineF3(&w->trail[buf][i]);
                }
            }
            w->col = LaserBlock_GetColumn(other);
            w->cursorX = w->col * 0xE - 0x46;
            w->reticle_size = 0x54;
            w->trail_head = 0;
            w->trail_count = 0;
            w->left_presses = 0;
            w->right_presses = 0;
            task->unk_02 = 20;
            task->step++;
        }
        break;
    case 1:
        task->unk_02--;
        if (task->unk_02 == 0) {
            task->unk_02 = 30;
            task->unk_04 = 0;
            task->step++;
        }
        break;
    case 2:
        if (w->reticle_size > 0) {
            if (g_pad_pressed[other->index] & 0x2000) {
                w->right_presses++;
                if ((u8)(w->right_presses % 3) == 0) {
                    w->col++;
                }
                w->col = (w->col < 0) ? 0 : (w->col >= 10) ? 9 : w->col;
                w->cursorX = w->col * 0xE - 0x46;
            }
            if (g_pad_pressed[other->index] & 0x8000) {
                w->left_presses++;
                if ((u8)(w->left_presses % 3) == 0) {
                    w->col--;
                }
                w->col = (w->col < 0) ? 0 : (w->col >= 10) ? 9 : w->col;
                w->cursorX = w->col * 0xE - 0x46;
            }
        }
        LaserBlock_DrawBeam(w, &other->mat);
        if (w->reticle_size > 0) {
            SetRotMatrix(&other->mat);
            SetTransMatrix(&other->mat);
            buf = g_db_index;
            g_scratch_svec->vz = 5;
            g_scratch_svec->vy = w->reticle_size + 0x134;
            g_scratch_svec->vx = w->cursorX - w->reticle_size;
            l0 = &w->line0[buf * 2];
            l1 = &w->line0[buf * 2 + 1];
            gte_ldv0(g_scratch_svec);
            gte_rtps();
            gte_stsxy(&l0->x1);
            g_scratch_svec->vx += 0xE + w->reticle_size * 2;
            gte_ldv0(g_scratch_svec);
            gte_rtps();
            gte_stsxy(&l0->x0);
            gte_stsxy(&l1->x0);
            gte_stszotz(&z0);
            g_scratch_svec->vy -= 0xE + w->reticle_size * 2;
            gte_ldv0(g_scratch_svec);
            gte_rtps();
            gte_stsxy(&l1->x1);
            g_scratch_svec->vx = w->cursorX - w->reticle_size;
            gte_ldv0(g_scratch_svec);
            gte_rtps();
            gte_stsxy(&l0->x2);
            gte_stsxy(&l1->x2);
            gte_stszotz(&z1);
            z1 = (z1 + z0) / 2;
            AddPrim(&g_db->ot[z1 / 4], l0);
            AddPrim(&g_db->ot[z1 / 4], l1);
            for (i = 0; i < w->trail_count; i++) {
                setRGB0(&w->trail[buf][i * 2], 0x10, 0xA0, 0x10);
                setRGB0(&w->trail[buf][i * 2 + 1], 0x10, 0xA0, 0x10);
                AddPrim(&g_db->ot[z1 / 4], &w->trail[buf][i * 2]);
                AddPrim(&g_db->ot[z1 / 4], &w->trail[buf][i * 2 + 1]);
            }
        }
        if (w->reticle_size <= 0) {
            task->unk_02--;
            if (task->unk_02 == 0) {
                task->unk_02 = 0;
                task->unk_04 = 21;
                task->step++;
            }
        } else {
            task->unk_04++;
            if ((task->unk_04 & 3) == 0) {
                w->reticle_size -= 4;
                if (w->reticle_size < 0) {
                    w->reticle_size = 0;
                }
                Sound_Play(0, 0x1A, -1);
                w->trail[0][w->trail_head] = *l0;
                (&w->trail[0][w->trail_head])[1] = *l1;
                w->trail[1][w->trail_head] = *l0;
                (&w->trail[1][w->trail_head])[1] = *l1;
                w->trail_head = (w->trail_head + 2) % 6;
                w->trail_count = (w->trail_count + 1) % 3;
            }
        }
        break;
    case 3:
        if (task->unk_02 == 0) {
            Sound_PlayScaled(0, 0xE, -1, 0x64, 0);
        }
        SetRotMatrix(&other->mat);
        SetTransMatrix(&other->mat);
        buf = g_db_index;
        for (i = 0; i < 5; i++) {
            g = &w->poly[buf * 5 + i];
            g_scratch_svec->vz = 5;
            t = w->col * 0xE;
            x = g_laser_beam_x[i] + t - 0x4D;
            g_scratch_svec->vy = 0x126;
            g_scratch_svec->vx = x;
                gte_ldv0(g_scratch_svec);
                gte_rtps();
                gte_stsxy(&g->x0);
                g_scratch_svec->vx += g_laser_beam_w[i];
                gte_ldv0(g_scratch_svec);
                gte_rtps();
                gte_stsxy(&g->x1);
                gte_stszotz(&z0);
                g_scratch_svec->vy -= task->unk_02 * 0xE;
                gte_ldv0(g_scratch_svec);
                gte_rtps();
                gte_stsxy(&g->x3);
                g_scratch_svec->vx = x;
            gte_ldv0(g_scratch_svec);
            gte_rtps();
            gte_stsxy(&g->x2);
            gte_stszotz(&z1);
            z1 = (z1 + z0) / 2;
            AddPrim(&g_db->ot[z1 / 4], g);
        }
        AddPrim(&g_db->ot[z1 / 4], &w->tpage[buf]);
        i = task->unk_04;
        if (i >= 2) {
            task->unk_04--;
        }
        if (other->field[i][w->col + 1] != 0) {
            obj = Object_Alloc();
            if (obj != NULL) {
                obj->active = 1;
                obj->type = 0;
                obj->arg = 0;
                obj->unk_08 = i;
                obj->unk_0A = w->col + 1;
                obj->unk_0C = other->field[i][w->col + 1];
                obj->owner = other;
            }
            other->field[i][w->col + 1] = 0;
            Sound_Play(0, 2, -1);
        }
        task->unk_02++;
        if (task->unk_02 >= 21) {
            task->unk_02 = 15;
            task->unk_04 = 30;
            task->step++;
        }
        break;
    case 4:
        if (task->unk_02 != 0) {
            task->unk_02--;
        }
        SetRotMatrix(&other->mat);
        SetTransMatrix(&other->mat);
        buf = g_db_index;
        for (i = 0; i < 5; i++) {
            g = &w->poly[buf * 5 + i];
            if (task->unk_02 <= 0) {
                Poly_DarkenG4(g, 0x10);
            }
            g_scratch_svec->vz = 5;
            t = w->col * 0xE;
            x = g_laser_beam_x[i] + t - 0x4D;
            g_scratch_svec->vy = 0x126;
            g_scratch_svec->vx = x;
            gte_ldv0(g_scratch_svec);
            gte_rtps();
            gte_stsxy(&g->x0);
            g_scratch_svec->vx += g_laser_beam_w[i];
            gte_ldv0(g_scratch_svec);
            gte_rtps();
            gte_stsxy(&g->x1);
            gte_stszotz(&z0);
            g_scratch_svec->vy -= 0x118;
            gte_ldv0(g_scratch_svec);
            gte_rtps();
            gte_stsxy(&g->x3);
            g_scratch_svec->vx = x;
            gte_ldv0(g_scratch_svec);
            gte_rtps();
            gte_stsxy(&g->x2);
            gte_stszotz(&z1);
            z1 = (z1 + z0) / 2;
            AddPrim(&g_db->ot[z1 / 4], g);
        }
        AddPrim(&g_db->ot[z1 / 4], &w->tpage[buf]);
        if (task->unk_02 <= 0) {
            task->unk_04--;
            if (task->unk_04 == 0) {
                task->unk_02 = 50;
                task->step++;
            }
        }
        break;
    case 5:
        task->unk_02--;
        if (task->unk_02 == 0) {
            task->step++;
        }
        break;
    case 6:
        for (i = 0; i < 3; i++) {
            other->field_pivot_rot[i] = 0;
            other->field_rot[i] = 0;
            other->field_pivot[i] = 0;
            other->field_offset[i] = 0;
        }
        other->flags &= ~8;
        other->flags &= ~0x2000;
        p->active_item = 0;
        ItemTask_End(task);
        break;
    }
}

void LaserBlock_DrawBeam(LaserBlockWork *w, MATRIX *m) {
    LINE_F3 *l0;
    LINE_F3 *l1;
    s32 z0;
    s32 z1;
    s32 buf;

    SetRotMatrix(m);
    SetTransMatrix(m);
    buf = g_db_index;
    l0 = &w->line1[buf * 2];
    l1 = &w->line1[buf * 2 + 1];
    g_scratch_svec->vz = 5;
    g_scratch_svec->vy = 0x134;
    g_scratch_svec->vx = w->cursorX;
    gte_ldv0(g_scratch_svec);
    gte_rtps();
    gte_stsxy(&l0->x1);
    g_scratch_svec->vx += 0xE;
    gte_ldv0(g_scratch_svec);
    gte_rtps();
    gte_stsxy(&l0->x0);
    gte_stsxy(&l1->x0);
    gte_stszotz(&z0);
    g_scratch_svec->vy -= 0xE;
    gte_ldv0(g_scratch_svec);
    gte_rtps();
    gte_stsxy(&l1->x1);
    g_scratch_svec->vx = w->cursorX;
    gte_ldv0(g_scratch_svec);
    gte_rtps();
    gte_stsxy(&l0->x2);
    gte_stsxy(&l1->x2);
    gte_stszotz(&z1);
    z1 = (z1 + z0) / 2;
    if (buf != 0) {
        l0->r0 = 0xFF;
        l0->g0 = 0xFF;
        l0->b0 = 0;
        l1->r0 = 0xFF;
        l1->g0 = 0xFF;
        l1->b0 = 0;
    } else {
        l0->r0 = 0;
        l0->g0 = 0xFF;
        l0->b0 = 0;
        l1->r0 = 0;
        l1->g0 = 0xFF;
        l1->b0 = 0;
    }
    AddPrim(&g_db->ot[z1 / 4], l0);
    AddPrim(&g_db->ot[z1 / 4], l1);
}

void Poly_DarkenG4(POLY_G4 *poly, s16 amount) {
    u8 *colors[4];
    u8 *c;
    s32 i;
    s32 j;
    s32 v;

    colors[0] = &poly->r0;
    colors[1] = &poly->r1;
    colors[2] = &poly->r2;
    colors[3] = &poly->r3;
    for (i = 0; i < 4; i++) {
        c = colors[i];
        for (j = 0; j < 3; j++) {
            v = *c;
            if (v >= amount) {
                v -= amount;
            }
            *c++ = v;
        }
    }
}

s16 LaserBlock_GetColumn(PlayerState *p) {
    if ((p->piece & 0xF) == 2 && ((s16)p->rot == 1 || (s16)p->rot == 3)) {
        return p->x.w.hi + 1;
    }
    return p->x.w.hi;
}
