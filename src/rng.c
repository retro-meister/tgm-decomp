#include "game.h"
s16 D_801C1204;

void func_8004F724(s32 arg0);
void func_80051620(void);
void func_80051578(void);
void func_8004FD6C(void);
void func_8004F090(void);
void func_8001A0FC(void);
void func_80051738(void (*fn)(void), s32 arg1);
void func_8001DB70(void);
void func_8001DA04(void);
void func_80060D2C(s32 x, s32 y);
void func_8001E7E4(void);

void func_8001AAE8(void);

void func_8001ABDC(void);
void func_8001AC1C();
void func_8001B1B4();
void func_8001B3B8();

void (*D_800721F8[])(void) = { func_8001ABDC };

void (*D_800721FC[])(void) = { func_8001AC1C, func_8001B1B4, func_8001B3B8 };

s32 rng_step(s32 *seed, s32 advance) {
    s32 val = *seed;
    val *= 0x41C64E6D;
    val += 12345;
    if (advance != 0) {
        *seed = val;
    }
    return (val >> 10) & 0x7FFF;
}

void func_8001A9E4(void) {
    PlayerState *p1;
    PlayerState *p2;

    func_8001AAE8();
    func_8004F724(1);
    func_80059000(1);
    while (1) {
        func_8004F724(1);
        D_80179474 = (u16)(D_80179474 + 1) + func_80055F1C();
        D_801C1208 = D_801C005C;
        p1 = &D_80176938[0];
        p2 = &D_80176938[1];
        if (!(p1->flags & 1) && !(p2->flags & 1)) {
            D_801C1208 = D_801C005C &= ~2;
        }
        func_80051620();
        D_800721F8[D_80172300.unk_00]();
    }
}

void func_8001AAE8(void) {
    func_80051578();
    func_8004FD6C();
    func_8004F090();
    func_8001A0FC();
    func_80051738(func_8001DB70, 0);
    func_80051738(func_8001DA04, 0);
    *(s32 *)&D_80172300 = 0;
    D_80172300.unk_0C = 0;
    D_80172300.unk_10 = 0;
    D_80172300.unk_14 = 0;
    D_80172300.unk_22 = 0;
    D_80172300.unk_20 = 0;
    func_80060D2C(160, 120);
    func_8001E7E4();
    if ((D_801C1204 >> 2) & 1) {
        D_801C005C |= 0x100;
    } else {
        D_801C005C &= ~0x100;
    }
    D_801C005C |= 0x800;
    D_801C005C &= ~0x2000;
    D_801C005C &= ~0x20;
    D_801C005C &= ~1;
}

void func_8001ABDC(void) {
    D_800721FC[D_80172300.unk_01]();
}
