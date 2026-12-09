#include "game.h"

extern u8 D_80079E88[][4][4][4];

void func_80019470(PlayerState *p) {
    s32 type;
    s16 x;
    s32 rot;
    s16 y;
    s32 i;
    s32 j;
    u32 tmp;

    if (p->unk_9C & 0x400) {
        return;
    }
    type = p->unk_9C & 0xF;
    x = p->x.w.hi;
    rot = (s16)p->unk_9E;
    y = p->y.w.hi;
    i = 0;
    if ((p->unk_9C & 0xF0) == 0x50) {
        x -= 2;
        y += 1;
        for (; i < 8; i++) {
            if (y - i < 22) {
                for (j = 0; j < 8; j++) {
                    if (D_80079E88[type][i / 2][rot][j / 2] != 0) {
                        p->field[y - i][x + j] = p->unk_9C;
                        if (p->unk_9C & 0x100) {
                            p->field[y - i][x + j] |= 0x100;
                            tmp = p->unk_9C;
                            p->field[y - i][x + j] |= tmp & 0xF800;
                        }
                    }
                }
            }
        }
    } else {
        for (; i < 4; i++) {
            if (y - i < 22) {
                for (j = 0; j < 4; j++) {
                    if (D_80079E88[type][i][rot][j] != 0) {
                        p->field[y - i][x + j] = p->unk_9C;
                        if (p->unk_9C & 0x100) {
                            p->field[y - i][x + j] |= 0x100;
                            tmp = p->unk_9C;
                            p->field[y - i][x + j] |= tmp & 0xF800;
                        }
                    }
                }
            }
        }
    }
    p->unk_9C |= 0x400;
}
