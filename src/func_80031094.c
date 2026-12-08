#include "game.h"
#include "psyq.h"

void func_80031094(MATRIX *dst) {
    s32 *d = (s32 *)dst;
    s32 *s = (s32 *)D_801C1218;
    s32 i;

    for (i = 8; i != 0; i--) {
        *d++ = *s++;
    }
}
