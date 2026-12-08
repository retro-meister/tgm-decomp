#include "common.h"

typedef struct {
    u8 pad_00[0xAB];
    u8 unk_AB;
} Unk_80049F24;

extern u8 D_800748E4[];

s32 func_80049F24(Unk_80049F24 *p) {
    s32 i;

    for (i = 0; i < 13; i++) {
        if (D_800748E4[i] == p->unk_AB) {
            return 1;
        }
    }
    return 0;
}
