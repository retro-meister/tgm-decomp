#include "game.h"
s16 D_801C5CA0;
s16 D_801C120C;
s16 D_801859B6;
s16 D_801859B4;

void func_800317AC(s32 a, s32 b);
void func_800318E4(s32 x, s32 y, s32 z, s32 a3, s32 a4, s32 a5, s32 a6);

void func_8001E82C(void);

void func_8001E7E4(void) {
    D_801859B6 = 400;
    D_801C120C = 0;
    D_801859B4 = 570;
    D_801C5CA0 = 154;
    func_8001E82C();
}

void func_8001E82C(void) {
    s32 x;
    s32 z;

    func_800317AC(D_801859B6, 10);
    x = D_801859B4 * func_8005FA5C(D_801C120C) / 4096;
    z = D_801859B4 * func_8005FB2C(D_801C120C) / 4096;
    func_800318E4(x, D_801C5CA0, z, 0, 0x9A, 0, 0);
}
