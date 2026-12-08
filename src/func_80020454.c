#include "game.h"

void func_80020454(s32 both) {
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
        if (both) {
            if (D_80172378.credits[0] < 9) {
                D_80172378.credits[0]++;
            }
            if (D_80172378.credits[1] < 9) {
                D_80172378.credits[1]++;
            }
        } else {
            if (D_80172378.credits[0] < 9) {
                D_80172378.credits[0]++;
            }
        }
        break;
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
    case 16:
        if (both) {
            if (D_80172378.credits[0] < 9) {
                D_80172378.coins[0] += ((s16)D_801859F0 & 0x1F) - 7;
            }
            if (D_80172378.credits[1] < 9) {
                D_80172378.coins[1] += ((s16)D_801859F0 & 0x1F) - 7;
            }
        } else {
            if (D_80172378.credits[0] < 9) {
                D_80172378.coins[0] += ((s16)D_801859F0 & 0x1F) - 7;
            }
        }
        break;
    case 17:
        break;
    }
}
