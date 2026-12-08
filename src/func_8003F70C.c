#include "game.h"

typedef struct {
    s32 bank;
    u16 *ptr;
} RomReader;

extern RomReader D_8013C768;
extern s32 D_8013C770;

s32 func_8003F70C(u16 *dst, s32 size) {
    s32 n;

    while (size >= 0x400) {
        for (n = 0x400; n != 0; n -= 2) {
            *dst++ = *D_8013C768.ptr++;
        }
        if ((u32)D_8013C768.ptr > 0x1F7FFFFF) {
            D_8013C768.bank++;
            D_8013C768.ptr = (u16 *)0x1F400000;
            *(u16 *)0x1FB00000 = D_8013C768.bank;
        }
        size -= 0x400;
    }
    for (; size > 0; size -= 2) {
        *dst++ = *D_8013C768.ptr++;
    }
    return D_8013C770;
}
