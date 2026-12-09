#include "game.h"

void func_8006289C(s32 arg0);

s32 func_80054074(u8 bank) {
    volatile u16 *flash;
    volatile u16 *status;

    if (bank == 0) {
        flash = (u16 *)0x1F000000;
        status = flash;
    } else {
        flash = (u16 *)0x1F400000;
        status = flash;
        *(u16 *)0x1FB00000 = bank - 1;
    }
    flash[0x555] = 0xAAAA;
    flash[0x2AA] = 0x5555;
    flash[0x555] = 0x8080;
    flash[0x555] = 0xAAAA;
    flash[0x2AA] = 0x5555;
    flash[0x555] = 0x1010;
    func_8006289C(0);
    while (*status != 0xFFFF) {
        if ((*status & 0x2020) == 0x2020) {
            if (*status == 0xFFFF) {
                break;
            }
            return 0;
        }
        BREAK(0x400);
    }
    return (s32)flash;
}
