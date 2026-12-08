#include "game.h"

s16 func_8004DB70(PlayerState *p) {
    if ((p->unk_9C & 0xF) == 2 && ((s16)p->unk_9E == 1 || (s16)p->unk_9E == 3)) {
        return p->x.w.hi + 1;
    }
    return p->x.w.hi;
}
