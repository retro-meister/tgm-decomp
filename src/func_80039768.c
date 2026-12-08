#include "game.h"

extern void (*D_80074148[])(void);

void func_80039768(void)
{
    if (D_801C0158.active) {
        D_80074148[D_801C0158.type]();
    }
}
