#include "common.h"

extern u8 D_801C007A;
extern s32 D_80172388;
extern s32 D_8017238C;
extern s32 D_80172390;

s32 func_8006DA14(void *buf, s32 size, s32 offset);

void func_80020B34(void) {
    u32 i;
    s32 *buf;

    D_801C007A = 1;
    buf = (s32 *)0x1F800200;
    buf[1] = D_80172388;
    buf[0] = D_80172388;
    for (i = 0; i < 10; i++) {
        if (func_8006DA14(buf, 8, 0x10) == 8) {
            break;
        }
    }
    buf[1] = D_8017238C;
    buf[0] = D_8017238C;
    for (i = 0; i < 10; i++) {
        if (func_8006DA14(buf, 8, 0x18) == 8) {
            break;
        }
    }
    buf[1] = D_80172390;
    buf[0] = D_80172390;
    for (i = 0; i < 10; i++) {
        if (func_8006DA14(buf, 8, 0x20) == 8) {
            break;
        }
    }
    D_801C007A = 0;
}
