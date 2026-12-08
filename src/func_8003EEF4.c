#include "game.h"

extern s16 D_801C5C00[];
extern s32 D_8013C708[];

void func_8003EFD8(s32 i);
s16 func_80068DD4(char *name, s32 mode);
s16 func_80069504(void *buf, s32 fd);
void func_800696B4(s32 arg0);

s32 func_8003EEF4(s32 i, char *name, void *buf, s32 arg3) {
    s32 fd;
    s16 ret;
    s32 retry;

    D_8013C708[i] = arg3;
    retry = 3;
    do {
        func_8003EFD8(i);
        fd = func_80068DD4(name, -1);
        if (fd >= 0) {
            if (func_80069504(buf, fd) != fd) {
                fd = -1;
            }
            func_800696B4(1);
        }
        D_801C5C00[i] = fd;
        ret = fd;
    } while (ret < 0 && retry-- > 0);
    return ret < 0;
}
