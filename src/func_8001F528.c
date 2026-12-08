#include "common.h"

typedef struct {
    u8 unk0[4];
    u8 unk4;
    u8 unk5;
    u8 unk6;
} Unk80172378;

extern u8 D_80172378[];
extern u16 D_801859F0;

void func_8001F528(s32 arg0) {
    s32 mode = D_801859F0 & 0x1F;

    switch (mode) {
    case 0:
    case 1:
    case 2: {
        Unk80172378 *p = (Unk80172378 *)(D_80172378 + arg0);
        u8 n = p->unk4 * (mode + 1);

        p->unk4 = 0;
        p->unk6 += n;
        break;
    }
    case 3: {
        Unk80172378 *p = (Unk80172378 *)(D_80172378 + arg0);

        if (p->unk4 > 18) {
            p->unk4 = 18;
        }
        p->unk6 = p->unk4 >> 1;
        break;
    }
    }
}
