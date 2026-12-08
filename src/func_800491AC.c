#include "common.h"

extern u16 D_801C1204;
extern u8 D_800747FC[];

u8 func_800491AC(void) {
    return D_800747FC[D_801C1204 & 3];
}
