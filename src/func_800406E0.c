#include "game.h"

typedef struct {
    SPRT sprt[2];
    DR_TPAGE tpage[2];
} SprtPair;

extern u8 *D_80179768;
extern s32 D_80179770;
extern SprtPair D_801857B8[2];

void func_8005018C(u8 *ot, void *prim);

void func_800406E0(void) {
    s32 i;
    SprtPair *p = &D_801857B8[D_80179770];

    for (i = 0; i < 2; i++) {
        func_8005018C(D_80179768 + 0x270, &p->sprt[i]);
        func_8005018C(D_80179768 + 0x270, &p->tpage[i]);
    }
}
