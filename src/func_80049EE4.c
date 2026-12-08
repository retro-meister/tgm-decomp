#include "common.h"

typedef struct {
    u8 pad_00[0xAB];
    u8 unk_AB;
} Unk_80049EE4;

extern u8 D_800748DC[];

s32 func_80049EE4(Unk_80049EE4 *p) {
    s32 i;

    for (i = 0; i < 6; i++) {
        if (D_800748DC[i] == p->unk_AB) {
            return 1;
        }
    }
    return 0;
}
