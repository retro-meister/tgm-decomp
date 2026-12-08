#include "game.h"

typedef struct {
    u16 flags;
    s16 timer;
    s32 id;
    u8 pad_08[0x78];
} Unk801F2000;

void func_80041C20(void) {
    Unk801F2000 *t;
    for (t = (Unk801F2000 *)0x801F2000; t < &((Unk801F2000 *)0x801F2000)[3]; t++) {
        if (t->flags == 1) {
            if (--t->timer == 0) {
                t->flags = 2;
            }
        }
    }
}
