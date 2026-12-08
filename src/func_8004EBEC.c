#include "game.h"

typedef struct {
    u8 pad_000[0x38C];
    s16 state;
    u8 pad_38E[0x5A8 - 0x38E];
} Player;

extern Player D_80176938[2];
extern void (*D_800749A8[])(Player *);

void func_8004EBEC(void) {
    s32 i;
    s32 state;

    if (D_801C1208 & 8) {
        for (i = 0; i < 2; i++) {
            state = D_80176938[i].state;
            if (state > 0 && state < 20) {
                D_800749A8[state](&D_80176938[i]);
            }
        }
    }
}
