#include "game.h"

void func_800434BC(void);
s32 func_8006DAD0(void *buf, s32 size, s32 addr);

extern s32 D_801711D8;
extern s32 D_80179778;
extern s32 D_801C0150;
extern s32 D_801C42A8;

void func_80043358(void) {
    u32 i;
    s32 *buf;

    i = 0;
    buf = (s32 *)0x1F800000;
    D_801C0068.unk_12 = 1;
    while (1) {
        func_8006DAD0(&buf[0], 8, 0x40);
        if (buf[0] == buf[1]) {
            D_801711D8 = buf[0];
            break;
        }
        if (++i >= 100) {
            D_801711D8 = 0;
            break;
        }
    }

    i = 0;
    while (1) {
        func_8006DAD0(&buf[2], 8, 0x38);
        if (buf[2] == buf[3]) {
            D_801C42A8 = buf[2];
            break;
        }
        if (++i >= 100) {
            D_801C42A8 = 0;
            break;
        }
    }

    i = 0;
    while (1) {
        func_8006DAD0(&buf[0], 8, 0x50);
        if (buf[0] == buf[1]) {
            D_801C0150 = buf[0];
            break;
        }
        if (++i >= 100) {
            D_801C0150 = 0;
            break;
        }
    }

    i = 0;
    while (1) {
        func_8006DAD0(&buf[2], 8, 0x48);
        if (buf[2] == buf[3]) {
            D_80179778 = buf[2];
            break;
        }
        if (++i >= 100) {
            D_80179778 = 0;
            break;
        }
    }

    func_800434BC();
    D_801C0068.unk_12 = 0;
}
