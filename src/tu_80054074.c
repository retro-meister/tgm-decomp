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

volatile u16 *func_80054228(u32 addr, u16 *src, u32 size) {
    volatile u16 *base;
    volatile u16 *dst;
    volatile u16 *erase_base;
    volatile u16 *p;
    u8 bank;
    u32 i;
    u8 next_bank;

    if (addr <= 0x1F3FFFFFU) {
        base = (volatile u16 *)0x1F000000;
        dst = (volatile u16 *)addr;
        bank = 0xFF;
    } else {
        base = (volatile u16 *)0x1F400000;
        dst = (volatile u16 *)((addr & 0x3FFFFF) + 0x1F400000);
        *(u16 *)0x1FB00000 = (addr - 0x1F400000) >> 22;
        bank = (addr - 0x1F400000) >> 22;
    }

    for (i = 0; i < (size >> 1); i++, src++, dst++) {
        if ((bank == 0xFF && dst == (volatile u16 *)0x1F400000) || (u32)dst > 0x1F7FFFFFU) {
            dst = (volatile u16 *)0x1F400000;
            *(u16 *)0x1FB00000 = ++bank;
            do {
            } while (0);
            base = (volatile u16 *)0x1F400000;
            next_bank = bank + 1;
            if (next_bank == 0) {
                erase_base = p = (volatile u16 *)0x1F000000;
            } else {
                erase_base = p = (volatile u16 *)0x1F400000;
                *(u16 *)0x1FB00000 = next_bank - 1;
            }
            p[0x555] = 0xAAAA;
            p[0x2AA] = 0x5555;
            p[0x555] = 0x8080;
            p[0x555] = 0xAAAA;
            p[0x2AA] = 0x5555;
            p[0x555] = 0x1010;
            func_8006289C(0);
            while (*erase_base != 0xFFFF) {
                if ((*erase_base & 0x2020) == 0x2020) {
                    if (*erase_base == 0xFFFF) {
                        break;
                    }
                    break;
                }
                BREAK(0x400);
            }
        }
        base[0x555] = 0xAAAA;
        base[0x2AA] = 0x5555;
        base[0x555] = 0xA0A0;
        *dst = *src;
        while (*dst != *src) {
            if ((*dst & 0x2020) == 0x2020) {
                if (*dst == *src) {
                    break;
                }
                return NULL;
            }
            BREAK(0x400);
        }
    }
    return base;
}
