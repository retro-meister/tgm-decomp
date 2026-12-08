#include "game.h"

extern MATRIX *D_801C2124;
extern VECTOR *D_80170290;

s32 func_8005FB2C(s32 a);
s32 func_8005FA5C(s32 a);
void func_80060D4C(s32 h);
void func_80060AFC(MATRIX *m, VECTOR *v);

void func_800317AC(s32 fov, s32 dist) {
    s32 a;
    s32 *src;
    s32 *dst;
    s32 i;

    if (fov < 0x14) {
        fov = 0x14;
    } else if (fov >= 0x6FF) {
        fov = 0x6FE;
    }
    a = (fov << 11) / 3600;
    func_80060D4C(func_8005FB2C(a) * 240 / (func_8005FA5C(a) * 2));
    D_80170290->vx = (dist << 12) / 10;
    src = (s32 *)D_801C1200;
    dst = (s32 *)D_801C2124;
    for (i = 8; i != 0; i--) {
        *dst++ = *src++;
    }
    func_80060AFC(D_801C2124, D_80170290);
}
