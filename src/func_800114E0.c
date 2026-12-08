#include "game.h"

extern s32 D_801C1208;

void func_80020C38(void);
void func_8001026C(PlayerState *p);

void func_800114E0(PlayerState *p) {
    u32 flags;

    if (!(D_801C1208 & 3)) {
        p->unk_24 = 4;
        p->unk_25 = 0;
        func_80020C38();
        p->flags |= 1;
        func_8001026C(p);
        flags = p->flags;
        flags &= ~4;
        flags &= ~0x80;
        p->flags = flags;
    }
}
