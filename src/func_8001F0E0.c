#include "game.h"

void func_8006DD60(s32 arg0);
void func_800202C4(s32 arg0, s32 arg1);

void func_8001F0E0(s32 arg0, s32 arg1, s32 arg2) {
    s32 mode = D_801859F0 & 0x1F;
    s32 n;

    switch (mode) {
    case 0:
    case 1:
    case 2:
        n = D_80172378.credits[0] + 1;
        if (n + mode < 10) {
            D_80172378.flags ^= 3;
            func_8006DD60(2);
            func_8006DD60(0x20);
        }
        break;
    case 3:
        if (D_80172378.credits[0] < 9) {
            D_80172378.flags ^= 3;
            func_8006DD60(2);
            func_8006DD60(0x20);
        }
        break;
    }
    func_800202C4(arg0, arg2);
}
