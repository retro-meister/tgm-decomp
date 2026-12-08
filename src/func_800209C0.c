#include "game.h"

void func_800209C0(s32 player, s32 id) {
    switch (D_801C0068.region) {
    case 4:
        switch (D_801859F0 & 0x1F) {
        case 0:
        case 1:
            D_80172378.credits[id]--;
            break;
        case 2:
            D_80172378.credits[id]--;
            if (D_80172378.coins[id] >= 2) {
                D_80172378.coins[id] -= 2;
            }
            break;
        }
        break;
    case 5:
        switch (D_801859F0 & 0x1F) {
        case 0:
        case 1:
        case 2:
            D_80172378.credits[id]--;
            break;
        case 3:
            D_80172378.credits[id]--;
            if (D_80172378.coins[id] >= 2) {
                D_80172378.coins[id] -= 2;
            }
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
            D_80172378.credits[id]--;
            break;
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
        case 14:
        case 15:
        case 16:
            D_80172378.credits[id]--;
            if (D_80172378.coins[id] >= (D_801859F0 & 0x1F) - 7) {
                D_80172378.coins[id] -= ((s16)D_801859F0 & 0x1F) - 7;
            }
            break;
        case 17:
            break;
        }
        break;
    }
}
