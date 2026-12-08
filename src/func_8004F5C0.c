#include "game.h"

typedef struct {
    u8 pad_00[0x94];
    u32 sr;
    u8 pad_98[0x28];
} ThreadCB;

void func_8004F5C0(void) {
    ThreadCB *tcb = *(ThreadCB **)0x110;
    Thread *t = THREADS;
    s32 i;
    for (i = 0; i < 3; i++) {
        tcb++;
        t->flags = 0;
        t->stack = 0x801FE400 + i * 0x800;
        t++;
        tcb->sr = 0x40000401;
    }
}
