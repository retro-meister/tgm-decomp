#include "game.h"

typedef struct {
    u8 active;
    u8 type;
    s16 count;
    s16 timer;
    s16 wait;
    u8 step;
    u8 pad_09[3];
    TaskWork work;
    PlayerState *player;
} PlayerTask;

TASK_LAYOUT(PlayerTask, player);

void Field_ClearItemBlocks(PlayerState *p);
s32 ItemTask_ShouldStop(PlayerTask *task);
void ItemTask_End(PlayerTask *task);

void Item_Transform(PlayerTask *task) {
    PlayerState *p = task->player;
    PlayerState *other = p->other;
    Object *obj;
    s32 k;

    if (ItemTask_ShouldStop(task) != 0) {
        return;
    }

    switch (task->step) {
    case 0:
        Field_ClearItemBlocks(p);
        if (!(other->flags & 0x20) && p->active_item == 0 && Item_IsHelperActive(other) == 0) {
            p->active_item = 14;
            other->flags |= 0x2008;
            obj = Object_Alloc();
            if (obj != NULL) {
                obj->active = 1;
                obj->type = 2;
                obj->arg = other->index;
                obj->u.timed.timer = 45;
            }
            task->wait = 50;
            task->step++;
        }
        break;
    case 1:
        task->wait--;
        if (task->wait == 0) {
            other->next_piece = (other->next_piece & 0xFF0F) | 0x40;
            k = (other->piece & 0xF) - 2;
            other->transform_piece = rand() % 6;
            if (other->transform_piece == k) {
                k = 6;
            }
            other->transform_piece = k + 2;
            task->count = 1;
            other->flags &= ~8;
            task->step++;
        }
        break;
    case 2:
        if (task->count == 3 && (other->next_piece & 0xF0) != 0x40) {
            task->step++;
        }
        k = (other->piece & 0xF) - 2;
        other->transform_piece = rand() % 6;
        if (other->transform_piece == k) {
            other->transform_piece = 6;
        }
        other->transform_piece += 2;
        if (task->count < 3 && (other->next_piece & 0xF0) != 0x40) {
            task->count++;
            other->next_piece = (other->next_piece & 0xFF0F) | 0x40;
        }
        break;
    case 3:
        if (other->phase == 100) {
            task->step++;
        } else {
            k = (other->piece & 0xF) - 2;
            other->transform_piece = rand() % 6;
            if (other->transform_piece == k) {
                other->transform_piece = 6;
            }
            other->transform_piece += 2;
        }
        break;
    case 4:
        other->flags &= ~0x2000;
        other->flags |= 0x4000000;
        p->active_item = 0;
        ItemTask_End(task);
        break;
    }
}
