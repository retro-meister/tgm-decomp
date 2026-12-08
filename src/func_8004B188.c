#include "game.h"

typedef struct {
    u8 active;
    u8 type;
    s16 timer;
    s16 count;
    u8 pad_06[2];
    u8 step;
    u8 pad_09[0x403];
    PlayerState *player;
} PlayerTask;

void func_80019FD0(PlayerState *p);
s32 func_80049E64(PlayerTask *task);
s32 func_80049EE4(PlayerState *p);
void func_8004EDBC(PlayerTask *task);

void func_8004B188(PlayerTask *task) {
    PlayerState *p = task->player;
    PlayerState *other = p->other;
    s32 i;
    s32 j;

    if (func_80049E64(task) != 0) {
        return;
    }

    switch (task->step) {
    case 0:
        func_80019FD0(p);
        if (!(other->flags & 0x20) && p->unk_AB == 0 && func_80049EE4(other) == 0) {
            p->unk_AB = 0x10;
            other->flags |= 0x10000;
            task->timer = 300;
            task->count = 0;
            task->step++;
        }
        break;
    case 1:
        if (--task->timer > 0) {
            for (i = 1; i < 21; i++) {
                for (j = 1; j < 11; j++) {
                    if (other->field[i][j] & 0xF) {
                        if ((s16)(task->count % 60) / 2 == j / 2) {
                            other->field[i][j] &= ~0x200;
                        } else {
                            other->field[i][j] |= 0x200;
                        }
                    }
                }
            }
            if ((s16)(task->count % 60) == 0) {
                func_8003F028(0, 0x11, -1);
            }
            task->count++;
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
        p->unk_AB = 0;
        other->flags &= ~0x10000;
        func_8004EDBC(task);
        break;
    }
}
