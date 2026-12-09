#include "game.h"
#include "gtemac.h"

extern u32 *D_80179768;

void func_8005018C(u32 *ot, void *prim);
void func_80060C3C(MATRIX *m);
void func_80060CCC(MATRIX *m);

void func_80049BEC(MATRIX *m, POLY_G4 *p) {
    SVECTOR unused;

    func_80060C3C(m);
    func_80060CCC(m);

    gte_ldv0((SVECTOR *)0x1F800010);
    gte_rtps();
    gte_ldv0((SVECTOR *)0x1F800018);
    gte_stsxy(&p->x0);
    gte_stszotz((s32 *)0x1F800030);
    gte_rtps();
    gte_ldv0((SVECTOR *)0x1F800020);
    gte_stsxy(&p->x1);
    gte_rtps();
    gte_ldv0((SVECTOR *)0x1F800028);
    gte_stsxy(&p->x2);
    gte_rtps();
    gte_stsxy(&p->x3);
    gte_stszotz((s32 *)0x1F800030);

    *(s32 *)0x1F800030 = (*(s32 *)0x1F800030 << 1) >> 1;
    func_8005018C(&D_80179768[(*(s32 *)0x1F800030 / 4) + 0x1C], p);
}
