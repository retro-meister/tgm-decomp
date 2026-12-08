#include "game.h"

extern s32 D_80072A20[];
extern u16 D_8017947C[];
extern MATRIX D_80179788;
extern u8 *D_80179768;
extern s32 D_80179770;

s32 func_8005FB2C(s32 a);
void func_8006038C(MATRIX *a, MATRIX *b, MATRIX *c);
void func_80060CCC(MATRIX *m);
void func_80050BD0(s32 obj, void *ot, s32 idx);

void func_8002F5A0(void) {
    MATRIX *m = (MATRIX *)0x1F800200;
    s32 i;

    for (i = 0; i < 4; i++) {
        D_8017947C[i] += 0x80;
        *m = D_80179788;
        m->t[1] = func_8005FB2C((s16)D_8017947C[i]) * 7 >> 12;
        func_8006038C(D_801C2148, m, m);
        func_80060CCC(m);
        func_80050BD0(D_80072A20[i], D_80179768 + 0x170, D_80179770);
    }
}
