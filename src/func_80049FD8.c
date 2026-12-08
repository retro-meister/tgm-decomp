#include "common.h"

typedef struct {
    u8 pad_00[0xAB];
    u8 unk_AB;
} Unk_80049FD8;

extern u8 D_800748F4[];

s32 func_80049FD8(Unk_80049FD8 *p) {
    s32 i;

    for (i = 0; i < 3; i++) {
        if (D_800748F4[i] == p->unk_AB) {
            return 1;
        }
    }
    return 0;
}
