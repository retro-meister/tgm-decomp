#include "game.h"

extern s16 D_80073CC4[];

s16 func_8002A33C(s16 level)
{
    if (level >= 10) {
        level = 9;
    }
    return D_80073CC4[level];
}
