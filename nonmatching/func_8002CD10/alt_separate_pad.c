#include "game.h"

typedef struct {
    s16 x;
    s16 y;
} LeverPos;

extern char D_8006E66C[];
extern char D_8006E674[];
extern char D_8006E678[];
extern char D_8006E718[];
extern char D_8006E8E0[];
extern char D_8006E8F8[];
extern char D_8006E900[];
extern char D_8006E908[];
extern char D_8006E90C[];
extern char D_8006E910[];
extern char D_8006E918[];
extern s32 D_800725E8[3];
extern LeverPos D_80072600[8];


void func_8002CD10(void) {
    u8 lever[8];
    u32 sw;
    s32 bits;
    u32 pad;
    s32 i;
    s32 on;
    u8 up, down, left, right;

    func_80059000(1);
    func_8004AD28(0xA0, 0x18, D_8006E8E0, 0);
    func_8004AD28(0xA0, 0xD8, D_8006E718, 0);
    func_8004AD28(0x40, 0x28, D_8006E8F8, 6);
    func_8004AD28(0x40, 0x30, D_8006E900, 6);
    func_8004AD28(0xC0, 0x40, D_8006E908, 2);
    func_8004AD28(0x160, 0x40, D_8006E90C, 2);
    func_8004AD28(0x40, 0x48, D_8006E910, 6);
    func_8004AD28(0x40, 0x50, D_8006E918, 6);
    func_8004AD28(0x40, 0x60, D_8006E66C, 6);
    func_8004AD28(0x40, 0x80, D_8006E678, 6);
    sw = func_8006DCC8();
    sprintf((char *)0x1F800000, D_8006E674, (sw & 0x20) != 0);
    func_8004AD28(0xC8, 0x28, (char *)0x1F800000, ((sw & 0x20) != 0) * 2);
    sprintf((char *)0x1F800000, D_8006E674, (sw & 0x10) != 0);
    func_8004AD28(0xC8, 0x30, (char *)0x1F800000, ((sw & 0x10) != 0) * 2);
    on = sw & 1;
    sprintf((char *)0x1F800000, D_8006E674, on);
    func_8004AD28(0xC8, 0x48, (char *)0x1F800000, on * 2);
    sprintf((char *)0x1F800000, D_8006E674, (sw >> 1) & 1);
    func_8004AD28(0x168, 0x48, (char *)0x1F800000, sw & 2);

    pad = D_801C2128[0];
    up = (pad >> 12) & 1;
    down = (pad >> 14) & 1;
    left = pad >> 15;
    right = (pad >> 13) & 1;
    lever[0] = up;
    lever[1] = down;
    lever[2] = left;
    lever[3] = right;
    lever[4] = up & left;
    lever[5] = up & right;
    lever[6] = down & left;
    lever[7] = down & right;
    if (lever[4]) {
        lever[0] = lever[2] = 0;
    }
    if (lever[5]) {
        lever[0] = lever[3] = 0;
    }
    if (lever[6]) {
        lever[1] = lever[2] = 0;
    }
    if (lever[7]) {
        lever[1] = lever[3] = 0;
    }
    for (i = 0; i < 8; i++) {
        sprintf((char *)0x1F800000, D_8006E674, lever[i]);
        func_8004AD28((D_80072600[i].x + 0x18) * 8, (D_80072600[i].y + 0xC) * 8, (char *)0x1F800000, (lever[i] != 0) * 2);
    }

    pad = D_801C2128[1];
    up = (pad >> 12) & 1;
    down = (pad >> 14) & 1;
    left = pad >> 15;
    right = (pad >> 13) & 1;
    lever[0] = up;
    lever[1] = down;
    lever[2] = left;
    lever[3] = right;
    lever[4] = up & left;
    lever[5] = up & right;
    lever[6] = down & left;
    lever[7] = down & right;
    if (lever[4]) {
        lever[0] = lever[2] = 0;
    }
    if (lever[5]) {
        lever[0] = lever[3] = 0;
    }
    if (lever[6]) {
        lever[1] = lever[2] = 0;
    }
    if (lever[7]) {
        lever[1] = lever[3] = 0;
    }
    for (i = 0; i < 8; i++) {
        sprintf((char *)0x1F800000, D_8006E674, lever[i]);
        func_8004AD28((D_80072600[i].x + 0x2C) * 8, (D_80072600[i].y + 0xC) * 8, (char *)0x1F800000, (lever[i] != 0) * 2);
    }

    bits = D_801C2128[0] & 0xFA;
    for (i = 0; i < 3; i++) {
        on = (bits & D_800725E8[i]) > 0;
        sprintf((char *)0x1F800000, D_8006E674, on);
        func_8004AD28((i % 3 + 0x17) * 8, (i / 3 + 0x10) * 8, (char *)0x1F800000, on * 2);
    }
    on = (D_801C2128[0] >> 11) & 1;
    sprintf((char *)0x1F800000, D_8006E674, on);
    func_8004AD28(0xC8, 0x50, (char *)0x1F800000, on * 2);

    bits = D_801C2128[1] & 0xFA;
    for (i = 0; i < 3; i++) {
        on = (bits & D_800725E8[i]) > 0;
        sprintf((char *)0x1F800000, D_8006E674, on);
        func_8004AD28((i % 3 + 0x2B) * 8, (i / 3 + 0x10) * 8, (char *)0x1F800000, on * 2);
    }
    on = (D_801C2128[1] >> 11) & 1;
    sprintf((char *)0x1F800000, D_8006E674, on);
    func_8004AD28(0x168, 0x50, (char *)0x1F800000, on * 2);

    if ((D_801C2128[0] & 0x880) == 0x880) {
        D_801711D4->state[0]--;
        for (i = 1; i < 7; i++) {
            D_801711D4->state[i] = 0;
        }
    }
}
