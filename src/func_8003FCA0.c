#include "game.h"

typedef struct {
    s32 w[8];
} Block32;

extern Block32 D_80172820[0x200];
extern u8 D_801C007A;

void func_8003FCA0(void) {
    Block32 *src = (Block32 *)0x1F3F8000;
    s32 i;

    for (i = 0; i < 0x200; i++) {
        D_80172820[i] = src[i];
    }
    if (D_801C007A == 0) {
        ((void (*)(s32, s32))0x1FB80000)(0, 0);
    }
}
