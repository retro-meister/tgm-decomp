#include "game.h"

typedef struct {
    u8 active;
    u8 type;
    s16 timer;
    u8 pad_04[4];
    u8 step;
    u8 pad_09[3];
    TaskWork work;
    PlayerState *player;
} PlayerTask;

TASK_LAYOUT(PlayerTask, player);

void Field_ClearItemBlocks(PlayerState *p);
s32 ItemTask_ShouldStop(PlayerTask *task);
void ItemTask_End(PlayerTask *task);

void Item_DeathBlock(PlayerTask *task) {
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
            p->active_item = 1;
            obj = Object_Alloc();
            if (obj != NULL) {
                obj->active = 1;
                obj->type = 4;
                obj->arg = other->index;
                obj->u.burst.timer = 65;
            }
            other->flags |= 0x2008;
            task->timer = 60;
            task->step++;
        }
        break;
    case 1:
        task->timer--;
        if (task->timer == 0) {
            other->next_piece = (other->next_piece & 0xFF0F) | 0x50;
            task->step++;
        }
        break;
    case 2:
        other->flags |= 0x04000000;
        task->timer = 50;
        task->step++;
        break;
    case 3:
        task->timer--;
        if (task->timer == 0) {
            task->step++;
        }
        break;
    case 4:
        other->flags &= ~0x2000;
        other->flags &= ~8;
        p->active_item = 0;
        ItemTask_End(task);
        break;
    }
}
