#include "common.h"

extern u32 D_80160290[];

u32 func_80051E80(s32 arg0) {
    D_80160290[0] = 0x801DC000;
    D_80160290[1] = 0x801DC022;
    return D_80160290[arg0];
}
