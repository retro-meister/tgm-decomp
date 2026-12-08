#include "game.h"

typedef struct {
    s16 cell[22][12];
} Field;

typedef struct {
    s16 count;
    Field field;
} SavedField;

typedef struct {
    u8 active;
    u8 type;
    s16 wait;
    s16 timer;
    u8 pad_06[2];
    u8 step;
    u8 pad_09[3];
    SavedField saved;
    u8 pad_21E[0x1EE];
    PlayerState *player;
} PlayerTask;

void func_80019FD0(PlayerState *p);
s32 func_80049E64(PlayerTask *task);
s32 func_80049EE4(PlayerState *p);
void func_8004EDBC(PlayerTask *task);
void func_80055EEC(void *dst, s32 val, s32 len);

void func_800471BC(PlayerTask *task) {
    PlayerState *p = task->player;
    PlayerState *other = p->other;
    SavedField *s = &task->saved;
    s32 i;
    s32 j;

    if (func_80049E64(task) != 0) {
        return;
    }

    switch (task->step) {
    case 0:
        func_80019FD0(p);
        if (!(other->flags & 0x20) && p->unk_AB == 0 && func_80049EE4(other) == 0) {
            p->unk_AB = 9;
            other->flags |= 0x2008;
            task->wait = 50;
            task->step++;
        }
        break;
    case 2:
        task->wait = 0;
        s->count = 0;
        s->field = *(Field *)other->field;
        for (i = 1; i < 21; i++) {
            for (j = 1; j < 11; j++) {
                s->field.cell[i][j] = other->field[i][j];
                if (other->field[i][j] & 0xF) {
                    s->count = i;
                }
            }
        }
        other->unk_88[2] = 0;
        task->step++;
        break;
    case 3:
        if ((p->flags & 0x10000000) || (other->flags & 0x10000000)) {
            other->unk_90[1] = -0x9A;
            other->unk_80[1] = 0x9A;
            other->unk_88[2] += 0x40;
            if (other->unk_88[2] >= 0x800) {
                task->timer = 20;
                task->step++;
            }
        } else {
            other->unk_90[1] = 0x9A;
            other->unk_80[1] = -0x9A;
            other->unk_88[2] -= 0x40;
            if (other->unk_88[2] <= -0x800) {
                task->timer = 20;
                task->step++;
            }
        }
        break;
    case 4:
        if (--task->timer == 0) {
            task->timer = 4;
            task->step++;
        }
        break;
    case 5:
        other->unk_80[1] -= 8;
        if (--task->timer == 0) {
            task->timer = 2;
            task->step++;
        }
        break;
    case 6:
        other->unk_80[1] += 16;
        if (--task->timer == 0) {
            task->step++;
        }
        break;
    case 7:
        func_8003F028(0, 3, -1);
        if (s->count <= 0) {
            task->wait = 50;
            task->step = 10;
            break;
        }
        func_80055EEC(other->field, 0, sizeof(Field));
        for (i = 20; i > 0; i--) {
            for (j = 1; j < 11; j++) {
                other->field[i][j] = s->field.cell[s->count][j];
            }
            if (--s->count <= 0) {
                break;
            }
        }
        task->timer = 20;
        task->step++;
        break;
    case 8:
        if (--task->timer == 0) {
            task->step++;
        }
        break;
    case 9:
        for (i = 1; i < 21; i++) {
            for (j = 1; j < 11; j++) {
                s->field.cell[i][j] = 0;
            }
        }
        for (i = 1; i < 21; i++) {
            for (j = 1; j < 11; j++) {
                s->field.cell[i][j] = other->field[21 - i][11 - j];
            }
        }
        for (j = 1; j < 11; j++) {
            s->field.cell[21][j] = 0;
        }
        *(Field *)other->field = s->field;
        for (i = 0; i < 3; i++) {
            other->unk_88[i] = 0;
            other->unk_78[i] = 0;
            other->unk_90[i] = 0;
            other->unk_80[i] = 0;
        }
        task->wait = 50;
        task->step++;
        break;
    case 1:
    case 10:
        if (--task->wait == 0) {
            task->step++;
        }
        break;
    case 11:
        p->unk_AB = 0;
        for (i = 0; i < 3; i++) {
            other->unk_88[i] = 0;
            other->unk_78[i] = 0;
            other->unk_90[i] = 0;
            other->unk_80[i] = 0;
        }
        other->flags &= ~8;
        other->flags &= ~0x2000;
        func_8004EDBC(task);
        break;
    }
}
