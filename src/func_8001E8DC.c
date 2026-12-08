#include "game.h"

extern u8 D_801C006A;

void func_80020CD8(void);
void func_800207BC(s32 arg0);
void func_8001EDD8(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void func_8001F5C0(s32 arg0);
void func_8001FD80(s32 arg0, s32 arg1, s32 arg2);
void func_8001F2A8(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void func_8001F8D0(s32 arg0);
void func_800200B4(s32 arg0);

void func_8001E8DC(void) {
    func_8006DCC8();
    func_80020CD8();
    if (D_801C006A == 1) {
        return;
    }
    switch ((D_801859F0 >> 8) & 3) {
    case 1:
        func_800207BC(1);
        if (!(D_80172378.flags & 1)) {
            func_80020120(1, 0);
        } else {
            func_8001EDD8(1, 2, 0, 1);
        }
        func_8001F5C0(0);
        func_8001FD80(0, 2, 1);
        if (!(D_80172378.flags & 2)) {
            func_80020120(2, 1);
        } else {
            func_8001EDD8(2, 0x20, 1, 2);
        }
        func_8001F5C0(1);
        func_8001FD80(1, 0x20, 2);
        break;
    case 0:
        func_800207BC(0);
        if (!(D_80172378.flags & 3)) {
            func_800202C4(1, 0);
        } else {
            func_8001F2A8(1, 2, 0, 1);
        }
        func_8001F8D0(0);
        func_800200B4(0);
        if (!(D_80172378.flags & 3)) {
            func_800202C4(2, 0);
        } else {
            func_8001F2A8(2, 2, 0, 1);
        }
        func_8001F8D0(0);
        func_800200B4(0);
        break;
    case 2:
        func_800207BC(0);
        if (!(D_80172378.flags & 1)) {
            func_80020120(1, 0);
        } else {
            func_8001EDD8(1, 2, 0, 1);
        }
        func_8001F8D0(0);
        func_8001FD80(0, 2, 1);
        break;
    }
}
