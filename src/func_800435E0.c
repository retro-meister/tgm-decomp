#include "common.h"

typedef struct {
    u8 unk_00;
    u8 unk_01;
    s16 unk_02;
    u8 unk_04;
    u8 unk_05;
    u8 unk_06;
    u8 unk_07;
    u8 unk_08;
    u8 unk_09;
    s16 unk_0A;
    s16 unk_0C;
} Unk80172378;

extern Unk80172378 D_80172378;

void func_800435E0(void) {
    D_80172378.unk_00 = D_80172378.unk_01 = D_80172378.unk_02 = D_80172378.unk_04 =
        D_80172378.unk_05 = D_80172378.unk_06 = D_80172378.unk_07 = D_80172378.unk_08 =
            D_80172378.unk_09 = D_80172378.unk_0A = D_80172378.unk_0C = 0;
}
