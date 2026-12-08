#include "common.h"

extern u32 D_801606D0[];

u32 func_80053144(s32 arg0) {
    D_801606D0[0] = 0x801DEFD0;
    D_801606D0[1] = 0x801E7400;
    return D_801606D0[arg0];
}
