#include "game.h"

extern SVECTOR *D_801857B0;
extern MATRIX *D_801C2150;
extern MATRIX *D_801C2124;

s16 func_8006201C(s32 y, s32 x);
s32 func_8005FE4C(s32 x);
void func_80061B3C(s32 angle, MATRIX *m);
void func_80061CDC(s32 angle, MATRIX *m);
void func_80061E7C(s32 angle, MATRIX *m);
void func_8006038C(MATRIX *a, MATRIX *b, MATRIX *c);

void func_800318E4(s32 x0, s32 y0, s32 z0, s32 x1, s32 y1, s32 z1, s32 roll) {
    s32 dx;
    s32 dz;
    s32 *src;
    s32 *dst;
    s32 i;

    dz = z1 - z0;
    D_801857B0->vy = func_8006201C(x0 - x1, dz);
    dx = x1 - x0;
    D_801857B0->vx = func_8006201C(y1 - y0, func_8005FE4C(dx * dx + dz * dz));
    D_801857B0->vz = -((roll + 1800) << 12) / 3600;
    src = (s32 *)D_801C1200;
    dst = (s32 *)D_801C2150;
    for (i = 8; i != 0; i--) {
        *dst++ = *src++;
    }
    func_80061CDC(D_801857B0->vy, D_801C2150);
    func_80061B3C(D_801857B0->vx, D_801C2150);
    func_80061E7C(D_801857B0->vz, D_801C2150);
    D_80170298->t[0] = -x0;
    D_80170298->t[1] = -y0;
    D_80170298->t[2] = -z0;
    func_8006038C(D_801C2150, D_80170298, D_801C2150);
    func_8006038C(D_801C2124, D_801C2150, D_801C2150);
}
