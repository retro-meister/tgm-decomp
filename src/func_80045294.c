#include "common.h"

extern u8 D_8013D8B8[];
void func_800469F0(s32 arg0);
void func_80055EEC(void *dst, s32 c, s32 n);

void func_80045294(void) {
    func_800469F0(0);
    func_80055EEC(D_8013D8B8, 0, 10);
}
