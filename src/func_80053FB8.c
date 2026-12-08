#include "game.h"

void func_80053FB8(PlayerState *p) {
    Object *o;
    s16 x;
    s16 y;

    if (D_801C1208 & 0x100) {
        x = 0x104;
        if (p->unk_34 == 0) {
            x = 0x3C;
        }
    } else if (D_801C1208 & 8) {
        x = 0x104;
        if (p->unk_34 == 0) {
            x = 0x3C;
        }
    } else {
        x = 0xA0;
    }
    y = 0x78;
    o = func_8004FDF4();
    if (o != NULL) {
        o->active = 1;
        o->type = 6;
        o->arg = 0;
        o->unk_0E = 0;
        o->unk_AA = x;
        o->unk_AE = y;
    }
    o = func_8004FDF4();
    if (o != NULL) {
        o->active = 1;
        o->type = 6;
        o->arg = 1;
        o->unk_0E = 0xCC;
        o->unk_AA = x;
        o->unk_AE = y;
    }
}
