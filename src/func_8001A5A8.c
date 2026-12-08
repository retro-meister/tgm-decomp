#include "game.h"

extern s32 D_801C1208;

s32 func_8001A4C0(PlayerState *p);
Object *func_8004FDF4(void);

void func_8001A5A8(PlayerState *p) {
    s32 n = func_8001A4C0(p);
    Object *o;

    if (n >= 5) {
        o = func_8004FDF4();
        if (o != NULL) {
            o->active = 1;
            o->type = 7;
            o->arg = n - 1;
            o->unk_0E = p->unk_34 == 0 ? 0x200 : 0x400;
            if (D_801C1208 & 0x100) {
                if (p->unk_34) {
                    o->unk_AA = 0xF7;
                } else {
                    o->unk_AA = 0x2B;
                }
            } else {
                o->unk_AA = 0x93;
            }
            o->unk_AE = 0xAA;
        }
    }
}
