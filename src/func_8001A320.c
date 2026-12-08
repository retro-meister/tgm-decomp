#include "game.h"

void func_8001A320(PlayerState *obj) {
    u32 flags = obj->flags;

    flags &= ~0x00800000;
    flags &= ~0x01000000;
    flags &= ~0x08000000;
    flags &= ~0x10000000;
    flags &= ~0x20000000;
    flags &= ~0x40000000;
    obj->flags = flags;
}
