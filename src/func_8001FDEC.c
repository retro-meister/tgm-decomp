#include "common.h"

extern u8 D_80172378;
void func_8006DD90(s32);

void func_8001FDEC(void) {
    D_80172378 |= 3;
    func_8006DD90(2);
    func_8006DD90(0x20);
}
