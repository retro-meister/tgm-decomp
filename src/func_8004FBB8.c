#include "game.h"

void func_8004FBB8(char *buf, s32 val, s32 len) {
    s32 neg;
    s32 i;

    neg = 0;
    if (val < 0) {
        val = -val;
        neg = 1;
    }
    buf[len] = 0;
    for (i = len - 1; i >= 0; i--) {
        if (i == len - 1 || val != 0) {
            buf[i] = val % 10 + '0';
        } else if (neg) {
            neg = 0;
            buf[i] = '-';
        } else {
            buf[i] = ' ';
        }
        val /= 10;
    }
}
