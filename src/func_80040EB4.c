#include "game.h"

typedef struct {
    u8 pad_00[0x0C];
    MATRIX mat;
    VECTOR scale;
    s16 pad_3C;
    s16 vpx;
    s16 pad_40;
    s16 vpy;
    s16 pad_44;
    s16 vpz;
    s16 pad_48;
    s16 vrx;
    s16 pad_4C;
    s16 vry;
    s16 pad_50;
    s16 vrz;
    s32 rz;
    u8 pad_58[0x04];
    MATRIX rot;
    SVECTOR ang;
} CameraView;

extern CameraView D_80170608;
extern MATRIX D_801859C0;
extern MATRIX D_80179788;

void func_8005EBEC(MATRIX *m, s32 angle);
s32 func_8005FE4C(s32 x);
void func_800608DC(MATRIX *a, MATRIX *b);
void func_8005E92C(MATRIX *m, s32 x, s32 y, s32 z, s32 *ox, s32 *oy, s32 *oz);
void func_8006079C(MATRIX *m, VECTOR *v);
s32 func_8006201C(s32 y, s32 x);
void func_8006161C(SVECTOR *r, MATRIX *m);

void func_80040EB4(CameraView *cam) {
    MATRIX m;
    MATRIX *mp;
    MATRIX *mat;
    s32 x;
    s32 y;
    s32 z;
    s32 len;
    s32 flat;
    s32 s;
    s32 c;
    s32 t;

    mat = &cam->mat;
    *mat = D_801859C0;
    func_8005EBEC(mat, -((cam->rz << 12) / 360));
    len = func_8005FE4C((cam->vrx - cam->vpx) * (cam->vrx - cam->vpx) + (cam->vry - cam->vpy) * (cam->vry - cam->vpy) + (cam->vrz - cam->vpz) * (cam->vrz - cam->vpz));
    if (len != 0) {
        flat = cam->vpy - cam->vry;
        s = (flat << 12) / len;
        flat = func_8005FE4C((cam->vrx - cam->vpx) * (cam->vrx - cam->vpx) + (cam->vrz - cam->vpz) * (cam->vrz - cam->vpz));
        c = (flat << 12) / len;
        mp = &m;
        *mp = D_80179788;
        mp->m[1][2] = s;
        mp->m[2][1] = -s;
        mp->m[1][1] = mp->m[2][2] = c;
        func_800608DC(mat, mp);
        if (flat != 0) {
            do { } while (0);
            len = flat;
            flat = cam->vrx - cam->vpx;
            s = flat << 12;
            flat = cam->vrz - cam->vpz;
            c = (flat << 12) / len;
            s /= len;
            *mp = D_80179788;
            mp->m[0][0] = mp->m[2][2] = c;
            mp->m[0][2] = t = -s;
            if (!len) t = 0;
            mp->m[2][0] = -t;
            func_800608DC(mat, mp);
        }
        func_8005E92C(mat, -cam->vpx, -cam->vpy, -cam->vpz, &x, &y, &z);
        cam->mat.t[0] = x;
        cam->mat.t[1] = y;
        cam->mat.t[2] = z;
        func_8006079C(mat, &cam->scale);
        x = D_80170608.vrx - D_80170608.vpx;
        z = D_80170608.vrz - D_80170608.vpz;
        y = D_80170608.vry - D_80170608.vpy;
        cam->ang.vz = 0;
        cam->ang.vx = func_8006201C(-y, func_8005FE4C(x * x + z * z)) & 0xFFF;
        cam->ang.vy = func_8006201C(x, z) & 0xFFF;
        func_8006161C(&cam->ang, &cam->rot);
    }
}
