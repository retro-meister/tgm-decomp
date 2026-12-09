#include "game.h"

extern u32 D_80074B08[];
extern u32 D_80074AC4[];
extern u32 D_80074AE4[];
void func_80050090(u32 *, s32, s32);
void func_8004F2E4(u32, s32, u32 *, s32);
extern u8 D_80078BAC[];
extern u8 D_80078BCC[];
extern u8 D_80078BEC[];
extern u8 D_80078C0C[];
extern u8 D_80078C2C[];
extern u8 D_80078C4C[];
extern u8 D_80078C6C[];
extern u8 D_80078C8C[];
extern u8 D_80078CAC[];
extern u8 D_80078CCC[];
extern u8 D_80078CEC[];
extern u8 D_80078D0C[];
extern u8 D_80078D2C[];
extern u8 D_80078D4C[];
extern u8 D_80078D6C[];
extern u8 D_80078D8C[];
extern u8 D_80078DB0[];

void func_80051370(void) {
    func_80050090(D_80074B08, 0x3C0, 0x40);
    func_8004F2E4(0x43E, (s16)0, D_80074AC4, (s16)0x10);
    func_8004F2E4(0x47E, (s16)0, D_80074AE4, (s16)0x10);
}

void func_800513CC(void) {
    func_80050090(D_80078DB0, 0x3C0, 0);
    func_8004F2E4(0x3E, 0, D_80078BAC, 0x10);
    func_8004F2E4(0x7E, 0, D_80078BCC, 0x10);
    func_8004F2E4(0xBE, 0, D_80078BEC, 0x10);
    func_8004F2E4(0xFE, 0, D_80078C0C, 0x10);
    func_8004F2E4(0x13E, 0, D_80078C2C, 0x10);
    func_8004F2E4(0x17E, 0, D_80078C4C, 0x10);
    func_8004F2E4(0x1BE, 0, D_80078C6C, 0x10);
    func_8004F2E4(0x1FE, 0, D_80078C8C, 0x10);
    func_8004F2E4(0x23E, 0, D_80078CAC, 0x10);
    func_8004F2E4(0x27E, 0, D_80078CCC, 0x10);
    func_8004F2E4(0x2BE, 0, D_80078CEC, 0x10);
    func_8004F2E4(0x2FE, 0, D_80078D0C, 0x10);
    func_8004F2E4(0x33E, 0, D_80078D2C, 0x10);
    func_8004F2E4(0x37E, 0, D_80078D4C, 0x10);
    func_8004F2E4(0x3BE, 0, D_80078D6C, 0x10);
    func_8004F2E4(0x3FE, 0, D_80078D8C, 0x10);
}
