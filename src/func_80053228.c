#include "game.h"

void func_80053C6C(PlayerState *p);
void func_8005326C(PlayerState *p);

void func_80053228(PlayerState *p) {
    if (p->unk_64 < 18) {
        func_80053C6C(p);
    } else {
        func_8005326C(p);
    }
}
