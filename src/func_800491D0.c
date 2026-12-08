#include "common.h"

extern u16 D_801C1204;
extern u8 D_80074800[];

u8 func_800491D0(void) {
    return D_80074800[D_801C1204 & 3];
}
