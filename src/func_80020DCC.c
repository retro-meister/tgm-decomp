#include "game.h"

typedef struct {
    SPRT spr[14][2];
} PlayerHud;

typedef struct {
    PlayerHud hud[2];
    DR_TPAGE tpage[2];
} HudPrims;

extern HudPrims D_80172394;

void func_80058934(SPRT *p);
void func_8005881C(void *p, s32 abe);
u16 func_80051E10(s32 arg0);
s32 func_80051DCC(s32 arg0);
void func_80058A40(DR_TPAGE *p, s32 dfe, s32 dtd, s32 tpage);
void func_80020F30(void);
void func_8004F724(s32 arg0);

void func_80020DCC(void) {
    s32 i;
    s32 j;
    HudPrims *h = &D_80172394;

    for (i = 7; i >= 0; i--) {
        D_801711D4->state[i] = 0;
    }
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 14; j++) {
            SPRT *s = h->hud[i].spr[j];

            func_80058934(s);
            func_8005881C(s, 0);
            s->r0 = 0x80;
            s->g0 = 0x80;
            s->b0 = 0x80;
            h->hud[i].spr[j][0].clut = func_80051E10(0);
            h->hud[i].spr[j][1] = h->hud[i].spr[j][0];
        }
    }
    func_80058A40(&h->tpage[0], 1, 0, func_80051DCC(0));
    h->tpage[1] = h->tpage[0];
    while (1) {
        func_80020F30();
        func_8004F724(1);
    }
}
