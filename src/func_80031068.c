#include "common.h"

extern s32 *D_801C1200;

void func_80031068(s32 *arg0) {
    s32 *src;
    s32 i;

    src = D_801C1200;
    for (i = 8; i != 0; i--) {
        *arg0++ = *src++;
    }
}
