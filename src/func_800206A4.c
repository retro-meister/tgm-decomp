#include "game.h"

void func_800206A4(s32 arg0) {
    switch (D_801859F0 & 0x1F) {
    case 0:
    case 1:
    case 2:
        if (arg0 != 0) {
            if (D_80172378.credits[0] < 9) {
                D_80172378.credits[0]++;
            }
            if (D_80172378.credits[1] < 9) {
                D_80172378.credits[1]++;
            }
        } else if (D_80172378.credits[0] < 9) {
            D_80172378.credits[0]++;
        }
        break;
    case 3:
        if (arg0 != 0) {
            if (D_80172378.credits[0] < 9) {
                D_80172378.coins[0] += 2;
            }
            if (D_80172378.credits[1] < 9) {
                D_80172378.coins[1] += 2;
            }
        } else if (D_80172378.credits[0] < 9) {
            D_80172378.coins[0] += 2;
        }
        break;
    }
}
