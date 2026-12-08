#include "common.h"

typedef struct {
    u8 pad_00[0x34];
    u8 unk_34;
} PlayerState;

typedef struct {
    u8 active;
    u8 unk_01;
    u8 type;
    u8 arg;
    u8 pad_04[0x0A];
    s16 unk_0E;
    u8 pad_10[0x9A];
    s16 unk_AA;
    u8 pad_AC[2];
    s16 unk_AE;
} Obj;

extern s32 D_801C1208;

s32 func_8001A4C0(PlayerState *p);
Obj *func_8004FDF4(void);

void func_8001A5A8(PlayerState *p) {
    s32 n = func_8001A4C0(p);
    Obj *o;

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
