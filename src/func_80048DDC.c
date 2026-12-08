#include "game.h"

extern s32 D_80074824[][2];
extern SprtPair D_8013D9C8[2];
extern s16 D_8013DA38[2];
extern u8 *D_80179768;

void func_8005018C(u8 *ot, void *prim);

void func_80048DDC(void) {
    s32 i;
    s16 val;
    u8 *ot;
    SprtPair *pair;

    ot = D_80179768 + 0x200;
    pair = &D_8013D9C8[D_80179770];
    for (i = 0; i < 2; i++) {
        val = D_8013DA38[i];
        if (val != 0) {
            pair->sprt[i].u0 = D_80074824[val - 1][0];
            pair->sprt[i].v0 = D_80074824[val - 1][1];
            func_8005018C(ot, &pair->sprt[i]);
            func_8005018C(ot, &pair->tpage[i]);
        }
    }
}
