#include "game.h"

extern u8 D_801C3A20;
extern u8 D_80185BD8;

void func_80059000(s32 mask);
void func_80059584(u32 *ot, s32 n);

void func_80041744(void) {
    RECT rect;

    func_80059000(0);
    rect.x = 0;
    rect.y = 0;
    rect.w = 512;
    rect.h = 480;
    ClearImage(&rect, 0, 0, 0);
    func_80059584((u32 *)0x801E8070, 0x41A);
    func_80059584((u32 *)0x801E9148, 0x41A);
    D_801C3A20 = 0;
    D_80185BD8 = 0;
    func_80059000(1);
}
