#include "game.h"

extern u16 D_80073DF8[];
extern u16 D_80073E10[];
extern u16 D_80073E24[];
extern u16 D_80073E48[];
extern u16 D_80073E58[];
extern u16 D_80073E68[];
extern char D_8006DDE8[];
extern char D_8006DDF4[];
extern char D_8006DE00[];
extern char D_8006DE0C[];
extern char D_8006DE18[];
extern char D_8006DE24[];

void func_8004AD28(s32 x, s32 y, char *str, s32 color);

void func_8001085C(PlayerState *p) {
    s32 id;
    s32 c;
    s32 x;

    id = p->unk_34;
    switch ((D_801859F0 >> 8) & 3) {
    case 0:
    case 2:
        c = 0;
        break;
    case 1:
        c = id;
        break;
    }
    if ((D_801859F0 & 0x1F) == 0x11 || D_80172378.credits[c] != 0) {
        x = D_801C2120[id] & 0xF0FA;
        if (x != 0) {
            if (x == D_80073DF8[D_80172328[0][id]]) {
                D_80172328[0][id]++;
            } else {
                D_80172328[0][id] = 0;
            }
        }
        if (D_80073DF8[D_80172328[0][id]] == 0xFFFF) {
            D_801C005C |= 0x10000;
        }
        x = D_801C2120[id] & 0xF0FA;
        if (x != 0) {
            if (x == D_80073E10[D_80172328[1][id]]) {
                D_80172328[1][id]++;
            } else {
                D_80172328[1][id] = 0;
            }
        }
        if (D_80073E10[D_80172328[1][id]] == 0xFFFF) {
            D_801C005C |= 0x40000;
        }
        if (D_801C0068.region != 2) {
            x = D_801C2120[id] & 0xF0FA;
            if (x != 0) {
                if (x == D_80073E24[D_80172328[2][id]]) {
                    D_80172328[2][id]++;
                } else {
                    D_80172328[2][id] = 0;
                }
            }
            if (D_80073E24[D_80172328[2][id]] == 0xFFFF) {
                D_801C005C |= 0x80000;
            }
        }
        x = D_801C2120[id] & 0xF0FA;
        if (x != 0) {
            if (x == D_80073E48[D_80172328[3][id]]) {
                D_80172328[3][id]++;
            } else {
                D_80172328[3][id] = 0;
            }
        }
        if (D_80073E48[D_80172328[3][id]] == 0xFFFF) {
            D_801C005C |= 0x100000;
        }
        x = D_801C2120[id] & 0xF0FA;
        if (x != 0) {
            if (x == D_80073E58[D_80172328[4][id]]) {
                D_80172328[4][id]++;
            } else {
                D_80172328[4][id] = 0;
            }
        }
        if (D_80073E58[D_80172328[4][id]] == 0xFFFF) {
            D_801C005C |= 0x200000;
        }
        x = D_801C2120[id] & 0xF0FA;
        if (x != 0) {
            if (x == D_80073E68[D_80172328[5][id]]) {
                D_80172328[5][id]++;
            } else {
                D_80172328[5][id] = 0;
            }
        }
        if (D_80073E68[D_80172328[5][id]] == 0xFFFF) {
            D_801C005C |= 0x800000;
        }
    }
    x = 0x14;
    if (id != 0) {
        x = 0xE0;
    }
    if (D_801C1208 & 0x10000) {
        func_8004AD28(x, 0x88, D_8006DDE8, 2);
    }
    if (D_801C1208 & 0x40000) {
        func_8004AD28(x, 0x90, D_8006DDF4, 2);
    }
    if (D_801C1208 & 0x80000) {
        func_8004AD28(x, 0x98, D_8006DE00, 2);
    }
    if (D_801C1208 & 0x100000) {
        func_8004AD28(x, 0xA0, D_8006DE0C, 2);
    }
    if (D_801C1208 & 0x200000) {
        func_8004AD28(x, 0xA8, D_8006DE18, 2);
    }
    if (D_801C1208 & 0x800000) {
        func_8004AD28(x, 0xB0, D_8006DE24, 2);
    }
}
