#include "game.h"

extern u16 D_801C1210[2];

s32 func_8002F7D8(s32 pad, s32 val, s32 min, s32 max) {
    u16 btn = D_801C1210[pad & 1];

    if (pad & 2) {
        if (btn & 0x4000) {
            val--;
        }
        if (btn & 0x1000) {
            val++;
        }
    } else {
        if (btn & 0x8000) {
            val--;
        }
        if (btn & 0x2000) {
            val++;
        }
    }
    if (val < min) {
        val = min;
    }
    if (val > max) {
        val = max;
    }
    return val;
}
