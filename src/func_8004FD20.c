#include "game.h"

void func_8004FD20(char *buf, u32 value, s32 len) {
    s32 i;
    s32 d;
    buf[len] = 0;
    for (i = len - 1; i >= 0; i--) {
        d = value % 16;
        if (d < 10) {
            buf[i] = d + '0';
        } else {
            buf[i] = d + 'A' - 10;
        }
        value /= 16;
    }
}
