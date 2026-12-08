#include "game.h"

extern u8 D_80079E88[][4][4][4];

s32 func_80018F7C(PlayerState *p, s16 x, s16 y, s16 rot) {
    s32 type;
    s32 i;
    s32 j;
    s32 r;

    type = p->unk_9C & 0xF;
    if ((p->unk_9C & 0xF0) == 0x50) {
        x -= 2;
        i = 0;
        r = (s16)(y + 1);
    loop1:
        if (r < 22) {
            for (j = 0; j < 8; j++) {
                if (D_80079E88[type][i / 2][rot][j / 2] != 0 && p->field[r][x + j] != 0) {
                    return 1;
                }
            }
        }
        i++;
        r--;
        if (i < 8) goto loop1;
        return 0;
    }
    i = 0;
    r = y;
loop2:
    if (r < 22) {
        for (j = 0; j < 4; j++) {
            if (D_80079E88[type][i][rot][j] != 0 && p->field[r][x + j] != 0) {
                return 1;
            }
        }
    }
    i++;
    r--;
    if (i < 4) goto loop2;
    return 0;
}
