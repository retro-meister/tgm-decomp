#include "game.h"

void func_80048ECC(u8 arg0);
Object *func_8004FDF4(void);

void func_8001A6E4(PlayerState *p, u8 col, u8 row, u32 lines) {
    s32 i;
    s32 j;
    s32 y;
    s32 x;
    Object *o;

    for (i = 1; i < 21; i++) {
        for (j = 1; j < 11; j++) {
            p->field[i][j] &= ~0x100;
        }
    }
    p->unk_9A &= ~0x100;
    func_80048ECC(p->unk_34);
    for (y = 1; y < 21; y++) {
        if (lines & (1 << y)) {
            for (x = 1; x < 11; x++) {
                if (y != row || x != col) {
                    p->field[y][x] = (p->field[y][x] & ~0xF) | 1;
                }
            }
        }
    }
    o = func_8004FDF4();
    if (o != NULL) {
        o->active = 1;
        o->type = 1;
        o->arg = p->unk_98;
        o->unk_AA = col;
        o->unk_AE = row;
        o->owner = p;
    }
    p->unk_36 = col;
    p->unk_37 = row;
}
