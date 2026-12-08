#include "game.h"

void func_80020940(s32 arg0) {
    switch (D_801859F0 & 0x1F) {
    case 0:
    case 1:
    case 2: {

        D_80172378.credits[arg0]--;
        break;
    }
    case 3: {
        u8 val = D_80172378.coins[arg0];

        D_80172378.credits[arg0]--;
        if (val >= 2) {
            D_80172378.coins[arg0] = val - 2;
        }
        break;
    }
    }
}
