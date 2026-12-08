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
void func_8003F028(s32 arg0, s32 arg1, s32 arg2);

void func_80049680(PlayerTask *task) {
    PlayerState *p = task->player;
    PlayerState *other = p->other;
    s32 i;
    s32 j;
    s32 found;
    s16 v;

    if (func_80049E64(task) != 0) {
        return;
    }

    switch (task->step) {
    case 0:
        func_80019FD0(p);
        if (!(other->flags & 0x20) && p->unk_AB == 0 && func_80049EE4(other) == 0) {
            p->unk_AB = 2;
            other->flags |= 0x2008;
            task->count = 50;
            task->step++;
        }
        break;
    case 1:
        task->count--;
        if (task->count == 0) {
            task->step++;
        }
        break;
    case 2:
        task->count = 0;
        for (i = 1; i < 21; i++) {
            for (j = 1; j < 11; j++) {
                if (other->field[i][j] & 0xF) {
                    task->count = i;
                }
            }
        }
        if (task->count <= 0) {
            other->flags &= ~8;
            p->unk_AB = 0;
            func_8004EDBC(task);
        } else {
            task->timer = 1;
            task->wait = 4;
            func_8003F028(0, 5, -1);
            task->step++;
        }
        break;
    case 3:
        if (task->timer > task->count) {
            task->timer = 1;
            task->wait = 4;
            func_8003F028(0, 5, -1);
            task->step++;
            break;
        }
        if (task->wait == 4) {
            for (j = 1; j < 11; j++) {
                v = other->field[task->timer][j];
                if (!(v & 0x100) && (v & 0xF)) {
                    other->field[task->timer][j] = 1;
                }
            }
        }
        for (j = 1; j < 11; j++) {
            other->field[21][j] = 0;
        }
        if (--task->wait == 0) {
            task->wait = 4;
            task->timer++;
            func_8003F028(0, 5, -1);
        }
        break;
    case 4:
        if (task->timer > task->count) {
            task->timer = 1;
            task->wait = 4;
            func_8003F028(0, 5, -1);
            task->step++;
            break;
        }
        if (task->wait == 4) {
            found = 0;
            for (j = 1; j < 11; j++) {
                if (other->field[task->timer][j] & 0xF) {
                    found = 1;
                    break;
                }
            }
            if (found) {
                for (j = 1; j < 11; j++) {
                    v = other->field[task->timer][j];
                    if (!(v & 0x100)) {
                        if (v & 0xF) {
                            other->field[task->timer][j] = 0;
                        } else {
                            other->field[task->timer][j] = 1;
                        }
                    }
                }
            }
        }
        if (--task->wait == 0) {
            task->wait = 4;
            task->timer++;
            func_8003F028(0, 5, -1);
        }
        break;
    case 5:
        if (task->timer > task->count) {
            task->timer = 1;
            task->wait = 4;
            task->step++;
            func_8003F028(0, 5, -1);
            break;
        }
        if (task->wait == 4) {
            for (j = 1; j < 11; j++) {
                if ((other->field[task->timer][j] & 0xF) == 1) {
                    other->field[task->timer][j] = task->timer % 7 + 2;
                }
            }
        }
        if (--task->wait == 0) {
            task->wait = 4;
            task->timer++;
            func_8003F028(0, 5, -1);
        }
        break;
    case 6:
        task->count = 0;
        for (i = 1; i < 21; i++) {
            for (j = 1; j < 11; j++) {
                if (!(other->field[i][j] & 0xF)) {
                    break;
                }
            }
            if (j >= 11) {
                task->count = 1;
                break;
            }
        }
        task->timer = 50;
        task->step++;
        break;
    case 7:
        task->timer--;
        if (task->timer == 0) {
            task->step++;
        }
        break;
    case 8:
        other->flags &= ~8;
        other->flags &= ~0x2000;
        if (task->count != 0) {
            other->unk_25 = 30;
        }
        task->step++;
        p->unk_AB = 0;
        func_8004EDBC(task);
        break;
    }
}
