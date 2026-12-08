#include "game.h"
#include "gtemac.h"

typedef struct {
    MATRIX m;
    MATRIX view;
    MATRIX save;
    u8 pad_60[0x28];
    SVECTOR rot;
} Camera;

void func_8006161C(SVECTOR *r, MATRIX *m);
void func_80061CDC(s32 angle, MATRIX *m);
void func_800608DC(MATRIX *a, MATRIX *b);

void func_80041434(Camera *cam) {
    MATRIX m;
    SVECTOR v;
    VECTOR out;
    s16 one;
    s32 t;

    func_8006161C(&cam->rot, &cam->view);
    one = 0x1000;
    v.vx = v.vz = 0;
    v.vy = one;
    gte_SetRotMatrix(&cam->view);
    gte_ldv0(&v);
    gte_rtv0();
    gte_stlvnl(&out);
    cam->view.m[0][0] = out.vx;
    cam->view.m[0][1] = out.vy;
    cam->view.m[0][2] = out.vz;
    v.vx = (cam->rot.vx + 0x800) & 0xFFF;
    v.vy = cam->rot.vy & 0xFFF;
    v.vz = 0;
    func_8006161C(&v, &m);
    v.vx = v.vz = 0;
    v.vy = one;
    gte_SetRotMatrix(&m);
    gte_ldv0(&v);
    gte_rtv0();
    gte_stlvnl(&out);
    cam->view.m[1][0] = out.vx;
    cam->view.m[1][1] = out.vy;
    cam->view.m[1][2] = out.vz;
    cam->view.m[2][0] = cam->view.m[2][1] = cam->view.m[2][2] = 0;
    cam->save = cam->view;
    if (func_8005FB2C(cam->rot.vx) != 0) {
        cam->m.m[0][0] = cam->m.m[1][1] = cam->m.m[2][2] = one;
        cam->m.m[1][0] = cam->m.m[0][1] = cam->m.m[1][2] = cam->m.m[2][0] = cam->m.m[2][1] = cam->m.m[0][2] = 0;
        func_80061CDC(-cam->rot.vy, &cam->m);
        m.m[0][1] = m.m[0][2] = m.m[1][0] = m.m[1][1] = m.m[1][2] = m.m[2][0] = 0;
        t = func_8005FA5C(-cam->rot.vx);
        t = (t << 12) / func_8005FB2C(-cam->rot.vx);
        m.m[0][0] = m.m[2][2] = one;
        m.m[2][1] = t;
        func_800608DC(&m, &cam->m);
        cam->m = m;
        func_80061CDC(cam->rot.vy, &cam->m);
    } else {
        cam->m.m[0][0] = cam->m.m[0][1] = cam->m.m[0][2] = cam->m.m[1][0] = cam->m.m[1][1] = cam->m.m[1][2] = cam->m.m[2][0] = cam->m.m[2][1] = cam->m.m[2][2] = 0;
    }
}
