#include "game.h"

extern void func_8006138C(void *a, MATRIX *b);
extern void func_80060C3C(MATRIX *m);

void func_800312DC(void *arg)
{
    func_8006138C(arg, D_801C2148);
    func_80060C3C(D_801C1218);
    func_8006029C(D_801C2148, D_801C1218);
}
