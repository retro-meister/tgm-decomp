#include "game.h"

extern s32 D_801C1208;

void func_8001085C(PlayerState *p);
void func_80010DBC(PlayerState *p);

void func_800113D8(PlayerState *p) {
    if (p->flags & 8) {
        return;
    }
    p->unk_78[1] += 12;
    p->unk_78[1] %= 0x1000;
    if (D_801C1208 & 0x100) {
        func_8001085C(p);
    } else if (!(D_801C1208 & 0x800)) {
        return;
    }
    func_80010DBC(p);
}
