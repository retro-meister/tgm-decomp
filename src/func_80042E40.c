#include "game.h"

typedef struct {
    u16 id;
    u8 unk_02;
    u8 unk_03;
    s32 unk_04;
} SpawnEntry;

extern SpawnEntry *D_800746B4[];

void func_8004AD28(u16 id, u8 arg1, s32 arg2, s32 arg3);

void func_80042E40(void) {
    SpawnEntry *e;

    for (e = D_800746B4[D_801C0068.region]; e->id != 0xFFFF; e++) {
        func_8004AD28(e->id, e->unk_02, e->unk_04, e->unk_03 & 0xF);
    }
}
