#include "game.h"

extern u8 D_800748DC[];

s32 func_80049EE4(PlayerState *p) {
    s32 i;

    for (i = 0; i < 6; i++) {
        if (D_800748DC[i] == p->unk_AB) {
            return 1;
        }
    }
    return 0;
}
