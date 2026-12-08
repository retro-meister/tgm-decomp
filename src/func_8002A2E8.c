#include "game.h"

extern s16 D_80073CC4[];

typedef struct {
    u8 pad_00[0x62];
    u16 unk_62;
    u8 pad_64[2];
    u16 unk_66;
} Unk8002A2E8;

s32 func_8002A2E8(Unk8002A2E8 *p)
{
    s32 i;

    for (i = p->unk_66; i < 10; i++) {
        if (p->unk_62 >= D_80073CC4[i]) {
            return i + 1;
        }
    }
    return 0;
}
