#include "game.h"

void func_8006DD90(s32 arg0);

void func_8001FC98(s32 arg0, s32 arg1, s32 arg2) {
    CoinState *p;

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
        p = (CoinState *)((u8 *)&D_80172378 + arg0);
        if (p->credits[0] + ((D_801859F0 & 0x1F) + 1) >= 10) {
            D_80172378.flags |= arg2;
            func_8006DD90(arg1);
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
        p = (CoinState *)((u8 *)&D_80172378 + arg0);
        if (p->credits[0] >= 9) {
            D_80172378.flags |= arg2;
            func_8006DD90(arg1);
        }
        break;
    case 17:
        return;
    default:
        return;
    }
    if (p->credits[0] >= 10) {
        p->credits[0] = 9;
    }
}
