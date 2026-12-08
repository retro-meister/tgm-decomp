#include "game.h"

void func_80055CBC(u32 arg0);

void func_8004F724(s16 arg0) {
    Process *p = D_801711D4;
    p->unk_02 = arg0;
    p->unk_00 = 1;
    func_80055CBC(0xFF000000);
}
