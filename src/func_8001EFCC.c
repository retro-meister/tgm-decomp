#include "common.h"

extern u8 D_80172378;
void func_8006DD60(s32);

void func_8001EFCC(void) {
    D_80172378 ^= 3;
    func_8006DD60(2);
    func_8006DD60(0x20);
}
