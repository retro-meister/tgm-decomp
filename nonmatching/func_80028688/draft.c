#include "game.h"

typedef struct {
    SPRT small[64];
    SPRT big[32];
} TextPrims;

extern u16 D_8012B04A;
extern u16 D_8012B054[2];
extern TextPrims D_801C1220[2];
extern s32 D_80072C84[];

void func_80028688(s32 x, s32 y, u8 *str, PlayerState *ps) {
    SPRT *p;
    s16 cx;
    s16 cy;

    cx = x;
    cy = y;
    p = &D_801C1220[D_80179770].big[D_8012B054[D_80179770]];
    while (*str != 0) {
        if (*str == '\n') {
            cx = x;
            cy += 14;
        } else {
            if (*str >= '0' && *str <= ':') {
                p->x0 = cx;
                p->y0 = cy;
                if (*str == ':') {
                    p->u0 = 0x65;
                    p->w = 8;
                    p->h = 13;
                } else {
                    p->w = 10;
                    p->h = 13;
                    p->u0 = (*str - '0') * 10;
                }
                p->v0 = 0x6D;
                p->clut = D_8012B04A;
                if (ps != NULL) {
                    if (D_80072C84[ps->unk_62] / 0x10000 >= 20 || (ps->flags & 0x800000)) {
                        p->clut = 0x43E;
                    }
                }
                p++;
                D_8012B054[D_80179770]++;
            }
            if (*str == ':') {
                cx += 8;
            } else {
                cx += 10;
            }
        }
        str++;
    }
}
