#include "common.h"

typedef struct {
    u8 pad_00[0x24];
    u8 unk_24;
    u8 unk_25;
    u8 pad_26[0x0A];
    u32 flags;
} PlayerState;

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
