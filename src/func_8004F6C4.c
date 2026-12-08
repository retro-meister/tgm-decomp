#include "game.h"

void func_80055CCC(void);
s32 func_80055C9C(void *func, u32 sp, s32 gp);
void func_80055CDC(void);

void func_8004F6C4(s32 i, void *func) {
    Thread *t = &THREADS[i];
    t->flags = 2;
    func_80055CCC();
    t->id = func_80055C9C(func, t->stack, t->stack_size);
    func_80055CDC();
}
