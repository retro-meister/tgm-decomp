#include "game.h"

extern u32 D_801C005C;

void func_80010630(PlayerState *obj);

void func_80011478(PlayerState *obj) {
    obj->unk_24 = 3;
    obj->flags = (obj->flags | 0x90) & ~1;
    D_801C005C |= 0x80;
    func_80010630(obj);
    obj->unk_9C |= 0x400;
}
