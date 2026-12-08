#include "game.h"

typedef struct {
    u8 pad_00[0x30];
    u32 flags;
    u8 pad_34[0x44];
    s16 unk_78[4];
    s16 unk_80[4];
    s16 unk_88[4];
    s16 unk_90[4];
    u8 pad_98[0x13];
    u8 unk_AB;
} Player;

typedef struct {
    u8 state;
    u8 pad_01[0x40B];
    Player *player;
} PlayerTask;

void func_8004EDBC(PlayerTask *task);

s32 func_80049E64(PlayerTask *task) {
    Player *p = task->player;
    s32 i;

    if (D_801C1208 & 3) {
        return 1;
    }
    if (!(p->flags & 1) || (D_801C1208 & 0x40)) {
        for (i = 0; i < 3; i++) {
            p->unk_88[i] = 0;
            p->unk_78[i] = 0;
            p->unk_90[i] = 0;
            p->unk_80[i] = 0;
        }
        p->unk_AB = 0;
        func_8004EDBC(task);
        return 1;
    }
    return 0;
}
