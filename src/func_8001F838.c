#include "game.h"

void func_8001F838(void) {
    s32 mode = D_801859F0 & 0x1F;

    switch (mode) {
    case 0:
    case 1:
    case 2:
    {
        u8 n = D_80172378.coins[0] * (mode + 1);

        D_80172378.coins[0] = 0;
        D_80172378.credits[1] = D_80172378.credits[0] += n;
        break;
    }
    case 3:
        if (D_80172378.coins[0] > 18) {
            D_80172378.coins[0] = 18;
        }
        D_80172378.credits[1] = D_80172378.credits[0] = D_80172378.coins[0] >> 1;
        break;
    }
}
