#include "game.h"

s32 func_8006DAD0(void *buf, s32 size, s32 addr);

void func_800434BC(void) {
    u32 i;
    s32 *buf;

    i = 0;
    buf = (s32 *)0x1F800000;
    D_801C0068.unk_12 = 1;
    while (1) {
        func_8006DAD0(&buf[0], 8, 0x10);
        if (buf[0] == buf[1]) {
            D_80172378.unk_10 = buf[0];
            break;
        }
        if (++i >= 10) {
            D_80172378.unk_10 = 0;
            break;
        }
    }

    i = 0;
    while (1) {
        func_8006DAD0(&buf[2], 8, 0x18);
        if (buf[2] == buf[3]) {
            D_80172378.unk_14 = buf[2];
            break;
        }
        if (++i >= 10) {
            D_80172378.unk_14 = 0;
            break;
        }
    }

    i = 0;
    while (1) {
        func_8006DAD0(&buf[4], 8, 0x20);
        if (buf[4] == buf[5]) {
            D_80172378.unk_18 = buf[4];
            break;
        }
        if (++i >= 10) {
            D_80172378.unk_18 = 0;
            break;
        }
    }

    D_801C0068.unk_12 = 0;
}
