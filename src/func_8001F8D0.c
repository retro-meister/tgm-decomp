#include "game.h"

void func_8001F8D0(void) {
    s32 n;
    s32 k;

    switch (D_801C0068.region) {
    case 4:
        n = D_801859F0 & 0x1F;
        switch (n) {
        case 0:
        case 1:
            D_80172378.credits[0] += D_80172378.coins[0] * (n + 1);
            D_80172378.coins[0] = 0;
            D_80172378.credits[1] = D_80172378.credits[0];
            break;
        case 2:
            if (D_80172378.coins[0] > 18) {
                D_80172378.coins[0] = 18;
            }
            D_80172378.credits[0] = D_80172378.coins[0] / 2;
            D_80172378.credits[1] = D_80172378.credits[0];
            break;
        }
        break;
    case 5:
        n = D_801859F0 & 0x1F;
        switch (n) {
        case 0:
        case 1:
        case 2:
            D_80172378.credits[0] += D_80172378.coins[0] * (n + 1);
            D_80172378.coins[0] = 0;
            D_80172378.credits[1] = D_80172378.credits[0];
            break;
        case 3:
            if (D_80172378.coins[0] > 18) {
                D_80172378.coins[0] = 18;
            }
            D_80172378.credits[0] = D_80172378.coins[0] / 2;
            D_80172378.credits[1] = D_80172378.credits[0];
            break;
        }
        break;
    default:
        switch (D_801859F0 & 0x1F) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
            D_80172378.credits[0] += D_80172378.coins[0] * ((D_801859F0 & 0x1F) + 1);
            D_80172378.coins[0] = 0;
            D_80172378.credits[1] = D_80172378.credits[0];
            break;
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
        case 14:
        case 15:
        case 16:
            k = (D_801859F0 & 0x1F) - 7;
            if (k * 9 < D_80172378.coins[0]) {
                D_80172378.coins[0] = k * 9;
            }
            D_80172378.credits[0] = D_80172378.coins[0] / k;
            D_80172378.credits[1] = D_80172378.credits[0];
            break;
        case 17:
            break;
        }
        break;
    }
}
