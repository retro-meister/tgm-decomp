#include "game.h"

extern MATRIX D_80179788;
extern u8 *D_80179768;
extern s32 D_80179770;

s32 func_8005FB2C(s32 a);
void func_8006038C(MATRIX *a, MATRIX *b, MATRIX *c);
void func_80060CCC(MATRIX *m);
void func_80050BD0(s32 obj, void *ot, s32 idx);

#define SCRATCH_MTX ((MATRIX *)0x1F800200)

void func_8002F6B8(s32 obj, s32 idx, u16 *angles) {
    *SCRATCH_MTX = D_80179788;
    if (!(D_801C1208 & 3)) {
        angles[idx] = (angles[idx] + 0x80) & 0xFFF;
    }
    SCRATCH_MTX->t[1] = func_8005FB2C((s16)angles[idx]) * 8 >> 12;
    func_8006038C(D_801C2148, SCRATCH_MTX, SCRATCH_MTX);
    func_80060CCC(SCRATCH_MTX);
    func_80050BD0(obj, D_80179768 + 0x170, D_80179770);
}
