#include "game.h"

extern u16 D_8007421C[];
extern s32 D_80176920;
extern s32 D_80176934;
extern u16 D_801C5C10[4];

u32 func_8006DB64(s32 port);

u32 func_80041EAC(void) {
    u16 p1;
    u16 p2;
    u32 b1;
    u32 b2;
    u32 test;
    u32 jamma;
    u32 j1;
    u32 j2;
    u32 res;
    s32 sw;

    p1 = func_8006DB64(1);
    p2 = func_8006DB64(2);
    b1 = (func_8006DB64(3) >> 4) & 7;
    b2 = (func_8006DB64(4) >> 4) & 7;
    test = func_8006DCC8();
    jamma = (~*(u16 *)0x1FB40010 & 0x37) | ((s32)(~*(s16 *)0x1FB40020 & 0x4000) >> 8);
    j1 = jamma & 7;
    j2 = jamma >> 4;
    res = (D_8007421C[p2 & 0xF] | (D_8007421C + 16)[(p2 >> 4) & 7]) | (D_8007421C + 24)[b2 | j2] | ((p2 << 2) & 0x800) | ((test << 8) & 0x100);
    res <<= 16;
    res |= (D_8007421C[p1 & 0xF] | (D_8007421C + 16)[(p1 >> 4) & 7]) | (D_8007421C + 24)[b1 | j1] | ((p1 << 2) & 0x800) | ((test << 8) & 0x100);
    D_801C5C10[3] = 0;
    D_801C5C10[2] = 0;
    D_801C5C10[1] = 0;
    D_801C5C10[0] = 0;
    if (D_801859A0 & 0xA) {
        sw = func_8006DCC8();
        D_80176934 = sw;
        if (~D_80176920 & sw & 0x20) {
            D_801859A0 ^= 4;
        }
        D_80176920 = sw;
    }
    return res;
}
