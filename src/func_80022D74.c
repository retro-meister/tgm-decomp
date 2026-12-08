#include "common.h"

extern u16 D_801859F0;

void func_80020FD0(s32 arg0);
void func_80021910(s32 arg0);
void func_800224A4(s32 arg0);

void func_80022D74(s32 arg0) {
    if ((D_801859F0 & 0x1F) == 0x11) {
        func_80020FD0(arg0);
        return;
    }
    switch ((D_801859F0 >> 8) & 3) {
    case 0:
    case 2:
        func_800224A4(arg0);
        break;
    case 1:
        func_80021910(arg0);
        break;
    }
}
