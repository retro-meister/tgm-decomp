#include "game.h"

typedef struct {
    SPRT_8 top[128];
    SPRT_8 small[768];
    SPRT large[512];
} TextBuf;
TextBuf g_text_buf[2];
DR_TPAGE g_text_top_tpage[2];
DR_TPAGE g_text_tpage[2];
DR_TPAGE g_text_large_tpage[2];
u16 g_text_top_count[2];
u16 g_text_count[2];
u16 g_text_large_count[2];
u16 g_text_top_tpage_id;
u16 g_text_cluts[16];
u16 g_text_large_cluts[16];
u16 GetClut(s32 x, s32 y);
void SetSprt8(SPRT_8 *p);
typedef struct PlayerTask PlayerTask;
void Field_ClearItemBlocks(PlayerState *p);
s32 ItemTask_ShouldStop(PlayerTask *task);
void ItemTask_End(PlayerTask *task);
typedef struct {
    s16 cell[22][12];
} FieldCopy;
typedef struct {
    FieldCopy save;
    s16 list[22];
    s16 num;
} FieldWork;
struct PlayerTask {
    u8 active;
    u8 type;
    s16 unk_02;
    s16 unk_04;
    s16 unk_06;
    u8 step;
    u8 pad_09[3];
    union {
        FieldWork work;
        TaskWork pad;
    } u;
    PlayerState *player;
};
TASK_LAYOUT(PlayerTask, player);
#define SP_COL (*(s32 *)HW_PTR(0x1F800004))

void Text_Flush(void) {
    s32 n;
    SPRT_8 *sp8;
    SPRT *sp;
    OT_TYPE *ot1;
    OT_TYPE *ot2;

    sp8 = g_text_buf[g_db_index].top;
    n = g_text_top_count[g_db_index];
    ot1 = &g_db->ot[0x404];
    ot2 = &g_db->ot[3];
    while (n-- > 0) {
        Ot_AddPrim(ot1, sp8++);
    }
    Ot_AddPrim(ot1, &g_text_top_tpage[g_db_index]);

    n = g_text_count[g_db_index];
    sp8 = g_text_buf[g_db_index].small;
    while (n-- > 0) {
        Ot_AddPrim(ot2, sp8++);
    }
    Ot_AddPrim(ot2, &g_text_tpage[g_db_index]);

    n = g_text_large_count[g_db_index];
    sp = g_text_buf[g_db_index].large;
    while (n-- > 0) {
        Ot_AddPrim(ot2, sp++);
    }
    Ot_AddPrim(ot2, &g_text_large_tpage[g_db_index]);

    g_text_top_count[g_db_index] = 0;
    g_text_count[g_db_index] = 0;
    g_text_large_count[g_db_index] = 0;
}

void Text_Init(void) {
    s32 i;
    SPRT_8 *p0;
    SPRT_8 *p1;
    SPRT *s0;
    SPRT *s1;

    g_text_large_count[0] = g_text_large_count[1] = 0;
    g_text_count[0] = g_text_count[1] = 0;
    g_text_top_count[0] = g_text_top_count[1] = 0;
    g_text_top_tpage_id = 15;
    for (i = 0; i < 16; i++) {
        g_text_cluts[i] = GetClut(0x3E0, i);
    }
    for (i = 0; i < 16; i++) {
        if (i == 8 || i == 15) {
            g_text_large_cluts[i] = GetClut(0x3E0, i == 8 ? 16 : 17);
        } else {
            g_text_large_cluts[i] = GetClut(0x3E0, i);
        }
    }
    p0 = g_text_buf[0].top;
    p1 = g_text_buf[1].top;
    for (i = 0; i < 128; i++, p0++, p1++) {
        SetSprt8(p0);
        SetSprt8(p1);
        SetShadeTex(p0, 1);
        SetShadeTex(p1, 1);
        p0->r0 = p0->g0 = p0->b0 = p1->r0 = p1->g0 = p1->b0 = 0x80;
    }
    SetDrawTPage(&g_text_top_tpage[0], 0, 1, g_text_top_tpage_id);
    SetDrawTPage(&g_text_top_tpage[1], 0, 1, g_text_top_tpage_id);
    p0 = g_text_buf[0].small;
    p1 = g_text_buf[1].small;
    for (i = 0; i < 768; i++, p0++, p1++) {
        SetSprt8(p0);
        SetSprt8(p1);
        SetShadeTex(p0, 1);
        SetShadeTex(p1, 1);
        p0->r0 = p0->g0 = p0->b0 = p1->r0 = p1->g0 = p1->b0 = 0x80;
    }
    SetDrawTPage(&g_text_tpage[0], 0, 1, g_text_top_tpage_id);
    SetDrawTPage(&g_text_tpage[1], 0, 1, g_text_top_tpage_id);
    s0 = g_text_buf[0].large;
    s1 = g_text_buf[1].large;
    for (i = 0; i < 512; i++, s0++, s1++) {
        SetSprt(s0);
        SetSprt(s1);
        SetShadeTex(s0, 1);
        SetShadeTex(s1, 1);
        s0->w = s0->h = s1->w = s1->h = 12;
        s0->r0 = s0->g0 = s0->b0 = s1->r0 = s1->g0 = s1->b0 = 0x80;
    }
    SetDrawTPage(&g_text_large_tpage[0], 0, 1, g_text_top_tpage_id);
    SetDrawTPage(&g_text_large_tpage[1], 0, 1, g_text_top_tpage_id);
}

