#include "game.h"

extern void (*D_80072620[])(Process *);
void func_8002D5DC(Process *arg0);

void func_8002D534(void) {
    Process *p = D_801711D4;

    switch (p->state[1]) {
    case 0:
        p->state[1] = 1;
        p->state[3] = 0;
        p->state[2] = 0;
        p->unk_58 = D_801859F0;
        p->unk_5A = D_801C1204;
    case 1:
        func_8002D5DC(p);
        break;
    case 2:
        D_80072620[p->state[2]](p);
        break;
    }
}
