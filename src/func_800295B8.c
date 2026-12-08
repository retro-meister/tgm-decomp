#include "game.h"

extern char D_8012B038[];
extern char D_8006E514[];

char *func_800295B8(u32 frames) {
    s32 cs;

    frames %= 216000;
    cs = frames % 3600 % 60;
    if (cs != 0) {
        cs = cs * 5 / 3;
    }
    sprintf(D_8012B038, D_8006E514, frames / 3600, frames % 3600 / 60, cs);
    return D_8012B038;
}
