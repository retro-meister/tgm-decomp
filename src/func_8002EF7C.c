#include "game.h"

extern u8 D_801C007A;
extern s32 D_801711D8;
extern s32 D_801C42A8;

s32 func_8006DA14(void *buf, s32 size, s32 addr);

void func_8002EF7C(void) {
    u32 i;

    D_801C007A = 1;
    for (i = 0; i < 3; i++) {
        if (func_8006DA14(&D_801711D8, 4, 0x40) == 4) {
            break;
        }
    }
    for (i = 0; i < 3; i++) {
        if (func_8006DA14(&D_801711D8, 4, 0x44) == 4) {
            break;
        }
    }
    for (i = 0; i < 3; i++) {
        if (func_8006DA14(&D_801C42A8, 4, 0x38) == 4) {
            break;
        }
    }
    for (i = 0; i < 3; i++) {
        if (func_8006DA14(&D_801C42A8, 4, 0x3C) == 4) {
            break;
        }
    }
}
