#include "game.h"

typedef struct {
    s32 w[8];
} Block32;

extern Block32 D_80172820[0x200];

void func_8003FCA0(void) {
    Block32 *src = (Block32 *)0x1F3F8000;
    s32 i;

    for (i = 0; i < 0x200; i++) {
        D_80172820[i] = src[i];
    }
    if (D_801C0068.unk_12 == 0) {
        ((void (*)(s32, s32))0x1FB80000)(0, 0);
    }
}
