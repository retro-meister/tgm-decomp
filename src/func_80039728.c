#include "game.h"

s32 func_80039728(u8 type, u8 arg, s16 timer)
{
    if (D_801C0158.active == 0) {
        D_801C0158.active = 1;
        D_801C0158.step = 0;
        D_801C0158.type = type;
        D_801C0158.arg = arg;
        D_801C0158.unk_08[0] = timer;
        return 0;
    }
    return 1;
}
