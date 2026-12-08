#include "game.h"

typedef struct {
    u8 active;
    u8 type;
    s16 timer;
    s16 unk_04;
    u8 pad_06[2];
    u8 step;
    u8 pad_09[0x403];
    PlayerState *player;
} PlayerTask;

void func_80019FD0(PlayerState *p);
s32 func_80049E64(PlayerTask *task);
s32 func_80049EE4(PlayerState *p);
void func_8004EDBC(PlayerTask *task);

void func_8004AFC8(PlayerTask *task) {
    PlayerState *p = task->player;
    PlayerState *other = p->other;
    s32 i;
    s32 acc;

    if (func_80049E64(task) != 0) {
        return;
    }

    switch (task->step) {
    case 0:
        func_80019FD0(p);
        if (!(other->flags & 0x20) && p->unk_AB == 0 && func_80049EE4(other) == 0) {
            p->unk_AB = 3;
            task->timer = 323;
            task->unk_04 = 0;
            task->step++;
        }
        break;
    case 1:
        if (task->timer == 0) {
            task->timer = 50;
            task->step++;
            break;
        }
        if (task->timer < 301) {
            acc = 0;
            for (i = task->timer; i != 0; i--) {
                acc += i << 14;
            }
            if (p->unk_34 != 0) {
                acc = -acc;
            }
            other->unk_78[1] = acc >> 16;
        }
        task->timer--;
        break;
    case 2:
        task->timer--;
        if (task->timer == 0) {
            task->step++;
        }
        break;
    case 3:
        p->unk_AB = 0;
        for (i = 0; i < 3; i++) {
            other->unk_88[i] = 0;
            other->unk_78[i] = 0;
            other->unk_90[i] = 0;
            other->unk_80[i] = 0;
        }
        func_8004EDBC(task);
        break;
    }
}
