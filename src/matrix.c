#include "game.h"
#include "psyq.h"
MATRIX *D_801C1200;
MatrixStack *D_80185848;
MATRIX *D_80170298;

void func_8006038C(MATRIX *, MATRIX *, MATRIX *);
extern void func_8006038C(MATRIX *a, MATRIX *b, MATRIX *c);
void func_80060AFC(MATRIX *m, VECTOR *v);
extern void func_8006138C(void *a, MATRIX *b);
extern void func_80060C3C(MATRIX *m);
extern void func_8006161C(void *a, MATRIX *b);
extern void func_800618AC(void *a, MATRIX *b);
extern void func_80061B3C(s32 angle, MATRIX *m);
extern void func_80061CDC(s32 angle, MATRIX *m);
extern void func_80061E7C(s32 angle, MATRIX *m);
s16 func_80051ABC(s32 x);
s16 func_8006201C(s32 y, s32 x);

void func_80031068(s32 *arg0);

void func_80030FE4(MATRIX *arg0) {
    func_8006038C(D_801C1218, arg0, D_801C1218);
}

void func_80031010(MATRIX *m)
{
    s32 *src;
    s32 *dst;
    s32 i;

    if (m == NULL) {
        func_80031068(D_801C1218);
    } else {
        src = (s32 *)m;
        dst = (s32 *)D_801C1218;
        for (i = 8; i != 0; i--) {
            *dst++ = *src++;
        }
    }
}

void func_80031068(s32 *arg0) {
    s32 *src;
    s32 i;

    src = D_801C1200;
    for (i = 8; i != 0; i--) {
        *arg0++ = *src++;
    }
}

void func_80031094(MATRIX *dst) {
    s32 *d = (s32 *)dst;
    s32 *s = (s32 *)D_801C1218;
    s32 i;

    for (i = 8; i != 0; i--) {
        *d++ = *s++;
    }
}

void func_800310C0(void) {
    s32 *src = (s32 *)D_801C1218;
    s32 *dst = (s32 *)&D_80185848->stack[D_80185848->sp];
    s32 i;

    for (i = 8; i != 0; i--) {
        *dst++ = *src++;
    }
    D_80185848->sp++;
}

void func_8003111C(void) {
    s32 *src = (s32 *)(&D_80185848->stack[D_80185848->sp] - 1);
    s32 *dst = (s32 *)D_801C1218;
    s32 i;

    for (i = 8; i != 0; i--) {
        *dst++ = *src++;
    }
    D_80185848->sp--;
}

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

void func_800311A8(s32 *arg0) {
    s32 i;

    for (i = 8; i != 0; i--) {
        *arg0++ = 0;
    }
}

void func_800311C4(s16 *scale, MATRIX *m)
{
    s32 *src = (s32 *)D_801C1200;
    s32 *dst = (s32 *)m;
    s32 i;

    for (i = 8; i != 0; i--) {
        *dst++ = *src++;
    }
    m->m[0][0] = *scale++;
    m->m[1][1] = *scale++;
    m->m[2][2] = *scale;
}

void func_80031210(s32 x, s32 y, s32 z)
{
    MATRIX *m = D_80170298;

    m->t[0] = x;
    m->t[1] = y;
    m->t[2] = z;
    func_8006038C(D_801C1218, m, D_801C1218);
}

void func_80031250(s32 x, s32 y, s32 z) {
    VECTOR v;

    v.vx = (x << 12) / 100;
    v.vy = (y << 12) / 100;
    v.vz = (z << 12) / 100;
    func_80060AFC(D_801C1218, &v);
}

void func_800312DC(void *arg)
{
    func_8006138C(arg, D_801C2148);
    func_80060C3C(D_801C1218);
    func_8006029C(D_801C2148, D_801C1218);
}

void func_80031330(void *arg)
{
    func_8006161C(arg, D_801C2148);
    func_80060C3C(D_801C1218);
    func_8006029C(D_801C2148, D_801C1218);
}

void func_80031384(void *arg)
{
    func_800618AC(arg, D_801C2148);
    func_80060C3C(D_801C1218);
    func_8006029C(D_801C2148, D_801C1218);
}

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

void func_800314BC(SVECTOR *rot, MATRIX *m) {
    rot->vy = func_80051ABC(m->m[0][2]);
    if (m->m[0][0] == 0 && m->m[0][1] == 0) {
        if (m->m[1][1] > 0) {
            rot->vx = 0;
        } else {
            rot->vx = 0x800;
        }
        rot->vz = 0;
    } else {
        rot->vx = func_8006201C(-m->m[1][2], m->m[2][2]);
        rot->vz = func_8006201C(-m->m[0][1], m->m[0][0]);
    }
}
