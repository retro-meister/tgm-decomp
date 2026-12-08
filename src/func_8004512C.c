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
extern SPRT D_8013C7E8[2][96];
extern u16 D_8013D6E8[2];
extern SPRT D_8013D6F8[2][8];
extern u16 D_8013D838[2];
extern u8 *D_80179768;
extern u8 *D_8013C7D8;

void func_8005018C(void *ot, void *prim);

void func_8004512C(void) {
    SPRT *s;
    s32 i;
    HudShades *h;

    s = D_8013C7E8[D_80179770];
    i = D_8013D6E8[D_80179770];
    D_8013C7D8 = D_80179768 + 0x180;
    h = &D_80170698[D_80179770];
    while (i-- > 0) {
        func_8005018C(D_8013C7D8, s++);
    }
    i = D_8013D838[D_80179770];
    s = D_8013D6F8[D_80179770];
    while (i-- > 0) {
        func_8005018C(D_8013C7D8, s++);
    }
    func_8005018C(D_8013C7D8, &h->tpage[0]);
    D_8013D6E8[D_80179770] = 0;
    D_8013D838[D_80179770] = 0;
}