void Text_PrintTop(s32 x, s32 y, u8 *str, s32 color) {
    s16 cx;
    s16 cy;
    u8 col;
    u8 code;
    SPRT_8 *sp;

    cx = x;
    cy = y;
    col = color;
    sp = &g_text_buf[g_db_index].top[g_text_top_count[g_db_index]];
    code = 0x75;
    {
        s16 sx = x;

        if (color & 0x80) {
            col = color & 0x7F;
            code = 0x77;
        }

        while (*str != 0) {
            if (*str == '\n') {
                cx = sx;
                cy += 8;
                str++;
            } else {
                if (*str != ' ') {
                    sp->x0 = cx;
                    sp->y0 = cy;
                    sp->u0 = ((u32)*str << 28) >> 25;
                    sp->v0 = (*str >> 4) * 8;
                    sp->code = code;
                    sp->clut = g_text_cluts[col];
                    sp++;
                    g_text_top_count[g_db_index]++;
                }
                str++;
                cx += 8;
            }
        }
    }
}

void Text_Print(s32 x, s32 y, u8 *str, s32 color) {
    s16 cx;
    s16 cy;
    s16 sx;
    u8 col;
    u8 code;
    SPRT_8 *sp;

    cx = x;
    cy = y;
    col = color;
    code = 0x75;
    sp = &g_text_buf[g_db_index].small[g_text_count[g_db_index]];
    sx = x;
    if (color & 0x80) {
        col = color & 0x7F;
        code = 0x77;
    }

    while (*str != 0) {
        if (*str == '\n') {
            cx = sx;
            cy += 8;
        } else {
            if (*str != ' ') {
                sp->x0 = cx;
                sp->y0 = cy;
                sp->u0 = ((u32)*str << 28) >> 25;
                sp->v0 = (*str >> 4) * 8;
                sp->code = code;
                sp->clut = g_text_cluts[col];
                g_text_count[g_db_index]++;
                sp++;
            }
            if (*str == ' ') {
                cx += 6;
            } else {
                cx += 8;
            }
        }
        str++;
    }
}

void Text_PrintLarge(s32 x, s32 y, u8 *str, s32 color) {
    s16 cx;
    s16 cy;
    s16 sx;
    u8 col;
    u8 code;
    SPRT *sp;

    cx = x;
    cy = y;
    col = color;
    code = 0x65;
    sp = &g_text_buf[g_db_index].large[g_text_large_count[g_db_index]];
    sx = x;
    if (color & 0x80) {
        col = color & 0x7F;
        code = 0x67;
    }

    while (*str != 0) {
        if (*str == '\n') {
            cx = sx;
            cy += 12;
            str++;
        } else {
            if (*str != ' ') {
                sp->x0 = cx;
                sp->y0 = cy;
                sp->u0 = ((*str - 0x20) & 0xF) * 12;
                sp->v0 = ((*str - 0x20) / 16) * 12 + 0x40;
                sp->code = code;
                sp->clut = g_text_large_cluts[col];
                sp++;
                g_text_large_count[g_db_index]++;
            }
            str++;
            cx += 9;
        }
    }
}

void Item_SpinField(PlayerTask *task) {
    PlayerState *p = task->player;
    PlayerState *other = p->other;
    s32 i;
    s32 acc;

    if (ItemTask_ShouldStop(task) != 0) {
        return;
    }

    switch (task->step) {
    case 0:
        Field_ClearItemBlocks(p);
        if (!(other->flags & 0x20) && p->active_item == 0 && Item_IsHelperActive(other) == 0) {
            p->active_item = 3;
            task->unk_02 = 323;
            task->unk_04 = 0;
            task->step++;
        }
        break;
    case 1:
        if (task->unk_02 == 0) {
            task->unk_02 = 50;
            task->step++;
            break;
        }
        if (task->unk_02 < 301) {
            acc = 0;
            for (i = task->unk_02; i != 0; i--) {
                acc += i << 14;
            }
            if (p->index != 0) {
                acc = -acc;
            }
            other->field_rot[1] = acc >> 16;
        }
        task->unk_02--;
        break;
    case 2:
        task->unk_02--;
        if (task->unk_02 == 0) {
            task->step++;
        }
        break;
    case 3:
        p->active_item = 0;
        for (i = 0; i < 3; i++) {
            other->field_pivot_rot[i] = 0;
            other->field_rot[i] = 0;
            other->field_pivot[i] = 0;
            other->field_offset[i] = 0;
        }
        ItemTask_End(task);
        break;
    }
}

