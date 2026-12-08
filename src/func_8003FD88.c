#include "common.h"

extern u8 D_801C0068;

void func_8003FD88(void) {
    D_801C0068 = *(u8 *)0x1FBFFFFF;
}
