#include "game.h"

extern u8 D_800748DC[6];
extern u8 D_800748E4[13];

s32 func_80049F64(u8 arg0) {
    s32 i;
    for (i = 0; i < 6; i++) {
        if (D_800748DC[i] == arg0) {
            return 1;
        }
    }
    for (i = 0; i < 13; i++) {
        if (D_800748E4[i] == arg0) {
            return 2;
        }
    }
    return 0;
}
