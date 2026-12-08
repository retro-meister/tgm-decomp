#include "game.h"

typedef struct {
    s32 unk_00;
    u8 pad_04[0x08];
    u8 unk_0C;
    u8 pad_0D[0x03];
    u8 unk_10;
    u8 pad_11[0x03];
    s32 unk_14;
    u8 pad_18[0x08];
    s16 unk_20;
    s16 unk_22;
} SceneState;

extern SceneState D_80172300;

void func_80051578(void);
void func_8004FD6C(void);
void func_8004F090(void);
void func_8001A0FC(void);
void func_80051738(void (*fn)(void), s32 arg1);
void func_8001DB70(void);
void func_8001DA04(void);
void func_80060D2C(s32 x, s32 y);
void func_8001E7E4(void);

void func_8001AAE8(void) {
    func_80051578();
    func_8004FD6C();
    func_8004F090();
    func_8001A0FC();
    func_80051738(func_8001DB70, 0);
    func_80051738(func_8001DA04, 0);
    D_80172300.unk_00 = 0;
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
