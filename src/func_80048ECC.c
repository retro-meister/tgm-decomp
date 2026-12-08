#include "common.h"

extern s16 D_8013DA38[];

void func_80048ECC(s16 arg0) {
    if (arg0 == -1) {
        D_8013DA38[1] = 0;
        D_8013DA38[0] = 0;
    } else {
        D_8013DA38[arg0] = 0;
    }
}
