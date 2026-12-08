#include "game.h"

typedef struct {
    s32 unk_00[5];
} NvEntry;

s32 func_80055E9C(void *a, void *b, s32 size);
s32 func_8006DAD0(void *buf, s32 size, s32 addr);

extern NvEntry D_80170330[3];

void func_80044F94(void) {
    s32 retry;
    s32 i;
    NvEntry *buf;

    buf = (NvEntry *)0x1F800000;
    D_801C0068.unk_12 = 1;
    for (retry = 0; retry < 10; retry++) {
        if (func_8006DAD0(buf, 0x78, 0x58) == 0x78) {
            break;
        }
    }
    for (i = 0; i < 3; i++) {
        if (func_80055E9C(&buf[i], &buf[i + 3], 0x14) == 0) {
            D_80170330[i] = buf[i];
        }
    }
    D_801C0068.unk_12 = 0;
}
