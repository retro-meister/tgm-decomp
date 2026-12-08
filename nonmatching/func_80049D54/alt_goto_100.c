#include "game.h"

s32 func_80049D54(PlayerState *p) {
    s32 *sp = (s32 *)0x1F800000;
    s32 moved = 0;

    for (sp[0] = 1; sp[0] < 22; sp[0]++) {
        sp[1] = 1;
    loop_x:
        if (p->field[sp[0]][sp[1]] == 0) {
            sp[2] = sp[0] + 1;
        loop_y2:
            if (sp[2] < 22) {
                if (p->field[sp[2]][sp[1]] != 0) {
                    p->field[sp[0]][sp[1]] = p->field[sp[2]][sp[1]];
                    moved = 1;
                    p->field[sp[2]][sp[1]] = 0;
                } else {
                    sp[2]++;
                    goto loop_y2;
                }
            }
        }
        sp[1]++;
        if (sp[1] < 11) {
            goto loop_x;
        }
    }
    return moved;
}
