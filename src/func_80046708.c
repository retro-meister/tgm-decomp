#include "game.h"

extern u8 D_800746D4;
extern SPRT D_8013D6F8[2][8];
extern u16 D_8013D838[2];
extern u16 D_8013D848[16];

s32 func_800469F0(s32 value);

void func_80046708(s16 x, s16 y, u8 *str, u8 color) {
    SPRT *s;
    s16 start_x;
    u8 c;

    s = &D_8013D6F8[D_80179770][D_8013D838[D_80179770]];
    start_x = x;
    while ((c = *str) != 0) {
        if (c == '\n') {
            x = start_x;
            y += 12;
            str++;
        } else {
            if (c >= 'a' && c <= 'j') {
                s->u0 = (c - 'a') * 16;
                s->v0 = 0x30;
                s->x0 = x;
                s->y0 = y;
                s->clut = D_8013D848[color];
                D_8013D838[D_80179770]++;
                if (func_800469F0(-1) == 0) {
                    s->r0 = 0x80;
                    s->g0 = 0x80;
                    s->b0 = 0x80;
                } else {
                    s->r0 = D_800746D4;
                    s->g0 = D_800746D4;
                    s->b0 = D_800746D4;
                }
                s++;
            }
            str++;
            x += 16;
        }
    }
}
