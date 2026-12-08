#include "game.h"

extern char D_8006F850[];
extern char D_8006F868[];

s16 func_8003FE08(s32 arg0);

s16 func_8003FD9C(s32 arg0, u16 arg1) {
    sprintf((char *)0x1F800000, D_8006F850, arg1);
    sprintf((char *)0x1F800080, D_8006F868, arg1);
    return func_8003FE08(arg0);
}
