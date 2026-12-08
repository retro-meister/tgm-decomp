#include "game.h"

extern u8 D_801C007A;
extern u16 D_80179474;

void func_8006DAD0(u32 *buf, s32 size, s32 offset);
u16 func_80055F1C(void);

void func_800432BC(void) {
    u32 retry = 0;
    u32 *buf = (u32 *)0x1F800000;

    D_801C007A = 1;
    for (;;) {
        func_8006DAD0(buf, 8, 0x30);
        if (buf[0] == buf[1]) {
            D_80179474 = buf[0];
            break;
        }
        if (++retry >= 100) {
            D_80179474 = func_80055F1C();
            break;
        }
    }
    D_801C007A = 0;
}
