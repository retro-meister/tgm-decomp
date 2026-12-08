#include "game.h"

void func_8006DD90(s32 arg0);

void func_8001FFCC(void) {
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
        p = &D_80172378;
        if (p->credits[0] + ((D_801859F0 & 0x1F) + 1) >= 10) {
            D_80172378.flags |= 3;
            func_8006DD90(2);
            func_8006DD90(0x20);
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
        p = &D_80172378;
        if (p->credits[0] >= 9) {
            D_80172378.flags |= 3;
            func_8006DD90(2);
            func_8006DD90(0x20);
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
