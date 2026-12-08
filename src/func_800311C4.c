#include "game.h"

extern MATRIX *D_801C1200;

void func_800311C4(s16 *scale, MATRIX *m)
{
    s32 *src = (s32 *)D_801C1200;
    s32 *dst = (s32 *)m;
    s32 i;

    for (i = 8; i != 0; i--) {
        *dst++ = *src++;
    }
    m->m[0][0] = *scale++;
    m->m[1][1] = *scale++;
    m->m[2][2] = *scale;
}
