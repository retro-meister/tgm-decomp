#include "common.h"

extern u8 D_80172378;
void func_8006DD60(s32);

void func_8001EB00(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    D_80172378 ^= arg3;
    func_8006DD60(arg1);
}
