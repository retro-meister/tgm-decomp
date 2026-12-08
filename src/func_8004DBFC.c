#include "game.h"

typedef struct {
    s16 x;
    s16 y;
    s16 dir;
} Wobble;

typedef struct {
    u8 active;
    u8 type;
    s16 timer;
    s16 step_timer;
    u8 pad_06[2];
    u8 step;
    u8 pad_09[3];
    Wobble wobble;
    u8 pad_12[0x3FA];
    PlayerState *player;
} PlayerTask;

void func_80019FD0(PlayerState *p);
s32 func_80049E64(PlayerTask *task);
s32 func_80049EE4(PlayerState *p);
void func_8004EDBC(PlayerTask *task);

void func_8004DBFC(PlayerTask *task) {
    PlayerState *p = task->player;
    PlayerState *other = p->other;
    Wobble *w = &task->wobble;

    if (func_80049E64(task) != 0) {
        return;
    }

    switch (task->step) {
    case 0:
        func_80019FD0(p);
        if (!(other->flags & 0x20) && p->unk_AB == 0 && func_80049EE4(other) == 0) {
            p->unk_AB = 0x12;
            w->x = 100;
            w->y = 100;
            w->dir = -1;
            task->timer = 360;
            task->step_timer = 1;
            task->step++;
        }
        break;
    case 1:
        if (w->x == 100) {
            func_8003F028(0, 15, -1);
        }
        if (w->x == 50) {
            task->step++;
        } else {
            w->x--;
            w->y--;
            other->unk_5A4 = w->x;
            other->unk_5A6 = w->y;
        }
        break;
    case 2:
        if (--task->step_timer <= 0) {
            if (w->dir == -1 && w->x < 11) {
                w->dir = 1;
            }
            if (w->dir == 1 && w->x >= 50) {
                w->dir = -1;
            }
            w->x += w->dir;
            w->y += w->dir;
            other->unk_5A4 = w->x;
            other->unk_5A6 = w->y;
            task->step_timer = 1;
        }
        if (--task->timer <= 0) {
            func_8003F028(0, 13, -1);
            task->step++;
        }
        break;
    case 3:
        if (w->x == 100) {
            task->step++;
        } else {
            w->x++;
            w->y++;
            other->unk_5A4 = w->x;
            other->unk_5A6 = w->y;
        }
        break;
    case 4:
        p->unk_AB = 0;
        other->unk_5A6 = 100;
        other->unk_5A4 = 100;
        func_8004EDBC(task);
        break;
    }
}
