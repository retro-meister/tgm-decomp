#include "game.h"

extern void func_80061B3C(s32 angle, MATRIX *m);
extern void func_80061CDC(s32 angle, MATRIX *m);
extern void func_80061E7C(s32 angle, MATRIX *m);
extern void func_80060C3C(MATRIX *m);
extern void func_8006029C(MATRIX *a, MATRIX *b);

void func_800313D8(s32 angle, u8 axis) {
    s32 *src = (s32 *)D_801C1200;
    s32 *dst = (s32 *)D_801C2148;
    s32 i;

    for (i = 8; i != 0; i--) {
        *dst++ = *src++;
    }
    switch (axis) {
    case 'x':
        func_80061B3C(angle, D_801C2148);
        func_80060C3C(D_801C1218);
        func_8006029C(D_801C2148, D_801C1218);
        break;
    case 'y':
        func_80061CDC(angle, D_801C2148);
        func_80060C3C(D_801C1218);
        func_8006029C(D_801C2148, D_801C1218);
        break;
    case 'z':
        func_80061E7C(angle, D_801C2148);
        func_80060C3C(D_801C1218);
        func_8006029C(D_801C2148, D_801C1218);
        break;
    }
}
