#include "game.h"

void func_8001F5C0(s32 player) {
    s32 n;

    switch (D_801C0068.region) {
    case 4:
        n = D_801859F0 & 0x1F;
        switch (n) {
        case 0:
        case 1:
            D_80172378.credits[player] += D_80172378.coins[player] * (n + 1);
            D_80172378.coins[player] = 0;
            break;
        case 2:
            if (D_80172378.coins[player] > 18) {
                D_80172378.coins[player] = 18;
            }
            D_80172378.credits[player] = D_80172378.coins[player] >> 1;
            break;
        }
        break;
    case 5:
        n = D_801859F0 & 0x1F;
        switch (n) {
        case 0:
        case 1:
        case 2:
            D_80172378.credits[player] += D_80172378.coins[player] * (n + 1);
            D_80172378.coins[player] = 0;
            break;
        case 3:
            if (D_80172378.coins[player] > 18) {
                D_80172378.coins[player] = 18;
            }
            D_80172378.credits[player] = D_80172378.coins[player] >> 1;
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
            D_80172378.credits[player] += D_80172378.coins[player] * ((D_801859F0 & 0x1F) + 1);
            D_80172378.coins[player] = 0;
            break;
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
        case 14:
        case 15:
        case 16:
            if (((D_801859F0 & 0x1F) - 7) * 9 < D_80172378.coins[player]) {
                D_80172378.coins[player] = ((D_801859F0 & 0x1F) - 7) * 9;
            }
            D_80172378.credits[player] = D_80172378.coins[player] / ((D_801859F0 & 0x1F) - 7);
            break;
        case 17:
            break;
        }
        break;
    }
}
