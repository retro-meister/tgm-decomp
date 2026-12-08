#include "game.h"

extern char D_80070504[];

s32 func_8003F4F4(void *dst, void *name);
void func_80040BBC(void *dst);
void func_800404B4(void);

void func_8004FAE8(void) {
    s32 i;

    for (i = 0; i < 10; i++) {
        if (func_8003F4F4((void *)0x801C9000, D_80070504) >= 0) {
            break;
        }
    }
    func_80040BBC((void *)0x801C9000);
    func_800404B4();
}
