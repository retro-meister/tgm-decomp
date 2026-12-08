#include "game.h"

typedef struct {
    s32 unk0;
    DR_TPAGE tpage[2];
    SPRT spr[2][16];
} SprtSet;

extern u8 D_8017230C;

void func_80058934(SPRT *p);
void func_80058A40(DR_TPAGE *p, s32 dfe, s32 dtd, s32 tpage);

void func_8003A74C(SprtSet *h) {
    s32 i;
    SPRT *s;

    h->unk0 = 0;
    for (i = 0; i < 16; i++) {
        func_80058934(&h->spr[0][i]);
        h->spr[0][i].r0 = 0xC0;
        h->spr[0][i].g0 = 0xC0;
        h->spr[0][i].b0 = 0xC0;
        h->spr[1][i] = h->spr[0][i];
    }
    s = h->spr[0];
    switch (D_8017230C) {
    case 0:
        s->x0 = 0x84;
        break;
    case 6:
        s->x0 = 0x88;
        break;
    }
    s->y0 = 0x14;
    s->w = 0x30;
    s->h = 0x48;
    s->u0 = 0;
    s->v0 = 0;
    s->clut = 0x7940;
    s[16] = s[0];
    func_80058A40(&h->tpage[0], 1, 1, 0x58);
    func_80058A40(&h->tpage[1], 1, 1, 0x58);
}
