#include "game.h"

#define setRGB0(p, _r0, _g0, _b0) \
    (p)->r0 = _r0, (p)->g0 = _g0, (p)->b0 = _b0
#define setRGB1(p, _r1, _g1, _b1) \
    (p)->r1 = _r1, (p)->g1 = _g1, (p)->b1 = _b1
#define setRGB2(p, _r2, _g2, _b2) \
    (p)->r2 = _r2, (p)->g2 = _g2, (p)->b2 = _b2

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u8 r1, g1, b1, pad1;
    s16 x1, y1;
    u8 r2, g2, b2, pad2;
    s16 x2, y2;
} POLY_G3;

typedef struct {
    u32 unk00;
    POLY_G3 poly[32][2];
    DR_TPAGE tpage[2];
    s16 cx;
    s16 cy;
    s16 angles[32];
} Work8003C1F4;

typedef struct {
    u8 active;
    u8 unk_01;
    u8 type;
    u8 arg;
    u8 state;
    u8 pad_05[0x03];
    u16 unk_08;
    u16 unk_0A;
    u8 pad_0C[0xAC];
    Work8003C1F4 work;
} Task8003C1F4;

s32 func_80055F1C(void);
void func_80058894(POLY_G3 *p);
void func_80058A40(DR_TPAGE *p, s32 dfe, s32 dtd, s32 tpage);
void func_80060C3C(void *m);
void func_80060CCC(void *m);

void func_8003C1F4(Task8003C1F4 *t) {
    Work8003C1F4 *w;
    SVECTOR *sv;
    s32 i;

    w = &t->work;
    sv = (SVECTOR *)0x1F800000;
    t->unk_0A = 0x14;
    t->state++;
    for (i = 0; i < 32; i++) {
        w->angles[i] = func_80055F1C() & 0x7FF;
    }
    for (i = 0; i < 32; i++) {
        func_80058894(&w->poly[i][0]);
        func_8005881C(&w->poly[i][0], 1);
        setRGB0(&w->poly[i][0], 0xC0, 0x20, 0x20);
        setRGB1(&w->poly[i][0], 0x10, 0x10, 0x10);
        setRGB2(&w->poly[i][0], 0x10, 0x10, 0x10);
        w->poly[i][1] = w->poly[i][0];
    }
    func_80058A40(&w->tpage[0], 0, 1, 0x20);
    w->tpage[1] = w->tpage[0];
    sv->vx = 0;
    sv->vy = 0x134;
    sv->vz = 0;
    func_80060C3C(&D_80176938[t->arg]);
    func_80060CCC(&D_80176938[t->arg]);
    gte_ldv0(sv);
    gte_rtps();
    gte_stsxy((u32 *)sv);
    w->cx = sv->vx;
    w->cy = sv->vy;
    func_8003F028(0, 0xD, -1);
}
