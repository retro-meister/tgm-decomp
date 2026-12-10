#include "game.h"

typedef struct {
    u8 active;
    u8 type;
    s16 timer;
    s16 count;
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

void Item_RollRoll(PlayerTask *task) {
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
            p->active_item = 13;
            other->flags |= 0x2008;
            obj = Object_Alloc();
            if (obj != NULL) {
                obj->active = 1;
                obj->type = 5;
                obj->arg = other->index;
                obj->u.timed.timer = 55;
            }
            task->wait = 60;
            task->step++;
        }
        break;
    case 1:
        task->wait--;
        if (task->wait == 0) {
            other->next_piece = (other->next_piece & 0xFF0F) | 0x10;
            other->flags &= ~8;
            task->timer = 0;
            task->count = 1;
            task->step++;
        }
        break;
    case 2:
        task->timer++;
        if (task->count == 3 && (other->next_piece & 0xF0) != 0x10) {
            task->step++;
        }
        if ((s16)(task->timer % 30) == 0) {
            other->flags |= 0x100;
            task->timer = 0;
        }
        if (task->count < 3 && (other->next_piece & 0xF0) != 0x10) {
            task->count++;
            task->timer = 1;
            other->next_piece = (other->next_piece & 0xFF0F) | 0x10;
        }
        break;
    case 3:
        if (other->phase == 100) {
            task->step++;
        } else if ((s16)(++task->timer % 30) == 0) {
            other->flags |= 0x100;
            task->timer = 0;
        }
        break;
    case 4:
        other->flags &= ~0x100;
        other->flags &= ~0x2000;
        other->flags |= 0x4000000;
        p->active_item = 0;
        ItemTask_End(task);
        break;
    }
}
