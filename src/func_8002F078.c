#include "game.h"

extern u8 D_801C007A;
extern s32 D_801C0150;
extern s32 D_80179778;

s32 func_8006DA14(void *buf, s32 size, s32 addr);

void func_8002F078(void) {
    u32 i;

    D_801C007A = 1;
    for (i = 0; i < 3; i++) {
        if (func_8006DA14(&D_801C0150, 4, 0x50) == 4) {
            break;
        }
    }
    for (i = 0; i < 3; i++) {
        if (func_8006DA14(&D_801C0150, 4, 0x54) == 4) {
            break;
        }
    }
    for (i = 0; i < 3; i++) {
        if (func_8006DA14(&D_80179778, 4, 0x48) == 4) {
            break;
        }
    }
    for (i = 0; i < 3; i++) {
        if (func_8006DA14(&D_80179778, 4, 0x4C) == 4) {
            break;
        }
    }
}
