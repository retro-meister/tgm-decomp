#include "common.h"

extern u8 D_801C007A;
extern u16 D_80179474;
extern u16 D_8017976C;
extern s32 D_801C42A8;

s32 func_8006DA14(void *buf, s32 a, s32 b);

void func_80020C38(void) {
    u32 i;
    s32 *buf;
    s32 v;

    D_801C007A = 1;
    v = D_80179474 + D_8017976C + D_801C42A8;
    buf = (s32 *)0x1F800000;
    buf[1] = v;
    buf[0] = v;
    for (i = 0; i < 10; i++) {
        if (func_8006DA14(buf, 8, 0x30) == 8) {
            break;
        }
    }
    D_801C007A = 0;
}