void Item_XRay(PlayerTask *task) {
    PlayerState *p = task->player;
    PlayerState *other = p->other;
    s32 i;
    s32 j;

    if (ItemTask_ShouldStop(task) != 0) {
        return;
    }

    switch (task->step) {
    case 0:
        Field_ClearItemBlocks(p);
        if (!(other->flags & 0x20) && p->active_item == 0 && Item_IsHelperActive(other) == 0) {
            p->active_item = 0x10;
            other->flags |= 0x10000;
            task->unk_02 = 300;
            task->unk_04 = 0;
            task->step++;
        }
        break;
    case 1:
        if (--task->unk_02 > 0) {
            for (i = 1; i < 21; i++) {
                for (j = 1; j < 11; j++) {
                    if (other->field[i][j] & 0xF) {
                        if ((s16)(task->unk_04 % 60) / 2 == j / 2) {
                            other->field[i][j] &= ~0x200;
                        } else {
                            other->field[i][j] |= 0x200;
                        }
                    }
                }
            }
            if ((s16)(task->unk_04 % 60) == 0) {
                Sound_Play(0, 0x11, -1);
            }
            task->unk_04++;
        } else {
            task->step++;
        }
        break;
    case 2:
        for (i = 1; i < 21; i++) {
            for (j = 1; j < 11; j++) {
                if (other->field[i][j] & 0xF) {
                    other->field[i][j] &= ~0x200;
                }
            }
        }
        task->step++;
        break;
    case 3:
        p->active_item = 0;
        other->flags &= ~0x10000;
        ItemTask_End(task);
        break;
    }
}

void Item_Shotgun(PlayerTask *task) {
    PlayerState *p = task->player;
    PlayerState *other = p->other;
    FieldWork *w = &task->u.work;
    Object *obj;
    s16 i;
    s16 k;

    if (ItemTask_ShouldStop(task) != 0) {
        return;
    }

    switch (task->step) {
    case 0:
        Field_ClearItemBlocks(p);
        if (!(other->flags & 0x20) && p->active_item == 0 && Item_IsHelperActive(other) == 0) {
            p->active_item = 10;
            other->flags |= 0x2008;
            task->unk_02 = 0;
            task->unk_04 = 50;
            task->step++;
        }
        break;
    case 1:
        if (--task->unk_04 == 0) {
            w->num = 0;
            task->step++;
        }
        break;
    case 2:
        *(FieldCopy *)w = *(FieldCopy *)other->field;
        memset(w->list, 0, sizeof(w->list));
        for (i = 1; i < 21; i++) {
            do {
                SP_COL = (rand() & 0xF) + 1;
            } while (SP_COL > 10);
            if (other->field[i][SP_COL] != 0) {
                w->list[i] = SP_COL;
                w->num++;
            }
        }
        task->step++;
        break;
    case 3:
        for (i = 1; i < 21; i++) {
            if (w->list[i] != 0) {
                other->field[i][w->list[i]] = (task->unk_02 & 1) ? 3 : 7;
            }
        }
        if (++task->unk_02 >= 30) {
            *(FieldCopy *)other->field = w->save;
            task->unk_02 = 0;
            Sound_Play(0, 0x1C, -1);
            task->step++;
        }
        break;
    case 4:
        if (++task->unk_02 >= 21) {
            task->unk_02 = 50;
            task->step++;
            other->field_offset[1] = 0;
            break;
        }
        other->field_offset[1] = (task->unk_02 & 2) ? 3 : -3;
        k = w->list[task->unk_02];
        if (k != 0) {
            obj = Object_Alloc();
            if (obj != NULL) {
                obj->active = 1;
                obj->type = 0;
                obj->arg = 0;
                obj->unk_08 = task->unk_02;
                obj->unk_0A = k;
                obj->unk_0C = other->field[task->unk_02][k];
                obj->owner = other;
            }
            other->field[task->unk_02][k] = 0;
            if (task->unk_04 == 0) {
                task->unk_04++;
            }
        }
        if (task->unk_04 != 0) {
            if (++task->unk_04 >= 6) {
                task->unk_04 = 0;
            }
        }
        break;
    case 5:
        if (--task->unk_02 == 0) {
            task->step++;
        }
        break;
    case 6:
        other->flags &= ~8;
        other->flags &= ~0x2000;
        p->active_item = 0;
        ItemTask_End(task);
        break;
    }
}
