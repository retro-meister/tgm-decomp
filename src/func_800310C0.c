#include "game.h"


void func_800310C0(void) {
    s32 *src = (s32 *)D_801C1218;
    s32 *dst = (s32 *)&D_80185848->stack[D_80185848->sp];
    s32 i;

    for (i = 8; i != 0; i--) {
        *dst++ = *src++;
    }
    D_80185848->sp++;
}
