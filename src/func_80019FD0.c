#include "game.h"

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
