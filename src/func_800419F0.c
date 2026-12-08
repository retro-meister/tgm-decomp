#include "game.h"

extern u16 D_80172374;

s16 func_800419F0(void) {
    u32 x = D_80172374;

    if (x == 0) {
        x = 1;
    }
    x *= 176;
    x %= 32749;
    D_80172374 = x;
    return x;
}
