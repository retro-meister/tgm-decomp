#include "game.h"

void func_8006DD60(s32 arg0);
void func_80020120(s32 arg0, s32 arg1);

void func_8001EC0C(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 mode = D_801859F0 & 0x1F;

    switch (mode) {
    case 0:
    case 1:
    case 2:
        if (D_80172378.credits[arg2] + (mode + 1) < 10) {
            D_80172378.flags ^= arg3;
            func_8006DD60(arg1);
        }
        break;
    case 3:
        if (D_80172378.credits[arg2] < 9) {
            D_80172378.flags ^= arg3;
            func_8006DD60(arg1);
        }
        break;
    }
    func_80020120(arg0, arg2);
}
