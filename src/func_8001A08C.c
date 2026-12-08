#include "game.h"
#include "psyq.h"

void func_8001A08C(SPRT_16 *sprt) {
    s32 i;

    for (i = 0; i < 800; i++, sprt++) {
        SetLineF2(sprt);
        sprt->r0 = 0x80;
        sprt->g0 = 0x80;
        sprt->b0 = 0x80;
    }
}
