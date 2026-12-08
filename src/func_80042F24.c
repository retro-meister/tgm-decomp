#include "game.h"

void func_8006DAD0(u32 *buf, s32 size, s32 offset);

void func_80042F24(void) {
    u32 *buf = (u32 *)0x1F800000;
    s32 i;
    D_801C0068.unk_12 = 1;
    for (i = 0; i < 0x200; i++) {
        func_8006DAD0(buf, 4, i * 4);
    }
    D_801C0068.unk_12 = 0;
}
