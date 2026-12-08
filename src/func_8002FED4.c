#include "game.h"

extern u16 D_801C1210[2];
extern u16 D_801C2120[2];
extern char D_8006EFB8[];
extern char D_8006EFD0[];
extern char D_8006EFE0[];

void func_8004F724(s32 arg0);
void func_8004AD28(s32 x, s32 y, char *str, s32 color);

s32 func_8002FED4(s32 value) {
    do {
        func_8004F724(1);
        if ((D_801C1210[0] & 0x8000) && value > 0) {
            value--;
        }
        if ((D_801C1210[0] & 0x2000) && value < 7) {
            value++;
        }
        func_8004AD28(0x48, 0x30, D_8006EFB8, 1);
        func_8004AD28(0x68, 0x70, D_8006EFD0, 5);
        sprintf((char *)0x1F800000, D_8006EFE0, value);
        func_8004AD28(0xD0, 0x70, (char *)0x1F800000, 0);
    } while (!(D_801C2120[0] & 0x60));
    return value;
}
