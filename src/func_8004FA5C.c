#include "game.h"

typedef struct {
    SPRT sprt[2];
    DR_TPAGE tpage[2];
} SprtPair;

extern u8 *D_80179768;
extern s32 D_80179770;
extern SprtPair D_801793F8[];

void func_8005018C(u8 *ot, void *prim);

void func_8004FA5C(s32 i) {
    SprtPair *p = &D_801793F8[D_80179770];

    func_8005018C(D_80179768 + 0x270, &p->sprt[i]);
    func_8005018C(D_80179768 + 0x270, &p->tpage[i]);
}
