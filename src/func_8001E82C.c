#include "common.h"

extern s16 D_801859B4;
extern s16 D_801859B6;
extern s16 D_801C120C;
extern s16 D_801C5CA0;

void func_800317AC(s32 a, s32 b);
s32 func_8005FA5C(s32 a);
s32 func_8005FB2C(s32 a);
void func_800318E4(s32 x, s32 y, s32 z, s32 a3, s32 a4, s32 a5, s32 a6);

void func_8001E82C(void) {
    s32 x;
    s32 z;

    func_800317AC(D_801859B6, 10);
    x = D_801859B4 * func_8005FA5C(D_801C120C) / 4096;
    z = D_801859B4 * func_8005FB2C(D_801C120C) / 4096;
    func_800318E4(x, D_801C5CA0, z, 0, 0x9A, 0, 0);
}
