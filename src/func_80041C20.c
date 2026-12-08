#include "game.h"

void func_80041C20(void) {
    Thread *t;
    for (t = THREADS; t < &THREADS[3]; t++) {
        if (t->flags == 1) {
            if (--t->timer == 0) {
                t->flags = 2;
            }
        }
    }
}
