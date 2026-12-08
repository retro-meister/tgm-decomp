#include "game.h"

typedef struct {
    POLY_G4 bg[2];
    POLY_G4 shadeA[6];
    POLY_G4 shadeB[6];
    SPRT spr[2];
    SPRT row[2][3];
    DR_TPAGE tpage[2];
} HudShades;

extern HudShades D_80170698[2];
extern u8 *D_80179768;
extern u8 *D_8013C7D8;

void func_8005018C(void *ot, void *prim);

void func_800452C8(void) {
    HudShades *h;
    s16 i;
    s16 j;

    D_8013C7D8 = D_80179768 + 0x180;
    h = &D_80170698[D_80179770];
    func_8005018C(D_8013C7D8, &h->spr[0]);
    func_8005018C(D_8013C7D8, &h->spr[1]);
    func_8005018C(D_8013C7D8, &h->bg[0]);
    func_8005018C(D_8013C7D8, &h->bg[1]);
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 3; j++) {
            func_8005018C(D_8013C7D8, &h->row[i][j]);
        }
    }
    func_8005018C(D_8013C7D8, &h->tpage[1]);
}
