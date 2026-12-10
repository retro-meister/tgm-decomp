#include "game.h"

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
void Field_ClearItemBlocks(PlayerState *p);
s32 Field_Collapse(PlayerState *p);
s32 ItemTask_ShouldStop(PlayerTask *task);
s32 Item_IsAttackActive(PlayerState *p);
void ItemTask_End(PlayerTask *task);

u8 g_view_attack_items[] = {
    3, 0x10, 0x12, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x64, 0, 0x8C, 0, 0x32, 0, 0x50, 0, 0xA0,
    0, 0x8C, 0, 0x32, 0, 0x50, 0,
};

s32 Item_IsViewAttackActive(PlayerState *p) {
    s32 i;

    for (i = 0; i < 3; i++) {
        if (g_view_attack_items[i] == p->active_item) {
            return 1;
        }
    }
    return 0;
}

void Item_MovFieldRight(PlayerTask *task) {
    PlayerState *p = task->player;
    PlayerState *other = p->other;
    s32 i;
    s32 col;
    s32 k;
    s32 loop;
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
                p->active_item = 6;
                p->flags |= 0x2000;
                if (*hit == 0) {
                    p->flags |= 8;
                    task->step += 2;
                } else {
                    task->step++;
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
        task->timer[0] = 0;
        task->step++;
        p->flags &= ~0x2000000;
        break;
    case 4:
        p->field_offset[0] -= 4;
        if (p->field_offset[0] < -48) {
            task->timer[0] = 10;
            task->step++;
        }
        break;
    case 6:
        p->field_offset[0] += 32;
        if (p->field_offset[0] >= 16) {
            task->step++;
        }
        break;
    case 7:
        for (i = 1; i < 22; i++) {
            for (col = 11; col > 0; col--) {
                if (p->field[i][col] == 0) {
                    k = col - 1;
                    loop = 1;
                    while (loop) {
                        if (k <= 0) {
                            col = 1;
                            loop = 0;
                            break;
                        }
                        if (p->field[i][k] != 0) {
                            p->field[i][col] = p->field[i][k];
                            p->field[i][k] = 0;
                            loop = 0;
                            break;
                        }
                        k--;
                    }
                }
            }
        }
        Sound_Play(0, 3, -1);
        task->step++;
        break;
    case 8:
        p->field_offset[0] -= 2;
        if (p->field_offset[0] <= 0) {
            p->field_offset[0] = 0;
            task->timer[0] = 20;
            task->step++;
        }
        break;
    case 9:
        if (--task->timer[0] <= 0) {
            if (Field_Collapse(p)) {
                Sound_Play(0, 3, -1);
            }
            task->timer[0] = 50;
            task->step++;
        }
        break;
    case 5:
    case 10:
        if (--task->timer[0] == 0) {
            task->step++;
        }
        break;
    case 11:
        p->active_item = 0;
        *hit = 0;
        for (i = 0; i < 3; i++) {
            task->timer[i] = p->field_offset[i] = p->field_pivot[i] = p->field_rot[i] = p->field_pivot_rot[i] = 0;
        }
        p->flags &= ~8;
        ItemTask_End(task);
        break;
    }
}

void Item_MovFieldLeft(PlayerTask *task) {
    PlayerState *p = task->player;
    PlayerState *other = p->other;
    s32 i;
    s32 col;
    s32 k;
    s32 loop;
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
                p->active_item = 7;
                p->flags |= 0x2000;
                if (*hit == 0) {
                    p->flags |= 8;
                    task->step += 2;
                } else {
                    task->step++;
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
        task->timer[0] = 0;
        task->step++;
        p->flags &= ~0x2000000;
        break;
    case 4:
        p->field_offset[0] += 4;
        if (p->field_offset[0] > 48) {
            task->timer[0] = 10;
            task->step++;
        }
        break;
    case 6:
        p->field_offset[0] -= 32;
        if (p->field_offset[0] < -15) {
            task->step++;
        }
        break;
    case 7:
        for (i = 1; i < 22; i++) {
            for (col = 1; col < 11; col++) {
                if (p->field[i][col] == 0) {
                    k = col + 1;
                    loop = 1;
                    while (loop) {
                        if (k >= 11) {
                            col = 12;
                            loop = 0;
                            break;
                        }
                        if (p->field[i][k] != 0) {
                            p->field[i][col] = p->field[i][k];
                            p->field[i][k] = 0;
                            loop = 0;
                            break;
                        }
                        k++;
                    }
                }
            }
        }
        Sound_Play(0, 3, -1);
        task->step++;
        break;
    case 8:
        p->field_offset[0] += 2;
        if (p->field_offset[0] >= 0) {
            p->field_offset[0] = 0;
            task->timer[0] = 20;
            task->step++;
        }
        break;
    case 9:
        if (--task->timer[0] <= 0) {
            if (Field_Collapse(p)) {
                Sound_Play(0, 3, -1);
            }
            task->timer[0] = 50;
            task->step++;
        }
        break;
    case 5:
    case 10:
        if (--task->timer[0] == 0) {
            task->step++;
        }
        break;
    case 11:
        p->active_item = 0;
        *hit = 0;
        for (i = 0; i < 3; i++) {
            task->timer[i] = p->field_offset[i] = p->field_pivot[i] = p->field_rot[i] = p->field_pivot_rot[i] = 0;
        }
        p->flags &= ~8;
        ItemTask_End(task);
        break;
    }
}
