#include "game.h"

void func_80060C9C(MATRIX *m);

void func_80031B98(s32 i, s32 enable) {
    D_80072C78[i] = enable;
    if (enable == 0) {
        D_801C11FC->m[2][i] = 0;
        D_801C11FC->m[1][i] = 0;
        D_801C11FC->m[0][i] = 0;
    } else {
        D_801C11FC->m[0][i] = D_8012B568[i][0];
        D_801C11FC->m[1][i] = D_8012B568[i][1];
        D_801C11FC->m[2][i] = D_8012B568[i][2];
    }
    func_80060C9C(D_801C11FC);
}
