#include "game.h"

typedef struct {
    u8 active;
    u8 type;
    s16 timer[3];
    u8 step;
    u8 pad_09[3];
    s16 hit;
    u8 pad_0E[0x3FE];
    PlayerState *player;
} PlayerTask;

void func_80019FD0(PlayerState *p);
s32 func_80049D54(PlayerState *p);
s32 func_80049E64(PlayerTask *task);
s32 func_80049F24(PlayerState *p);
s32 func_80049FD8(PlayerState *p);
void func_8004EDBC(PlayerTask *task);

void func_80043FA8(PlayerTask *task) {
    PlayerState *p = task->player;
    PlayerState *other = p->other;
    s32 i;
    s32 j;
    s32 k;
    s32 n;
    s32 hole;
    s16 *hit = &task->hit;

    if (func_80049E64(task) != 0) {
        return;
    }

    switch (task->step) {
    case 0:
        *hit = 0;
        task->step++;
        break;
    case 1:
        func_80019FD0(p);
        if (!(p->flags & 0x20) && p->unk_AB == 0) {
            if (func_80049FD8(other)) {
                *hit = 1;
            }
            if (func_80049F24(other)) {
                p->flags |= 0x2000000;
            } else {
                p->unk_AB = 15;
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
        if (p->unk_25 == 100) {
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
        p->unk_80[1] += 8;
        if (--task->timer[1] == 0) {
            task->timer[1] = 2;
            task->step++;
        }
        break;
    case 6:
        p->unk_80[1] -= 16;
        if (--task->timer[1] == 0) {
            func_8003F028(0, 3, -1);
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
            p->unk_80[1] = 0;
            task->timer[1] = 16;
            task->step++;
        }
        break;
    case 9:
        if (task->timer[1] == 3) {
            func_80049D54(p);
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
            hole = func_80055F1C() % 10 + 1;
            for (j = i; j != 0; j--) {
                for (k = 1; k < 11; k++) {
                    if (other->unk_AA + n < 8) {
                        if (k == hole) {
                            other->unk_2CC[other->unk_AA + n][k] = 0;
                        } else {
                            other->unk_2CC[other->unk_AA + n][k] = p->field[j][k];
                        }
                    }
                    p->field[j][k] = 0;
                }
                n++;
            }
            if (other->unk_AA + n > 8) {
                n = 8 - other->unk_AA;
            }
            if (n >= 2) {
                other->unk_AA += n;
                func_8003F028(0, 6, -1);
            }
            if (i != 0) {
                func_8003F028(0, 3, -1);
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
            p->unk_AB = 0;
            for (i = 0; i < 3; i++) {
                p->unk_80[i] = p->unk_90[i] = p->unk_78[i] = p->unk_88[i] = 0;
            }
            p->flags &= ~8;
            func_8004EDBC(task);
        }
        break;
    }
}
