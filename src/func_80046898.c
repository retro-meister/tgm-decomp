#include "game.h"

extern u8 *D_800747F4;

s32 func_80046898(u8 *arg0, u8 *arg1, u8 arg2) {
    s32 i;

    *arg1 = 0;
    *arg0 = 0;
    if (arg2 >= 'A' && arg2 <= 'Z') {
        if (arg2 < 'V') {
            *arg0 = (arg2 - 'A') * 12;
            *arg1 = 0;
        } else {
            *arg0 = (arg2 - 'V') * 12;
            *arg1 = 12;
        }
        return 1;
    }
    if (arg2 >= '0' && arg2 <= '9') {
        *arg0 = (arg2 - '0') * 12;
        *arg1 = 36;
        return 1;
    }
    for (i = 0; i < 10; i++) {
        if (arg2 == D_800747F4[i]) {
            *arg0 = i * 12;
            *arg1 = 24;
            return 1;
        }
    }
    if (arg2 == 'y' || arg2 == 'z') {
        *arg0 = (arg2 == 'y') ? 0x3C : 0x48;
        *arg1 = 12;
        return 1;
    }
    if (arg2 == ':') {
        *arg0 = 0x79;
        *arg1 = 36;
        return 1;
    }
    return 0;
}
