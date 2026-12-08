#include "game.h"

typedef struct {
    u16 flags;
    u8 pad_02[2];
    s32 id;
    u32 stack;
    u8 pad_0C[4];
    s32 stack_size;
    u8 pad_14[0x6C];
} Unk801F2000;

void func_80055CCC(void);
s32 func_80055C9C(void *func, u32 sp, s32 gp);
void func_80055CDC(void);

void func_8004F6C4(s32 i, void *func) {
    Unk801F2000 *t = &((Unk801F2000 *)0x801F2000)[i];
    t->flags = 2;
    func_80055CCC();
    t->id = func_80055C9C(func, t->stack, t->stack_size);
    func_80055CDC();
}
