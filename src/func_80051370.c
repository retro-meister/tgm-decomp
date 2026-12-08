#include "game.h"

extern u32 D_80074B08[];
extern u32 D_80074AC4[];
extern u32 D_80074AE4[];

void func_80050090(u32 *data, s32 x, s32 n);
void func_8004F2E4(u32 index, s16 x, u32 *data, s16 w);

void func_80051370(void) {
    func_80050090(D_80074B08, 0x3C0, 0x40);
    func_8004F2E4(0x43E, 0, D_80074AC4, 0x10);
    func_8004F2E4(0x47E, 0, D_80074AE4, 0x10);
}
