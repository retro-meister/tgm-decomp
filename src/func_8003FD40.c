#include "game.h"

void func_8003FD40(void) {
    if (*(u8 *)0x1FBFFFFE & 1) {
        D_801859A0 |= 1;
    } else {
        D_801859A0 &= ~1;
    }
}
