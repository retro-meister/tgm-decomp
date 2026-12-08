#include "game.h"

extern char D_8006EF90[];
extern char D_8006EFA4[];
extern char D_80072B10[8][2][20];

void func_8004F724(s32 arg0);
void func_8004AD28(s32 x, s32 y, char *str, s32 color);

s32 func_8002FD60(s32 bits) {
    s32 cur;
    s32 i;
    s32 sel;

    cur = 0;
    do {
        func_8004F724(1);
        if (D_801C2120[0] & 0x1000) {
            cur += 7;
        }
        if (D_801C2120[0] & 0x4000) {
            cur += 1;
        }
        cur &= 7;
        if (D_801C2120[0] & 0x8000) {
            bits &= ~(1 << cur);
        }
        if (D_801C2120[0] & 0x2000) {
            bits |= 1 << cur;
        }
        func_8004AD28(0x58, 0x30, D_8006EF90, 1);
        sprintf((char *)0x1F800000, D_8006EFA4, bits);
        func_8004AD28(0x48, 0x50, (char *)0x1F800000, 5);
        for (i = 0, sel = (u8)cur; i < 8; i++) {
            func_8004AD28(0x58, 0x58 + i * 8, D_80072B10[i][(bits >> i) & 1], (sel == i) * 2);
        }
    } while (!(D_801C2120[0] & 0x60));
    return bits;
}
