#include "game.h"

extern u8 D_800746D4;
extern SPRT D_8013C7E8[2][96];
extern u16 D_8013D6E8[2];
extern u16 D_8013D848[16];

s32 func_80046898(u8 *u, u8 *v, u8 ch);
s32 func_800469F0(s32 value);

void func_80046524(s16 x, s16 y, u8 *str, u8 color) {
    u8 u;
    u8 v;
    SPRT *s;
    s16 start_x;
    s16 step;
    u8 c;

    s = &D_8013C7E8[D_80179770][D_8013D6E8[D_80179770]];
    start_x = x;
    step = 12;
    if (color == 0xFF) {
        step = 10;
        color = 0;
    }
    while (*str != 0) {
        if (*str == '\n') {
            x = start_x;
            y += 12;
            str++;
            continue;
        }
        c = *str;
        if (func_80046898(&u, &v, c) != 0 && c != ' ') {
            s->u0 = u;
            s->x0 = x;
            s->y0 = y;
            s->v0 = v;
            s->clut = D_8013D848[color];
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
            D_8013D6E8[D_80179770]++;
        }
        if (c == ':') {
            x += (s16)(step - 4);
        } else {
            x += step;
        }
        str++;
    }
}
