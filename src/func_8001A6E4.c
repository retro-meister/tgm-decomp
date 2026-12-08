#include "common.h"

typedef struct {
    u8 pad_00[0x34];
    u8 unk_34;
    u8 pad_35;
    u8 unk_36;
    u8 unk_37;
    u8 pad_38[0x60];
    u8 unk_98;
    u8 pad_99;
    u16 unk_9A;
    u8 pad_9C[0x20];
    s16 field[22][12];
} PlayerState;

typedef struct {
    u8 active;
    u8 unk_01;
    u8 type;
    u8 arg;
    u8 pad_04[0xA6];
    s16 unk_AA;
    u8 pad_AC[2];
    s16 unk_AE;
    u8 pad_B0[8];
    PlayerState *player;
} Obj;

void func_80048ECC(u8 arg0);
Obj *func_8004FDF4(void);

void func_8001A6E4(PlayerState *p, u8 col, u8 row, u32 lines) {
    s32 i;
    s32 j;
    s32 y;
    s32 x;
    Obj *o;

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
        o->player = p;
    }
    p->unk_36 = col;
    p->unk_37 = row;
}
