#include "common.h"

typedef struct {
    u8 unk0[4];
    u8 unk4;
    u8 unk5;
    u8 unk6;
} Unk80172378;

extern u8 D_80172378[];
extern u16 D_801859F0;

void func_80020940(s32 arg0) {
    switch (D_801859F0 & 0x1F) {
    case 0:
    case 1:
    case 2: {
        Unk80172378 *p = (Unk80172378 *)(D_80172378 + arg0);

        p->unk6--;
        break;
    }
    case 3: {
        Unk80172378 *p = (Unk80172378 *)(D_80172378 + arg0);
        u8 val = p->unk4;

        p->unk6--;
        if (val >= 2) {
            p->unk4 = val - 2;
        }
        break;
    }
    }
}
