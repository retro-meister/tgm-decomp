#include "common.h"
#include "psyq.h"

void func_8003117C(MATRIX *mat) {
    s32 *p = (s32 *)mat;
    s32 i;

    for (i = 7; i >= 0; i--) {
        *p++ = 0;
    }
    mat->m[2][2] = 0x1000;
    mat->m[1][1] = 0x1000;
    mat->m[0][0] = 0x1000;
}
