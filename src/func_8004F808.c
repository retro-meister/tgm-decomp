#include "game.h"

void func_8004F808(s32 arg0) {
    D_801711D4->unk_00 = 3;
    D_801711D4->unk_0C = arg0;
    func_80055CCC();
    func_80055CAC(D_801711D4->unk_04);
    func_80055CDC();
    func_80055CBC(0xFF000000);
}
