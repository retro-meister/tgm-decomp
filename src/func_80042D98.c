#include "game.h"

typedef struct {
    u16 x;
    u8 y;
    u8 attr;
    char *str;
} TextEntry;

extern TextEntry *D_8007468C[2][8];

void func_8004AD28(s32 x, s32 y, char *str, s32 arg3);

void func_80042D98(void) {
    TextEntry *e;

    e = *(D_8007468C[0] + D_801C0068.region);
    if (*(u8 *)0x1FBFFFFE & 1) {
        e = *(D_8007468C[1] + D_801C0068.region);
    }
    while (e->x != 0xFFFF) {
        func_8004AD28(e->x, e->y, e->str, e->attr & 0xF);
        e++;
    }
}
