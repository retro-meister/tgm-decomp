#include "game.h"

s32 func_80044854(s16 x) {
    s32 i;
    for (i = 0; i < 9; i++) {
        if (D_80073CC4[i] >= x) {
            return i;
        }
        if (i < 9 && x < D_80073CC4[i + 1]) {
            return i + 1;
        }
    }
    return 9;
}
