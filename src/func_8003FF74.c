#include "game.h"

typedef struct {
    s16 state;
    u8 pad_02[6];
    s32 *dst;
    u8 pad_0C[4];
    char *filename;
    s32 fd;
} FileLoader;

void func_8004AD28(s32 x, s32 y, char *str, s32 color);
s32 func_8006369C(char *name, s32 mode, s32 arg2);
void func_800636BC(s32 fd);
s32 func_800636CC(s32 fd, void *buf, s32 size);

extern char D_8006F89C[];

void func_8003FF74(FileLoader *arg0) {
    s32 len;
    s32 *dst;
    s32 *src;

    switch (arg0->state) {
    case 1:
        if (arg0->fd != 0) {
            func_800636BC(arg0->fd);
            arg0->fd = 0;
        }
        strcpy((char *)0x1F800000, arg0->filename);
        arg0->fd = func_8006369C((char *)0x1F800000, 0, 0);
        if (arg0->fd == -1) {
            func_8004AD28(0x96, 0x1E, D_8006F89C, 2);
            return;
        }
        arg0->state = 2;
        return;
    case 2:
        if ((len = func_800636CC(arg0->fd, (void *)0x807F0000, 0x8000)) == 0) {
            func_800636BC(arg0->fd);
            arg0->fd = 0;
            arg0->state = 3;
            return;
        } else {
            s32 i;
            dst = arg0->dst;
            src = (s32 *)0x807F0000;
            for (i = len; i > 0; i -= 4) {
                *dst++ = *src++;
            }
            arg0->dst = dst;
            return;
        }
    }
}
