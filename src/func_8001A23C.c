#include "game.h"

extern u8 D_80073D38[10][19];

s32 func_80055F1C(void);

s32 func_8001A23C(PlayerState *p) {
    s32 level = 9;
    s32 sum;
    s32 r;
    s32 i;

    if (p->unk_54 < 18000) {
        level = p->unk_54 / 1800;
    }
    sum = 0;
    r = func_80055F1C() % 180;
    i = 0;
    while (1) {
        sum += D_80073D38[level][i];
        if (sum >= r) {
            break;
        }
        i++;
        if (i >= 18) {
            i = 17;
            break;
        }
    }
    return i;
}
