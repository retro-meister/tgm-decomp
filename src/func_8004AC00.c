#include "game.h"

typedef struct {
    SPRT_8 unk_0000[128];
    SPRT_8 unk_0800[768];
    SPRT unk_3800[512];
} TextBuf;

extern TextBuf D_801797B0[2];
extern u16 D_801859F8[];
extern u16 D_801C3958[2];

void func_8004AC00(s16 x, s16 y, u8 *str, s32 color) {
    s16 cx;
    s16 cy;
    u8 col;
    u8 code;
    SPRT_8 *sp;

    cx = x;
    cy = y;
    col = color;
    sp = &D_801797B0[D_80179770].unk_0000[D_801C3958[D_80179770]];
    code = 0x75;
    {
        s16 sx = x;

        if (color & 0x80) {
            col = color & 0x7F;
            code = 0x77;
        }

        while (*str != 0) {
            if (*str == '\n') {
                cx = sx;
                cy += 8;
                str++;
            } else {
                if (*str != ' ') {
                    sp->x0 = cx;
                    sp->y0 = cy;
                    sp->u0 = ((u32)*str << 28) >> 25;
                    sp->v0 = (*str >> 4) * 8;
                    sp->code = code;
                    sp->clut = D_801859F8[col];
                    sp++;
                    D_801C3958[D_80179770]++;
                }
                str++;
                cx += 8;
            }
        }
    }
}
