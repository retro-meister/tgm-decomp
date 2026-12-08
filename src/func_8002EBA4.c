#include "game.h"

extern char D_8006EE20[];
void func_8004AD28(s32 x, s32 y, char *str, s32 arg3);

void func_8002EBA4(void) {
    sprintf((char *)0x1F800300, D_8006EE20, D_80172378.unk_10);
    func_8004AD28(8, 0xD8, (char *)0x1F800300, 0);
    sprintf((char *)0x1F800300, D_8006EE20, D_80172378.unk_14);
    func_8004AD28(8, 0xE4, (char *)0x1F800300, 0);
}
