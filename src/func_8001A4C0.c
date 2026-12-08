#include "game.h"

s32 func_8001A4C0(PlayerState *p) {
    s32 count = 0;
    s32 x;
    s32 y;
    s32 n;

    for (y = 1; y < 21; y++) {
        for (x = 1, n = 0; x < 11; x++) {
            if (p->field[y][x] == 0) {
                n++;
            }
        }
        if (n == 1) {
            if (y < 10) {
                if (p->field[y][y] == 0) {
                    if (p->field[y + 1][y] != 0) {
                        count++;
                    }
                } else {
                    y = 22;
                }
            } else {
                n = 20 - y;
                if (p->field[y][n] == 0) {
                    if (p->field[y + 1][n] != 0) {
                        count++;
                    }
                } else {
                    y = 22;
                }
            }
        } else {
            y = 22;
        }
    }
    return count;
}
