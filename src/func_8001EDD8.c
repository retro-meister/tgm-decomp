#include "game.h"

void func_8006DD60(s32 arg0);

void func_8001EDD8(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 n;

    switch (D_801C0068.region) {
    case 4:
        n = D_801859F0 & 0x1F;
        switch (n) {
        case 0:
        case 1:
            if (D_80172378.credits[arg2] + (n + 1) < 10) {
                D_80172378.flags ^= arg3;
                func_8006DD60(arg1);
            }
            break;
        case 2:
            if (D_80172378.credits[arg2] < 9) {
                D_80172378.flags ^= arg3;
                func_8006DD60(arg1);
            }
            break;
        }
        break;
    case 5:
        n = D_801859F0 & 0x1F;
        switch (n) {
        case 0:
        case 1:
        case 2:
            if (D_80172378.credits[arg2] + (n + 1) < 10) {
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
        break;
    case 0:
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
            if (D_80172378.credits[arg2] + ((D_801859F0 & 0x1F) + 1) < 10) {
                D_80172378.flags ^= arg3;
                func_8006DD60(arg1);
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
            if (D_80172378.credits[arg2] < 9) {
                D_80172378.flags ^= arg3;
                func_8006DD60(arg1);
            }
            break;
        case 17:
            break;
        }
        break;
    }
    func_80020120(arg0, arg2);
}
