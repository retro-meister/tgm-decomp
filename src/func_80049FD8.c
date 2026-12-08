#include "game.h"

extern u8 D_800748F4[];

s32 func_80049FD8(PlayerState *p) {
    s32 i;

    for (i = 0; i < 3; i++) {
        if (D_800748F4[i] == p->unk_AB) {
            return 1;
        }
    }
    return 0;
}
