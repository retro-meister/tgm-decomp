#include "game.h"

void func_80055CCC(void);
void func_80055CAC(s32 arg0);
void func_80055CDC(void);
void func_80055CBC(u32 arg0);

void func_8004F758(void) {
    D_801711D4->unk_00 = 0;
    func_80055CCC();
    func_80055CAC(D_801711D4->unk_04);
    func_80055CDC();
    func_80055CBC(0xFF000000);
}
