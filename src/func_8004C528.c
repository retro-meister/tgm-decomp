#include "game.h"

extern s32 D_8013E188[2];

void func_80057DC8(void);
s32 func_80057ABC(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7, s32 a8, s32 a9);

void func_8004C528(void) {
    s32 r;
    func_80057DC8();
    r = func_80057ABC(0x78, 0x9C, 0x60, 0x40, 0x3C0, 0x100, 0x3C0, 0x200, 0, 0x40);
    D_8013E188[1] = r;
    D_8013E188[0] = r;
}
