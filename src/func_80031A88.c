#include "common.h"

extern u8 *D_80170C80;

void func_80031A88(u8 arg0, u8 arg1, u8 arg2) {
    D_80170C80[0] = arg0;
    D_80170C80[1] = arg1;
    D_80170C80[2] = arg2;
}
