#include "game.h"

s32 func_80054158(u8 bank, u16 *src, u32 size) {
    volatile u16 *flash;
    volatile u16 *dst;
    u32 i;

    if (bank == 0) {
        flash = (u16 *)0x1F000000;
        dst = flash;
    } else {
        flash = (u16 *)0x1F400000;
        dst = flash;
        *(u16 *)0x1FB00000 = bank - 1;
    }
    for (i = 0; i < size / 2; i++, src++, dst++) {
        flash[0x555] = 0xAAAA;
        flash[0x2AA] = 0x5555;
        flash[0x555] = 0xA0A0;
        *dst = *src;
        while (*dst != *src) {
            if ((*dst & 0x2020) == 0x2020) {
                if (*dst == *src) {
                    break;
                }
                return 0;
            }
            BREAK(0x400);
        }
    }
    return (s32)flash;
}
