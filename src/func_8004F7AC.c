#include "game.h"

void func_8004F7AC(s32 i) {
    Thread *t = &THREADS[i];
    if (t->flags != 0) {
        t->flags = 0;
        func_80055CCC();
        func_80055CAC(t->id);
        func_80055CDC();
    }
}
