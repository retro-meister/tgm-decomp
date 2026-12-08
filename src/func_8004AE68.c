#include "game.h"

typedef struct {
    SPRT_8 unk_0000[128];
    SPRT_8 unk_0800[768];
    SPRT unk_3800[512];
} TextBuf;

extern TextBuf D_801797B0[2];
extern u16 D_801C3960[];
extern u16 D_801C5C9C[2];

void func_8004AE68(s16 x, s16 y, u8 *str, s32 color) {
    s16 cx;
    s16 cy;
    s16 sx;
    u8 col;
    u8 code;
    SPRT *sp;

    cx = x;
    cy = y;
    col = color;
    code = 0x65;
    sp = &D_801797B0[D_80179770].unk_3800[D_801C5C9C[D_80179770]];
    sx = x;
    if (color & 0x80) {
        col = color & 0x7F;
        code = 0x67;
    }

    while (*str != 0) {
        if (*str == '\n') {
            cx = sx;
            cy += 12;
            str++;
        } else {
            if (*str != ' ') {
                sp->x0 = cx;
                sp->y0 = cy;
                sp->u0 = ((*str - 0x20) & 0xF) * 12;
                sp->v0 = ((*str - 0x20) / 16) * 12 + 0x40;
                sp->code = code;
                sp->clut = D_801C3960[col];
                sp++;
                D_801C5C9C[D_80179770]++;
            }
            str++;
            cx += 9;
        }
    }
}
