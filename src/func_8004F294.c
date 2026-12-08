#include "game.h"

typedef struct {
    u8 pad[0xF2];
    s16 unk_F2;
} Unk801774D0;

extern Unk801774D0 D_801774D0[];

void func_8004F294(void) {
    s16 i;
    for (i = 0; i < 32; i++) {
        D_801774D0[i].unk_F2 = 0;
    }
}
