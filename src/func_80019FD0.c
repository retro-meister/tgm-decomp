#include "common.h"

typedef struct {
    u8 pad_00[0x34];
    u8 unk_34;
    u8 pad_35[0x65];
    u16 unk_9A;
    u8 pad_9C[0x20];
    s16 field[22][12];
} PlayerState;

void func_80048ECC(u8 arg0);

void func_80019FD0(PlayerState *p) {
    s32 i;
    s32 j;

    for (i = 1; i < 21; i++) {
        for (j = 1; j < 11; j++) {
            p->field[i][j] &= ~0x100;
        }
    }
    p->unk_9A &= ~0x100;
    func_80048ECC(p->unk_34);
}
