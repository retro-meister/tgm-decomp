#include "game.h"

extern void func_80031068(MATRIX *m);

void func_80031010(MATRIX *m)
{
    s32 *src;
    s32 *dst;
    s32 i;

    if (m == NULL) {
        func_80031068(D_801C1218);
    } else {
        src = (s32 *)m;
        dst = (s32 *)D_801C1218;
        for (i = 8; i != 0; i--) {
            *dst++ = *src++;
        }
    }
}
