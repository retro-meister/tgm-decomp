#include "game.h"

extern u8 D_801C007A;
extern u8 D_80170330[0x3C];

s32 func_8006DA14(void *buf, s32 size, s32 offset);

void func_80045088(void) {
    u32 i;
    s32 size;

    D_801C007A = 1;
    size = 0x3C;
    for (i = 0; i < 3; i++) {
        if (func_8006DA14(D_80170330, size, 0x58) == size) {
            break;
        }
    }
    for (i = 0; i < 3; i++) {
        if (func_8006DA14(D_80170330, size, 0x58 + size) == size) {
            break;
        }
    }
    D_801C007A = 0;
}
