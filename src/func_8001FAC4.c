#include "common.h"

extern u8 D_80172378;
void func_8006DD90();

void func_8001FAC4(s32 arg0, s32 arg1) {
    D_80172378 |= arg1;
    func_8006DD90();
}
