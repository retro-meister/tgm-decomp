#include "game.h"

typedef struct {
    u16 flags;
    u8 pad[0x7E];
} Unk801F2000;

void func_8004F888(s32 i) {
    ((Unk801F2000 *)0x801F2000)[i].flags &= ~0x10;
}
