#include "game.h"

extern u8 D_80079E88[][4][4][4];

s32 func_80018F7C(PlayerState *p, s16 x, s16 y, s16 rot) {
    s16 type;
    s32 i;
    s32 j;

    type = p->unk_9C & 0xF;
    if ((p->unk_9C & 0xF0) == 0x50) {
        x -= 2;
        y++;
        for (i = 0; i < 8; i++) {
            if (y - i < 22) {
                for (j = 0; j < 8; j++) {
                    if (D_80079E88[type][i / 2][rot][j / 2] != 0 && p->field[y - i][x + j] != 0) {
                        return 1;
                    }
                }
            }
        }
        return 0;
    }
    for (i = 0; i < 4; i++) {
        if (y - i < 22) {
            for (j = 0; j < 4; j++) {
                if (D_80079E88[type][i][rot][j] != 0 && p->field[y - i][x + j] != 0) {
                    return 1;
                }
            }
        }
    }
    return 0;
}
