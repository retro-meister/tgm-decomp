#include "game.h"

typedef struct {
    SPRT_8 unk_0000[128];
    SPRT_8 unk_0800[768];
    SPRT unk_3800[512];
} TextBuf;

extern TextBuf D_801797B0[2];
extern u16 D_801859F8[];
extern u16 D_801C5BB4[2];

void func_8004AD28(s16 x, s16 y, u8 *str, s32 color) {
    s16 cx;
    s16 cy;
    s16 sx;
    u8 col;
    u8 code;
    SPRT_8 *sp;

    cx = x;
    cy = y;
    col = color;
    code = 0x75;
    sp = &D_801797B0[D_80179770].unk_0800[D_801C5BB4[D_80179770]];
    sx = x;
    if (color & 0x80) {
        col = color & 0x7F;
        code = 0x77;
    }

    while (*str != 0) {
        if (*str == '\n') {
            cx = sx;
            cy += 8;
        } else {
            if (*str != ' ') {
                sp->x0 = cx;
                sp->y0 = cy;
                sp->u0 = ((u32)*str << 28) >> 25;
                sp->v0 = (*str >> 4) * 8;
                sp->code = code;
                sp->clut = D_801859F8[col];
                D_801C5BB4[D_80179770]++;
                sp++;
            }
            if (*str == ' ') {
                cx += 6;
            } else {
                cx += 8;
            }
        }
        str++;
    }
}
