#include "game.h"

typedef struct {
    u8 pad_00[2];
    u8 u;
    u8 pad_03;
    u8 v;
    u8 pad_05[3];
    u8 r;
    u8 g;
    u8 b;
    u8 pad_0B;
} Unk8007A508;

typedef struct {
    SPRT sprt[2][38];
    DR_TPAGE tpage[2];
} Unk801606E0;

extern char D_80070BB8[];
extern TimPos D_8007A500;
extern Unk8007A508 D_8007A508[38];
extern Unk801606E0 D_801606E0[2];

void func_80029D44(void *buf, TimPos *pos);
u16 func_80058678(s32 x, s32 y);
void func_80058A40(DR_TPAGE *p, s32 dfe, s32 dtd, s32 tpage);
void func_80059098(s32 mode);

void func_80052F18(void) {
    s32 i;
    s32 j;
    Unk801606E0 *p;
    SPRT *sp0;
    SPRT *sp1;

    for (j = 0; j < 10; j++) {
        if (func_8003F4F4((void *)0x801C9000, D_80070BB8) >= 0) {
            break;
        }
    }
    func_80029D44((void *)0x801C9000, &D_8007A500);
    func_80059098(0);

    for (i = 0; i < 2; i++) {
        p = &D_801606E0[i];
        for (j = 0; j < 38; j++) {
            func_80058A40(&p->tpage[0], 0, 1, func_8005863C(0, 1, D_8007A500.px, D_8007A500.py));
            func_80058A40(&p->tpage[1], 0, 1, func_8005863C(0, 1, D_8007A500.px, D_8007A500.py));
            sp0 = &p->sprt[0][j];
            sp1 = &p->sprt[1][j];
            func_80058934(sp0);
            func_80058934(sp1);
            sp0->clut = func_80058678(D_8007A500.cx, D_8007A500.cy);
            sp1->clut = func_80058678(D_8007A500.cx, D_8007A500.cy);
            sp0->r0 = D_8007A508[j].r;
            sp0->g0 = D_8007A508[j].g;
            sp0->b0 = D_8007A508[j].b;
            sp1->r0 = D_8007A508[j].r;
            sp1->g0 = D_8007A508[j].g;
            sp1->b0 = D_8007A508[j].b;
            if (j == 37) {
                sp0->w = 80;
                sp0->h = 33;
                sp1->w = 80;
                sp1->h = 33;
            } else {
                sp0->w = 80;
                sp0->h = 8;
                sp1->w = 80;
                sp1->h = 8;
            }
            sp0->u0 = D_8007A508[j].u;
            sp0->v0 = D_8007A508[j].v;
            sp1->u0 = D_8007A508[j].u;
            sp1->v0 = D_8007A508[j].v;
        }
    }
}
