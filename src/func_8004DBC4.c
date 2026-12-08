#include "common.h"
#include "psyq.h"

MATRIX *func_8006138C(SVECTOR *r, MATRIX *m);
void func_80060C3C(MATRIX *m);

void func_8004DBC4(s16 x, s16 y, s16 z) {
    MATRIX m;
    SVECTOR r;

    r.vx = x;
    r.vy = y;
    r.vz = z;
    func_8006138C(&r, &m);
    func_80060C3C(&m);
}
