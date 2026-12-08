#include "game.h"

typedef struct {
    s16 w;
    s16 h;
    s16 u;
    s16 v;
} SprtSpec;

typedef struct {
    SPRT sprt[2][13];
    DR_TPAGE tpage[2];
} Unk801602A0;

extern SprtSpec D_8007A110[13];
extern Unk801602A0 D_801602A0[2];

u16 func_80051DCC(s32 a);
u16 func_80051E48(s32 a, s32 b);
void func_80058844(SPRT *p, s32 abe);
void func_80058A40(DR_TPAGE *p, s32 dfe, s32 dtd, s32 tpage);

void func_80052BF8(s32 arg0) {
    s32 i;
    s32 j;
    Unk801602A0 *p;
    SPRT *sp;
    SprtSpec *spec;

    for (i = 0; i < 2; i++) {
        p = &D_801602A0[i];
        func_80058A40(&p->tpage[arg0], 0, 1, func_80051DCC(1));
        for (j = 0; j < 13; j++) {
            spec = &D_8007A110[j];
            sp = &p->sprt[arg0][j];
            func_80058934(sp);
            func_80058844(sp, 1);
            sp->w = spec->w;
            sp->h = spec->h;
            sp->u0 = spec->u;
            sp->v0 = spec->v;
            sp->r0 = 0x80;
            sp->g0 = 0x80;
            sp->b0 = 0x80;
            sp->clut = func_80051E48(0, 0);
        }
    }
}
