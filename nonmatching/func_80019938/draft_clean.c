#include "game.h"

typedef struct {
    POLY_F4 poly[2];
    s32 unk30;
    SVECTOR v[4];
    u8 pad54[8];
} CubeFace;

typedef struct {
    s16 count;
    s16 unk02;
    CubeFace face[6];
    s32 end;
} CubeModel;

extern u8 D_8007A0C8[][3];
extern u8 *D_80179768;
extern s32 D_80179770;

void func_80031010(MATRIX *m);
void func_80031210(s32 x, s32 y, s32 z);
void func_800313D8(s16 angle, s32 arg1);
void func_80050BD0(CubeModel *model, u8 *ot, s32 idx);
void func_80051854(void);
void func_8005186C(void);
s32 func_80055F1C(void);
void func_8005881C(POLY_F4 *p, s32 abe);
void func_800588BC(POLY_F4 *p);
s32 func_8005FA5C(s32 a);
s32 func_8005FB2C(s32 a);
void func_80060C3C(MATRIX *m);
void func_80060CCC(MATRIX *m);

void func_80019938(MATRIX *arg0, s32 arg1, s32 arg2, s32 arg3) {
    MATRIX m;
    CubeModel model;
    u8 *c;
    CubeFace *f;
    POLY_F4 *p;
    u8 r, g, b;
    s32 i, j;
    s32 x, y, z;
    s32 dx, dy, dz;
    s32 ang;
    s32 t;
    s32 d;

    c = D_8007A0C8[arg3 & 0xF];
    r = c[0] * 3 / 4 + 0x40;
    g = c[1] * 3 / 4 + 0x40;
    b = c[2] * 3 / 4 + 0x40;

    model.count = 6;
    model.unk02 = 0x28;

    f = &model.face[0];
    f->v[0].vx = -7;
    f->v[0].vy = 7;
    f->v[0].vz = 5;
    f->v[1].vx = 7;
    f->v[1].vy = 7;
    f->v[1].vz = 5;
    f->v[2].vx = -7;
    f->v[2].vy = -7;
    f->v[2].vz = 5;
    f->v[3].vx = 7;
    f->v[3].vy = -7;
    f->v[3].vz = 5;
    f->poly[0].r0 = r;
    f->poly[0].g0 = g;
    f->poly[0].b0 = b;

    f = &model.face[1];
    f->v[0].vx = 7;
    f->v[0].vy = 7;
    f->v[0].vz = -5;
    f->v[1].vx = -7;
    f->v[1].vy = 7;
    f->v[1].vz = -5;
    f->v[2].vx = 7;
    f->v[2].vy = -7;
    f->v[2].vz = -5;
    f->v[3].vx = -7;
    f->v[3].vy = -7;
    f->v[3].vz = -5;
    f->poly[0].r0 = r * 75 / 100;
    f->poly[0].g0 = g * 75 / 100;
    f->poly[0].b0 = b * 75 / 100;

    f = &model.face[2];
    f->v[0].vx = 7;
    f->v[0].vy = 7;
    f->v[0].vz = 5;
    f->v[1].vx = -7;
    f->v[1].vy = 7;
    f->v[1].vz = 5;
    f->v[2].vx = 7;
    f->v[2].vy = 7;
    f->v[2].vz = -5;
    f->v[3].vx = -7;
    f->v[3].vy = 7;
    f->v[3].vz = -5;
    f->poly[0].r0 = r * 85 / 100;
    f->poly[0].g0 = g * 85 / 100;
    f->poly[0].b0 = b * 85 / 100;

    f = &model.face[3];
    f->v[0].vx = 7;
    f->v[0].vy = -7;
    f->v[0].vz = -5;
    f->v[1].vx = -7;
    f->v[1].vy = -7;
    f->v[1].vz = -5;
    f->v[2].vx = 7;
    f->v[2].vy = -7;
    f->v[2].vz = 5;
    f->v[3].vx = -7;
    f->v[3].vy = -7;
    f->v[3].vz = 5;
    f->poly[0].r0 = r * 30 / 100;
    f->poly[0].g0 = g * 30 / 100;
    f->poly[0].b0 = b * 30 / 100;

    f = &model.face[4];
    f->v[0].vx = -7;
    f->v[0].vy = 7;
    f->v[0].vz = -5;
    f->v[1].vx = -7;
    f->v[1].vy = 7;
    f->v[1].vz = 5;
    f->v[2].vx = -7;
    f->v[2].vy = -7;
    f->v[2].vz = -5;
    f->v[3].vx = -7;
    f->v[3].vy = -7;
    f->v[3].vz = 5;
    f->poly[0].r0 = r * 40 / 100;
    f->poly[0].g0 = g * 40 / 100;
    f->poly[0].b0 = b * 40 / 100;

    f = &model.face[5];
    f->v[0].vx = 7;
    f->v[0].vy = 7;
    f->v[0].vz = 5;
    f->v[1].vx = 7;
    f->v[1].vy = 7;
    f->v[1].vz = -5;
    f->v[2].vx = 7;
    f->v[2].vy = -7;
    f->v[2].vz = 5;
    f->v[3].vx = 7;
    f->v[3].vy = -7;
    f->v[3].vz = -5;
    f->poly[0].r0 = r * 60 / 100;
    f->poly[0].g0 = g * 60 / 100;
    f->poly[0].b0 = b * 60 / 100;

    f = model.face;
    for (i = 0; i < 6; i++) {
        for (j = 0; j < 2; j++) {
            func_800588BC(&f->poly[j]);
            func_8005881C(&f->poly[j], 0);
        }
        f->poly[1].r0 = f->poly[0].r0;
        f->poly[1].g0 = f->poly[0].g0;
        f->poly[1].b0 = f->poly[0].b0;
        f++;
    }
    f->poly[0].tag = -1;

    x = ((arg2 - 6) * 14 + 7) << 16;
    y = (s16)(arg1 * 14 + 7) << 16;
    ang = (arg2 - 6) * 160;
    dx = func_8005FA5C(ang) * 12;
    dz = func_8005FB2C(ang) * 40;
    t = func_80055F1C();
    z = 0;
    d = 22 - arg1;
    dy = d * 0x3800 + t % 0x1200;
    dx += d * dx / 22;
    m = *arg0;
    ang = 0;
    while ((y >> 16) >= -83) {
        func_80031010(&m);
        func_80031210(x >> 16, y >> 16, z >> 16);
        func_800313D8(ang, 0x78);
        ang -= 500;
        x += dx;
        y += dy;
        z += dz;
        func_80060C3C(D_801C1218);
        dy -= 0x6000;
        func_80060CCC(D_801C1218);
        func_80050BD0(&model, D_80179768 + 0x80, D_80179770);
        func_8005186C();
    }
    func_8005186C();
    func_80051854();
}
