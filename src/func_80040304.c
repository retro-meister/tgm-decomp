#include "game.h"

typedef struct {
    u8 pad_00[0x08];
    s32 *dst;
    u8 pad_0C[0x24];
    s32 bank;
    u16 *src;
    s32 remaining;
} RomReader;

s32 func_80040304(RomReader *r) {
    s32 *dst = r->dst;
    s32 n = 0;

    do {
        if (r->remaining <= 0) {
            return 0;
        }
        n++;
        *dst++ = *r->src++;
        r->remaining -= 2;
        if ((u32)r->src > 0x1F7FFFFF) {
            r->bank++;
            *(u16 *)0x1FB00000 = r->bank;
            r->src = (u16 *)0x1F400000;
        }
    } while (n < 0x8000);
    r->dst = dst;
    return 1;
}
