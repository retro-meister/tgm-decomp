#include "game.h"

extern MATRIX *D_80170298;
extern void func_8006038C(MATRIX *a, MATRIX *b, MATRIX *c);

void func_80031210(s32 x, s32 y, s32 z)
{
    MATRIX *m = D_80170298;

    m->t[0] = x;
    m->t[1] = y;
    m->t[2] = z;
    func_8006038C(D_801C1218, m, D_801C1218);
}
