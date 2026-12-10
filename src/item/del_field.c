#include "game.h"
#include "gtemac.h"

typedef struct {
    POLY_F4 f4[2][2];
    s16 lines;
    s16 pad_62;
    s16 hit;
} DelFieldDownWork;

typedef struct {
    u8 active;
    u8 type;
    s16 timer[3];
    u8 step;
    u8 pad_09[3];
    union {
        DelFieldDownWork w;
        TaskWork pad;
    } u;
    PlayerState *player;
} DelFieldDownTask;

TASK_LAYOUT(DelFieldDownTask, player);
void Field_ClearItemBlocks(PlayerState *p);
s32 ItemTask_ShouldStop(DelFieldDownTask *);
s32 Item_IsAttackActive(PlayerState *p);
s32 Item_IsViewAttackActive(PlayerState *p);
void ItemTask_End(DelFieldDownTask *);
typedef struct {
    u8 active;
    u8 type;
    s16 timer[3];
    u8 step;
    u8 pad_09[3];
    union {
        s16 hit;
        TaskWork pad;
    } u;
    PlayerState *player;
} PlayerTask;

TASK_LAYOUT(PlayerTask, player);
s32 Field_Collapse(PlayerState *p);

void Item_DelFieldDown(DelFieldDownTask *task) {
    PlayerState *p = task->player;
    PlayerState *other = p->other;
    DelFieldDownWork *w = &task->u.w;
    s32 i;
    s32 j;
    s32 z0;
    s32 z1;
    POLY_F4 *pa;
    POLY_F4 *pb;

    if (ItemTask_ShouldStop(task) != 0) {
        return;
    }

    switch (task->step) {
    case 0:
        w->hit = 0;
        task->step++;
        break;
    case 1:
        Field_ClearItemBlocks(p);
        if (!(p->flags & 0x20) && p->active_item == 0) {
            if (Item_IsViewAttackActive(other)) {
                w->hit = 1;
            }
            if (Item_IsAttackActive(other)) {
                p->flags |= 0x2000000;
            } else {
                p->active_item = 5;
                p->flags |= 0x2000;
                if (w->hit != 0) {
                    task->step++;
                } else {
                    p->flags |= 8;
                    task->step += 2;
                }
            }
        }
        break;
    case 2:
        if (p->phase == 100) {
            p->flags |= 8;
            task->step++;
        }
        break;
    case 3:
        p->flags &= ~0x2000000;
        w->lines = 0;
        for (i = 1; i < 21; i++) {
            for (j = 1; j < 11; j++) {
                if (p->field[i][j] & 0xF) {
                    w->lines = i;
                }
            }
        }
        w->lines -= w->lines / 2;
        for (j = 1; j < 11; j++) {
            p->field[21][j] = 0;
        }
        if (w->lines <= 0) {
            task->step = 7;
            break;
        }
        for (i = 0; i < 4; i++) {
            SetLineF3(&w->f4[0][i]);
            if (i & 1) {
                setRGB0(&w->f4[0][i], 250, 250, 250);
            } else {
                setRGB0(&w->f4[0][i], 0, 0, 250);
            }
        }
        p->flags |= 8;
        task->timer[0] = 60;
        task->timer[1] = 1;
        task->step++;
        break;
    case 4:
        if (task->timer[0] < -19) {
            task->timer[0] = 0;
            task->step++;
            break;
        }
        SetRotMatrix(&p->mat);
        SetTransMatrix(&p->mat);
        g_scratch_svec->vz = 5;
        g_scratch_svec->vy = 14;
        g_scratch_svec->vx = -70;
        j = g_db_index;
        gte_ldv0(g_scratch_svec);
        gte_rtps();
        pa = &w->f4[0][j];
        gte_stsxy(&pa->x0);
        pb = &w->f4[1][j];
        gte_stsxy(&pb->x2);
        gte_stszotz(&z0);
        g_scratch_svec->vx = 70;
        gte_ldv0(g_scratch_svec);
        gte_rtps();
        gte_stsxy(&pa->x1);
        g_scratch_svec->vy += w->lines * 14;
        gte_ldv0(g_scratch_svec);
        gte_rtps();
        gte_stsxy(&pa->x2);
        gte_stsxy(&pb->x0);
        gte_stszotz(&z1);
        g_scratch_svec->vx = -70;
        gte_ldv0(g_scratch_svec);
        gte_rtps();
        gte_stsxy(&pb->x1);
        z1 = (z1 + z0) / 2;
        AddPrim(&g_db->ot[z1 / 4], pa);
        AddPrim(&g_db->ot[z1 / 4], pb);
        if (task->timer[0] < 40 && (task->timer[0] & 1)) {
            if (task->timer[1] == 1) {
                Sound_Play(0, 16, -1);
            }
            z0 = task->timer[1];
            for (j = 1; j <= w->lines; j++) {
                if (z0 > 0 && z0 < 11 && (p->field[j][z0] & 0xF)) {
                    p->field[j][z0] = (p->field[j][z0] & ~0xF0) | 0x10;
                }
                if (z0 - 3 > 0 && z0 - 3 < 11 && (p->field[j][z0 - 3] & 0xF)) {
                    p->field[j][z0 - 3] = 0;
                }
                if (j & 1) {
                    z0--;
                }
            }
            task->timer[1]++;
        }
        task->timer[0]--;
        break;
    case 5:
        for (i = w->lines; i != 0; i--) {
            for (j = 1; j < 11; j++) {
                p->field[i][j] = 0;
            }
        }
        Sound_Play(0, 3, -1);
        for (i = 1; i < 21 - w->lines; i++) {
            for (j = 1; j < 11; j++) {
                p->field[i][j] = p->field[i + w->lines][j];
            }
        }
        for (i = 21 - w->lines; i < 21; i++) {
            for (j = 1; j < 11; j++) {
                p->field[i][j] = 0;
            }
        }
        task->timer[0] = 50;
        task->step++;
        break;
    case 6:
        if (--task->timer[0] == 0) {
            task->step++;
        }
        break;
    case 7:
        p->flags &= ~8;
        w->hit = 0;
        p->active_item = 0;
        ItemTask_End(task);
        break;
    }
}

