#include "game.h"

typedef struct {
    s32 bank;
    u32 *ptr;
    s32 size;
} RomReader;

extern RomReader D_8013C768;

s32 func_8003F7C8(u32 *dst) {
    s32 n;

    n = D_8013C768.size;
    if ((u32)D_8013C768.ptr < 0x5FB80000) {
        if (((u32)D_8013C768.ptr & 0xFFC00000) == (((u32)D_8013C768.ptr + n) & 0xFFC00000)) {
            for (; n != 0; n -= 4) {
                *dst++ = *D_8013C768.ptr++;
            }
        } else {
            for (; n != 0; n -= 4) {
                *dst++ = *D_8013C768.ptr++;
                if ((u32)D_8013C768.ptr > 0x1F7FFFFF) {
                    D_8013C768.bank++;
                    *(u16 *)0x1FB00000 = D_8013C768.bank;
                    D_8013C768.ptr = (u32 *)0x1F400000;
                }
            }
        }
    } else {
        D_8013C768.ptr = (u32 *)((u32)D_8013C768.ptr - 0x40000000);
        for (; n != 0; n -= 4) {
            *dst++ = *D_8013C768.ptr++;
        }
    }
    return D_8013C770;
}
