#include "game.h"

extern u8 D_8006F578[];
s32 func_8003F4F4(void *dst, void *name);
void func_80040BBC(void *dst);
void func_800404B4(void);

void func_80033630(void) {
    s32 i;

    for (i = 0; i < 10; i++) {
        if (func_8003F4F4((void *)0x801C9000, D_8006F578) >= 0) {
            break;
        }
    }
    func_80040BBC((void *)0x801C9000);
    func_800404B4();
}
