#include "game.h"

void func_80043618(void);
void func_800434BC(void);
s32 func_8005610C(const char *a, const char *b, s32 n);
s32 func_8006DAD0(void *buf, s32 size, s32 addr);

extern s32 D_801711D8;
extern s32 D_80179778;
extern s32 D_801C0150;
extern s32 D_801C42A8;

void func_80042F88(void) {
    u32 i;
    s32 *buf;
    char *id;

    i = 0;
    buf = (s32 *)0x1F800000;
    id = (char *)0x1F800038;
    D_801C0068.unk_12 = 1;
    while (1) {
        func_8006DAD0(id, 8, 0);
        if (func_8005610C(id, (char *)&buf[15], 4) == 0) {
            if (func_8005610C(id, (char *)0x1FBFFFF8, 4) != 0) {
                if (D_801C0068.region == 1 || D_801C0068.region == 3) {
                    D_801859F0 = 0xE9;
                } else {
                    D_801859F0 = 0xE0;
                }
                D_801C1204 = 0;
                func_80043618();
            }
            break;
        }
        if (++i >= 100) {
            if (D_801C0068.region == 1) {
                D_801859F0 = 0xE9;
            } else if (D_801C0068.region == 3) {
                D_801859F0 = 0xE9;
            } else {
                D_801859F0 = 0xE0;
            }
            D_801C1204 = 0;
            func_80043618();
            break;
        }
    }

    i = 0;
    while (1) {
        func_8006DAD0(&((s16 *)buf)[0], 4, 8);
        if (((s16 *)buf)[0] == ((s16 *)buf)[1]) {
            D_801859F0 = ((s16 *)buf)[0];
            break;
        }
        if (++i >= 100) {
            D_801859F0 = 0xE0;
            break;
        }
    }

    i = 0;
    while (1) {
        func_8006DAD0(&((s16 *)buf)[2], 4, 0xC);
        if ((u16)((s16 *)buf)[2] == (u16)((s16 *)buf)[3]) {
            D_801C1204 = ((s16 *)buf)[2];
            break;
        }
        if (++i >= 100) {
            D_801C1204 = 0;
            break;
        }
    }

    i = 0;
    while (1) {
        func_8006DAD0(&buf[8], 8, 0x30);
        if (buf[8] == buf[9]) {
            D_80179474 = buf[8];
            break;
        }
        if (++i >= 100) {
            D_80179474 = func_80055F1C();
            break;
        }
    }

    i = 0;
    while (1) {
        func_8006DAD0(&buf[10], 8, 0x40);
        if (buf[10] == buf[11]) {
            D_801711D8 = buf[10];
            break;
        }
        if (++i >= 100) {
            D_801711D8 = 0;
            break;
        }
    }

    i = 0;
    while (1) {
        func_8006DAD0(&buf[12], 8, 0x38);
        if (buf[12] == buf[13]) {
            D_801C42A8 = buf[12];
            break;
        }
        if (++i >= 100) {
            D_801C42A8 = 0;
            break;
        }
    }

    i = 0;
    while (1) {
        func_8006DAD0(&buf[10], 8, 0x50);
        if (buf[10] == buf[11]) {
            D_801C0150 = buf[10];
            break;
        }
        if (++i >= 100) {
            D_801C0150 = 0;
            break;
        }
    }

    i = 0;
    while (1) {
        func_8006DAD0(&buf[12], 8, 0x48);
        if (buf[12] == buf[13]) {
            D_80179778 = buf[12];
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
