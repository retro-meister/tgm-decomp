#include "common.h"

extern s16 *D_801711D4;
void func_80055CBC(u32 arg0);

void func_8004F724(s16 arg0) {
    s16 *p = D_801711D4;
    p[1] = arg0;
    p[0] = 1;
    func_80055CBC(0xFF000000);
}
