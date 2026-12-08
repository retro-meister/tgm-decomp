#include "game.h"
#include "gtemac.h"

#define setRGB0(p, _r0, _g0, _b0) \
    (p)->r0 = (_r0), (p)->g0 = (_g0), (p)->b0 = (_b0)
#define setRGB1(p, _r1, _g1, _b1) \
    (p)->r1 = (_r1), (p)->g1 = (_g1), (p)->b1 = (_b1)
#define setRGB2(p, _r2, _g2, _b2) \
    (p)->r2 = (_r2), (p)->g2 = (_g2), (p)->b2 = (_b2)

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u8 r1, g1, b1, p1;
    s16 x1, y1;
    u8 r2, g2, b2, p2;
    s16 x2, y2;
} POLY_G3;

typedef struct {
    PlayerState *owner;
    POLY_G3 poly[32][2];
    DR_TPAGE tpage[2];
} Work3AE0C;

extern u8 D_80074164[][3];
extern SVECTOR *D_80185BC8;

void func_80058894(POLY_G3 *p);
void func_80058A40(DR_TPAGE *p, s32 dfe, s32 dtd, u16 tpage);
void func_80060C3C(void *m);
void func_80060CCC(void *m);

void func_8003AC14(Task *task) {
    Work3AE0C *work = (Work3AE0C *)&task->owner;
    PlayerState *owner = work->owner;
    SVECTOR *sv;
    s32 i;
    s32 j;
    u8 r;
    u8 g;
    u8 b;
    s32 black;

    task->unk_08 = 2;
    task->state++;
    func_8003F028(0, 4, -1);
    func_80060C3C(owner);
    func_80060CCC(owner);
    D_80185BC8->vx = (task->unk_AA - 6) * 0xE + 7;
    D_80185BC8->vy = task->unk_AE * 0xE + 7;
    D_80185BC8->vz = 5;
    sv = (SVECTOR *)0x1F800000;
    gte_ldv0(D_80185BC8);
    gte_rtps();
    gte_stsxy((u32 *)sv);
    task->unk_AA = sv->vx;
    task->unk_AE = sv->vy;
    r = D_80074164[task->arg - 1][0];
    g = D_80074164[task->arg - 1][1];
    b = D_80074164[task->arg - 1][2];
    black = 0;
    for (i = 0; i < 32; i++) {
        for (j = 0; j < 2; j++) {
            func_80058894(&work->poly[i][j]);
            func_8005881C(&work->poly[i][j], 1);
            setRGB0(&work->poly[i][j], black, 0, 0);
            setRGB1(&work->poly[i][j], r, g, b);
            setRGB2(&work->poly[i][j], r, g, b);
        }
    }
    func_80058A40(&work->tpage[0], 0, 1, 0x20);
    work->tpage[1] = work->tpage[0];
}
