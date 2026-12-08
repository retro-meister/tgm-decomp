#include "game.h"

typedef struct {
    u8 active;
    u8 unk_01;
    u8 type;
    u8 arg;
    u8 pad_04[0x04];
    s16 y;
    s16 x;
    s16 kind;
    u8 pad_0E[0xAA];
    PlayerState *owner;
} BlockObj;

extern u8 D_80079E88[][4][4][4];
void func_80048ECC(u8 arg0);

void func_80019740(PlayerState *p) {
    s32 type;
    s16 x;
    s32 rot;
    s16 y;
    s32 i;
    s32 j;
    BlockObj *o;

    if ((u16)p->unk_9C >> 11) {
        func_80048ECC(p->unk_34);
    }
    func_8003F028(0, 2, -1);
    type = p->unk_9C & 0xF;
    x = p->unk_A2;
    rot = (s16)p->unk_9E;
    y = p->unk_A6;
    i = 0;
    if ((p->unk_9C & 0xF0) == 0x50) {
        x -= 2;
        y += 1;
        for (; i < 4; i++) {
            for (j = 0; j < 4; j++) {
                if (D_80079E88[type][i][rot][j] != 0) {
                    o = (BlockObj *)func_8004FDF4();
                    if (o != NULL) {
                        o->active = 1;
                        o->type = 0;
                        o->arg = 1;
                        o->y = y - i * 2;
                        o->x = x + j * 2;
                        o->kind = type;
                        o->owner = p;
                    }
                }
            }
        }
    } else {
        for (; i < 4; i++) {
            for (j = 0; j < 4; j++) {
                if (D_80079E88[type][i][rot][j] != 0) {
                    o = (BlockObj *)func_8004FDF4();
                    if (o != NULL) {
                        o->active = 1;
                        o->y = y - i;
                        o->type = 0;
                        o->arg = 0;
                        o->x = x + j;
                        o->kind = type;
                        o->owner = p;
                    }
                }
            }
        }
    }
    p->unk_9C &= ~0x50;
    p->unk_9C |= 0x400;
}
