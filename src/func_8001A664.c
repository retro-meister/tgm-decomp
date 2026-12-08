#include "common.h"

typedef struct {
    u8 pad_00[0x34];
    u8 unk_34;
} PlayerState;

extern s32 D_801C1208;
extern char D_8006E00C[];

s32 func_8001A4C0(PlayerState *p);
s32 sprintf(char *buf, const char *fmt, ...);
void func_8004AD28(s32 x, s32 y, char *str, s32 arg3);

void func_8001A664(PlayerState *p) {
    s32 n = func_8001A4C0(p);
    s32 x;

    if (n >= 5) {
        sprintf((char *)0x1F800000, D_8006E00C, n);
        x = 0x70;
        if (D_801C1208 & 0x100) {
            x = 0xA;
            if (p->unk_34 != 0) {
                x = 0xD6;
            }
        }
        func_8004AD28(x, 0x96, (char *)0x1F800000, 0xE);
    }
}
