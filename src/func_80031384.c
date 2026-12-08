#include "game.h"

extern MATRIX *D_801C2148;
extern void func_800618AC(void *a, MATRIX *b);
extern void func_80060C3C(MATRIX *m);
extern void func_8006029C(MATRIX *a, MATRIX *b);

void func_80031384(void *arg)
{
    func_800618AC(arg, D_801C2148);
    func_80060C3C(D_801C1218);
    func_8006029C(D_801C2148, D_801C1218);
}
