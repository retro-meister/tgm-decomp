#include "common.h"

typedef struct {
    u8 unk0[4];
    u8 unk4;
    u8 unk5;
    u8 unk6;
    u8 unk7;
} Unk80172378;

extern Unk80172378 D_80172378;
extern u16 D_801859F0;

void func_8001F838(void) {
    s32 mode = D_801859F0 & 0x1F;

    switch (mode) {
    case 0:
    case 1:
    case 2:
    {
        u8 n = D_80172378.unk4 * (mode + 1);

        D_80172378.unk4 = 0;
        D_80172378.unk7 = D_80172378.unk6 += n;
        break;
    }
    case 3:
        if (D_80172378.unk4 > 18) {
            D_80172378.unk4 = 18;
        }
        D_80172378.unk7 = D_80172378.unk6 = D_80172378.unk4 >> 1;
        break;
    }
}
