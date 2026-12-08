#include "game.h"
#include "gtemac.h"

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    s16 x1, y1;
    s16 x2, y2;
    u32 pad;
} LINE_F3;

typedef struct {
    u8 pad0[0x1C8];
    LINE_F3 line[4];
    u8 pad1[0x35A - 0x228];
    s16 cursorX;
} Work4D878;

extern SVECTOR *D_80185BC8;
extern u32 *D_80179768;

void func_80060C3C(MATRIX *m);
void func_80060CCC(MATRIX *m);
void func_80058768(u32 *ot, void *p);

void func_8004D878(Work4D878 *w, MATRIX *m) {
    LINE_F3 *l0;
    LINE_F3 *l1;
    s32 z0;
    s32 z1;
    s32 buf;

    func_80060C3C(m);
    func_80060CCC(m);
    buf = D_80179770;
    l0 = &w->line[buf * 2];
    l1 = &w->line[buf * 2 + 1];
    D_80185BC8->vz = 5;
    D_80185BC8->vy = 0x134;
    D_80185BC8->vx = w->cursorX;
    gte_ldv0(D_80185BC8);
    gte_rtps();
    gte_stsxy(&l0->x1);
    D_80185BC8->vx += 0xE;
    gte_ldv0(D_80185BC8);
    gte_rtps();
    gte_stsxy(&l0->x0);
    gte_stsxy(&l1->x0);
    gte_stszotz(&z0);
    D_80185BC8->vy -= 0xE;
    gte_ldv0(D_80185BC8);
    gte_rtps();
    gte_stsxy(&l1->x1);
    D_80185BC8->vx = w->cursorX;
    gte_ldv0(D_80185BC8);
    gte_rtps();
    gte_stsxy(&l0->x2);
    gte_stsxy(&l1->x2);
    gte_stszotz(&z1);
    z1 = (z1 + z0) / 2;
    if (buf != 0) {
        l0->r0 = 0xFF;
        l0->g0 = 0xFF;
        l0->b0 = 0;
        l1->r0 = 0xFF;
        l1->g0 = 0xFF;
        l1->b0 = 0;
    } else {
        l0->r0 = 0;
        l0->g0 = 0xFF;
        l0->b0 = 0;
        l1->r0 = 0;
        l1->g0 = 0xFF;
        l1->b0 = 0;
    }
    func_80058768(&D_80179768[z1 / 4 + 0x1C], l0);
    func_80058768(&D_80179768[z1 / 4 + 0x1C], l1);
}
