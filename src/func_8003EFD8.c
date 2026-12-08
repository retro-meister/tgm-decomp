#include "game.h"

extern s16 D_801C5C00[];
void func_800689D4(s16 id);

void func_8003EFD8(s32 i) {
    if (D_801C5C00[i] >= 0) {
        func_800689D4(D_801C5C00[i]);
    }
    D_801C5C00[i] = -1;
}
