#include "game.h"
#include "gtemac.h"

extern u32 *D_80179768;

void func_8005018C(u32 *ot, void *prim);
void func_80060C3C(MATRIX *m);
void func_80060CCC(MATRIX *m);

void func_80049BEC(MATRIX *m, POLY_G4 *p) {
    SVECTOR *v;
    s32 *otz;

    func_80060C3C(m);
    func_80060CCC(m);

    v = (SVECTOR *)0x1F800010;
    otz = (s32 *)0x1F800030;

    gte_ldv0(&v[0]);
    gte_rtps();
    gte_ldv0(&v[1]);
    gte_stsxy(&p->x0);
    gte_stszotz(otz);
    gte_rtps();
    gte_ldv0(&v[2]);
    gte_stsxy(&p->x1);
    gte_rtps();
    gte_ldv0(&v[3]);
    gte_stsxy(&p->x2);
    gte_rtps();
    gte_stsxy(&p->x3);
    gte_stszotz(otz);

    *otz = (*otz << 1) >> 1;
    func_8005018C(&D_80179768[(*otz / 4) + 0x1C], p);
}
