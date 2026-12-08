#include "common.h"

typedef struct {
    u8 unk0[4];
    u8 unk4;
    u8 unk5;
    u8 unk6;
} Unk80172378;

extern u8 D_80172378[];
extern u16 D_801859F0;

void func_8006DD90(s32 arg0);

void func_8001FBC4(s32 arg0, s32 arg1, s32 arg2) {
    s32 mode = D_801859F0 & 0x1F;
    Unk80172378 *p;

    switch (mode) {
    case 0:
    case 1:
    case 2:
        p = (Unk80172378 *)(D_80172378 + arg0);
        if (p->unk6 + (mode + 1) >= 10) {
            D_80172378[0] |= arg2;
            func_8006DD90(arg1);
        }
        break;
    case 3:
        p = (Unk80172378 *)(D_80172378 + arg0);
        if (p->unk6 >= 9) {
            D_80172378[0] |= arg2;
            func_8006DD90(arg1);
        }
        break;
    default:
        return;
    }
    if (p->unk6 >= 10) {
        p->unk6 = 9;
    }
}