void Item_FreeFall(PlayerTask *task) {
    PlayerState *p = task->player;
    PlayerState *other = p->other;
    s32 i;
    s32 j;
    s32 k;
    s32 n;
    s32 hole;
    s16 *hit = &task->u.hit;

    if (ItemTask_ShouldStop(task) != 0) {
        return;
    }

    switch (task->step) {
    case 0:
        *hit = 0;
        task->step++;
        break;
    case 1:
        Field_ClearItemBlocks(p);
        if (!(p->flags & 0x20) && p->active_item == 0) {
            if (Item_IsViewAttackActive(other)) {
                *hit = 1;
            }
            if (Item_IsAttackActive(other)) {
                p->flags |= 0x2000000;
            } else {
                p->active_item = 15;
                p->flags |= 0x2000;
                if (*hit != 0) {
                    task->step++;
                } else {
                    p->flags |= 8;
                    task->step += 2;
                }
            }
        }
        break;
    case 2:
        if (p->phase == 100) {
            p->flags |= 8;
            task->step++;
        }
        break;
    case 3:
        task->timer[0] = 30;
        task->step++;
        p->flags &= ~0x2000000;
        for (j = 1; j < 11; j++) {
            p->field[21][j] = 0;
        }
        break;
    case 4:
        if (--task->timer[0] == 0) {
            task->timer[1] = 4;
            task->step++;
        }
        break;
    case 5:
        p->field_offset[1] += 8;
        if (--task->timer[1] == 0) {
            task->timer[1] = 2;
            task->step++;
        }
        break;
    case 6:
        p->field_offset[1] -= 16;
        if (--task->timer[1] == 0) {
            Sound_Play(0, 3, -1);
            task->timer[1] = 12;
            task->step++;
        }
        break;
    case 7:
        if (--task->timer[1] == 0) {
            k = 0;
            for (j = 1; j < 11; j++) {
                for (i = 21; i > 0; i--) {
                    if (p->field[i][j] & 0xF) {
                        break;
                    }
                }
                if (i >= 2) {
                    for (; i != 0; i--) {
                        if (!(p->field[i][j] & 0xF)) {
                            for (; i < 22; i++) {
                                p->field[i][j] = p->field[i + 1][j];
                                p->field[i + 1][j] = 0;
                            }
                            k = 1;
                            break;
                        }
                    }
                }
            }
            if (k == 0) {
                task->timer[1] = 8;
                task->step++;
            } else {
                task->timer[1] = 4;
                task->step -= 2;
            }
        }
        break;
    case 8:
        if (--task->timer[1] == 0) {
            p->field_offset[1] = 0;
            task->timer[1] = 16;
            task->step++;
        }
        break;
    case 9:
        if (task->timer[1] == 3) {
            Field_Collapse(p);
            for (i = 1; i < 21; i++) {
                for (j = 1; j < 11; j++) {
                    if (!(p->field[i][j] & 0xF)) {
                        break;
                    }
                }
                if (j < 11) {
                    break;
                }
            }
            i--;
            n = 0;
            hole = rand() % 10 + 1;
            for (j = i; j != 0; j--) {
                for (k = 1; k < 11; k++) {
                    if (other->garbage_count + n < 8) {
                        if (k == hole) {
                            other->garbage[other->garbage_count + n][k] = 0;
                        } else {
                            other->garbage[other->garbage_count + n][k] = p->field[j][k];
                        }
                    }
                    p->field[j][k] = 0;
                }
                n++;
            }
            if (other->garbage_count + n > 8) {
                n = 8 - other->garbage_count;
            }
            if (n >= 2) {
                other->garbage_count += n;
                Sound_Play(0, 6, -1);
            }
            if (i != 0) {
                Sound_Play(0, 3, -1);
                for (j = 1; j < 21 - i; j++) {
                    for (k = 1; k < 11; k++) {
                        p->field[j][k] = p->field[j + i][k];
                    }
                }
                for (j = 21 - i; j < 21; j++) {
                    for (k = 1; k < 11; k++) {
                        p->field[j][k] = 0;
                    }
                }
            }
        }
        if (--task->timer[1] == 0) {
            task->timer[1] = 50;
            task->step++;
        }
        break;
    case 10:
        if (--task->timer[1] == 0) {
            *hit = 0;
            p->active_item = 0;
            for (i = 0; i < 3; i++) {
                p->field_offset[i] = p->field_pivot[i] = p->field_rot[i] = p->field_pivot_rot[i] = 0;
            }
            p->flags &= ~8;
            ItemTask_End(task);
        }
        break;
    }
}
