#include "common.h"

extern u8 D_801C0068;

void func_8001FE24(void);
void func_8001FEF8(void);
void func_8001FFCC(void);

void func_800200B4(void) {
    switch (D_801C0068) {
    case 4:
        func_8001FE24();
        break;
    case 5:
        func_8001FEF8();
        break;
    case 0:
    default:
        func_8001FFCC();
        break;
    }
}
