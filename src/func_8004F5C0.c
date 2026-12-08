#include "game.h"

typedef struct {
    u16 flags;
    u8 pad_02[6];
    u32 stack;
    u8 pad_0C[0x74];
} Unk801F2000;

typedef struct {
    u8 pad_00[0x94];
    u32 sr;
    u8 pad_98[0x28];
} ThreadCB;

void func_8004F5C0(void) {
    ThreadCB *tcb = *(ThreadCB **)0x110;
    Unk801F2000 *t = (Unk801F2000 *)0x801F2000;
    s32 i;
    for (i = 0; i < 3; i++) {
        tcb++;
        t->flags = 0;
        t->stack = 0x801FE400 + i * 0x800;
        t++;
        tcb->sr = 0x40000401;
    }
}
