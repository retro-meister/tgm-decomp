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
    u8 unk_01;
    u8 type;
    u8 arg;
    u8 state;
    u8 unk_05;
    u8 pad_06[0x02];
    s16 unk_08;
    u16 unk_0A;
    u8 pad_0C[0x02];
    s16 unk_0E;
    u8 pad_10[0x9A];
    s16 unk_AA;
    u8 pad_AC[0x02];
    s16 unk_AE;
    u8 pad_B0[0x08];
    PlayerState *owner;
} Task8003E0D0;

void Effect_BravoInit(Obj *obj);
void Effect_BravoUpdate(Task8003E0D0 *t);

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

void Effect_BravoUpdate(Task8003E0D0 *t) {
    PlayerState *owner;
    Object *obj;
    s16 x;
    s16 y;
    s32 active;

    active = g_mode_flags_latched & 2;
    active = !active;
    owner = t->owner;
    switch (t->unk_05) {
    case 0:
        t->unk_05 = 1;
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
            obj->unk_0E = 0;
            obj->unk_AA = x;
            obj->unk_AE = y;
        }
        obj = Object_Alloc();
        if (obj != NULL) {
            obj->active = 1;
            obj->type = 6;
            obj->arg = 1;
            obj->unk_0E = 0xCC;
            obj->unk_AA = x;
            obj->unk_AE = y;
        }
        break;
    case 1:
        if (active) {
            if (--t->unk_08 == 0) {
                t->state++;
            }
            if ((t->unk_08 % 3) == 0) {
                t->unk_0A++;
            }
        }
        if (g_mode_flags_latched & 0x100) {
            x = (owner->index == 0) ? 0xC : 0xD4;
        } else if (g_mode_flags_latched & 8) {
            x = (owner->index == 0) ? 0xC : 0xD4;
        } else {
            x = 0x70;
        }
        if (t->unk_08 & 2) {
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
