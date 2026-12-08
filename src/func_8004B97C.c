#include "game.h"

typedef struct {
    u8 active;
    u8 type;
    s16 count;
    s16 timer;
    s16 wait;
    u8 step;
    u8 pad_09[0x403];
    PlayerState *player;
} PlayerTask;

void func_80019FD0(PlayerState *p);
s32 func_80049E64(PlayerTask *task);
s32 func_80049EE4(PlayerState *p);
void func_8004EDBC(PlayerTask *task);
s32 func_80055F1C(void);

void func_8004B97C(PlayerTask *task) {
    PlayerState *p = task->player;
    PlayerState *other = p->other;
    Object *obj;
    s32 k;

    if (func_80049E64(task) != 0) {
        return;
    }

    switch (task->step) {
    case 0:
        func_80019FD0(p);
        if (!(other->flags & 0x20) && p->unk_AB == 0 && func_80049EE4(other) == 0) {
            p->unk_AB = 14;
            other->flags |= 0x2008;
            obj = func_8004FDF4();
            if (obj != NULL) {
                obj->active = 1;
                obj->type = 2;
                obj->arg = other->unk_34;
                obj->unk_08 = 45;
            }
            task->wait = 50;
            task->step++;
        }
        break;
    case 1:
        task->wait--;
        if (task->wait == 0) {
            other->unk_9A = (other->unk_9A & 0xFF0F) | 0x40;
            k = (other->unk_9C & 0xF) - 2;
            other->unk_AC = func_80055F1C() % 6;
            if (other->unk_AC == k) {
                k = 6;
            }
            other->unk_AC = k + 2;
            task->count = 1;
            other->flags &= ~8;
            task->step++;
        }
        break;
    case 2:
        if (task->count == 3 && (other->unk_9A & 0xF0) != 0x40) {
            task->step++;
        }
        k = (other->unk_9C & 0xF) - 2;
        other->unk_AC = func_80055F1C() % 6;
        if (other->unk_AC == k) {
            other->unk_AC = 6;
        }
        other->unk_AC += 2;
        if (task->count < 3 && (other->unk_9A & 0xF0) != 0x40) {
            task->count++;
            other->unk_9A = (other->unk_9A & 0xFF0F) | 0x40;
        }
        break;
    case 3:
        if (other->unk_25 == 100) {
            task->step++;
        } else {
            k = (other->unk_9C & 0xF) - 2;
            other->unk_AC = func_80055F1C() % 6;
            if (other->unk_AC == k) {
                other->unk_AC = 6;
            }
            other->unk_AC += 2;
        }
        break;
    case 4:
        other->flags &= ~0x2000;
        other->flags |= 0x4000000;
        p->unk_AB = 0;
        func_8004EDBC(task);
        break;
    }
}
