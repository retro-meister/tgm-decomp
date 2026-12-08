#include "common.h"

extern s16 D_801859B4;
extern s16 D_801859B6;
extern s16 D_801C120C;
extern s16 D_801C5CA0;

void func_8001E82C(void);

void func_8001E7E4(void) {
    D_801859B6 = 400;
    D_801C120C = 0;
    D_801859B4 = 570;
    D_801C5CA0 = 154;
    func_8001E82C();
}
