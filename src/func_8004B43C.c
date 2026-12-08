#include "game.h"

typedef struct {
    s16 cell[22][12];
} FieldCopy;

typedef struct {
    FieldCopy save;
    s16 list[22];
    s16 num;
} FieldWork;

typedef struct {
    u8 active;
    u8 type;
    s16 timer;
    s16 wait;
    u8 pad_06[2];
    u8 step;
    u8 pad_09[3];
    FieldWork work;
    u8 pad_24A[0x1C2];
    PlayerState *player;
} PlayerTask;

void func_80019FD0(PlayerState *p);
s32 func_80049E64(PlayerTask *task);
s32 func_80049EE4(PlayerState *p);
void func_8004EDBC(PlayerTask *task);
void func_80055EEC(void *dst, s32 val, s32 len);

#define SP_COL (*(s32 *)0x1F800004)

void func_8004B43C(PlayerTask *task) {
    PlayerState *p = task->player;
    PlayerState *other = p->other;
    FieldWork *w = &task->work;
    Object *obj;
    s16 i;
    s16 k;

    if (func_80049E64(task) != 0) {
        return;
    }

    switch (task->step) {
    case 0:
        func_80019FD0(p);
        if (!(other->flags & 0x20) && p->unk_AB == 0 && func_80049EE4(other) == 0) {
            p->unk_AB = 10;
            other->flags |= 0x2008;
            task->timer = 0;
            task->wait = 50;
            task->step++;
        }
        break;
    case 1:
        if (--task->wait == 0) {
            w->num = 0;
            task->step++;
        }
        break;
    case 2:
        *(FieldCopy *)w = *(FieldCopy *)other->field;
        func_80055EEC(w->list, 0, sizeof(w->list));
        for (i = 1; i < 21; i++) {
            do {
                SP_COL = (func_80055F1C() & 0xF) + 1;
            } while (SP_COL > 10);
            if (other->field[i][SP_COL] != 0) {
                w->list[i] = SP_COL;
                w->num++;
            }
        }
        task->step++;
        break;
    case 3:
        for (i = 1; i < 21; i++) {
            if (w->list[i] != 0) {
                other->field[i][w->list[i]] = (task->timer & 1) ? 3 : 7;
            }
        }
        if (++task->timer >= 30) {
            *(FieldCopy *)other->field = w->save;
            task->timer = 0;
            func_8003F028(0, 0x1C, -1);
            task->step++;
        }
        break;
    case 4:
        if (++task->timer >= 21) {
            task->timer = 50;
            task->step++;
            other->unk_80[1] = 0;
            break;
        }
        other->unk_80[1] = (task->timer & 2) ? 3 : -3;
        k = w->list[task->timer];
        if (k != 0) {
            obj = func_8004FDF4();
            if (obj != NULL) {
                obj->active = 1;
                obj->type = 0;
                obj->arg = 0;
                obj->unk_08 = task->timer;
                obj->unk_0A = k;
                obj->unk_0C = other->field[task->timer][k];
                obj->owner = other;
            }
            other->field[task->timer][k] = 0;
            if (task->wait == 0) {
                task->wait++;
            }
        }
        if (task->wait != 0) {
            if (++task->wait >= 6) {
                task->wait = 0;
            }
        }
        break;
    case 5:
        if (--task->timer == 0) {
            task->step++;
        }
        break;
    case 6:
        other->flags &= ~8;
        other->flags &= ~0x2000;
        p->unk_AB = 0;
        func_8004EDBC(task);
        break;
    }
}
