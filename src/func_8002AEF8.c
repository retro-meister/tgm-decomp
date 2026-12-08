#include "game.h"

extern s16 D_8012B548;
extern void (*D_8007254C[])(Process *);
void func_8002AF98(Process *arg0);

void func_8002AEF8(void) {
    Process *p = D_801711D4;

    switch (p->state[0]) {
    case 0:
        p->state[0] = 1;
        D_8012B548 = 0;
        break;
    case 1:
        p->state[0] = 2;
        break;
    case 2:
        func_8002AF98(p);
        break;
    default:
        D_8007254C[D_8012B548](p);
        break;
    }
}
