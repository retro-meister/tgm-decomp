#include "game.h"

extern u16 D_801795AC;
extern s32 **D_80176890;

void func_8004FE30(s32 *p) {
    p[0] = 0;
    p[1] = 0;
    D_801795AC++;
    *--D_80176890 = p;
}
