#include "game.h"

typedef struct {
    u8 pad_0[4];
    u8 state;
    u8 pad_5[3];
    s16 timer;
    s16 count;
} Obj;

typedef struct {
    u8 active;
    u8 pad_01;
    u8 type;
    u8 arg;
    u8 state;
    u8 step;
    u8 pad_06[0x02];
    s16 timer;
    u16 count;
    u8 pad_0C[0x02];
    s16 pad_0E;
    u8 pad_10[0x9A];
    s16 pos_x;
    u8 pad_AC[0x02];
    s16 pos_y;
    u8 pad_B0[0x08];
    PlayerState *owner;
} BravoTask;

void Effect_BravoInit(Obj *obj);
void Effect_BravoUpdate(BravoTask *t);

void Effect_Bravo(Task *task) {
    switch (task->state) {
    case 0:
        Effect_BravoInit(task);
        break;
    case 1:
        Effect_BravoUpdate(task);
        break;
    case 2:
        task->state++;
        break;
    case 3:
        Object_Free(task);
        break;
    }
}

void Effect_BravoInit(Obj *obj) {
    obj->timer = 200;
    obj->count = 0;
    obj->state++;
}

void Effect_BravoUpdate(BravoTask *t) {
    PlayerState *owner;
    Object *obj;
    s16 x;
    s16 y;
    s32 active;

    active = g_mode_flags_latched & 2;
    active = !active;
    owner = t->owner;
    switch (t->step) {
    case 0:
        t->step = 1;
        if (g_mode_flags_latched & 0x100) {
            x = (owner->index == 0) ? 0x3C : 0x104;
        } else if (g_mode_flags_latched & 8) {
            x = (owner->index == 0) ? 0x3C : 0x104;
        } else {
            x = 0xA0;
        }
        y = 0x78;
        obj = Object_Alloc();
        if (obj != NULL) {
            obj->active = 1;
            obj->type = 6;
            obj->arg = 0;
            obj->u.firework.angle = 0;
            obj->pos_x = x;
            obj->pos_y = y;
        }
        obj = Object_Alloc();
        if (obj != NULL) {
            obj->active = 1;
            obj->type = 6;
            obj->arg = 1;
            obj->u.firework.angle = 0xCC;
            obj->pos_x = x;
            obj->pos_y = y;
        }
        break;
    case 1:
        if (active) {
            if (--t->timer == 0) {
                t->state++;
            }
            if ((t->timer % 3) == 0) {
                t->count++;
            }
        }
        if (g_mode_flags_latched & 0x100) {
            x = (owner->index == 0) ? 0xC : 0xD4;
        } else if (g_mode_flags_latched & 8) {
            x = (owner->index == 0) ? 0xC : 0xD4;
        } else {
            x = 0x70;
        }
        if (t->timer & 2) {
            Text_PrintLarge(x + 0xC, 0x74, "BRAVO !!", 8);
        } else {
            Text_PrintLarge(x + 0xC, 0x74, "BRAVO !!", 0xF);
        }
        if (t->arg != 0) {
            Text_PrintLarge(x + 0x24, 0x88, "*", 8);
            Text_PrintLarge(x + 0x30, 0x88, "4", 8);
        }
        break;
    case 2:
        t->state++;
        break;
    }
}
