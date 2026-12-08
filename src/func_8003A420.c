#include "common.h"
#include "psyq.h"

#define setRGB0(p, _r0, _g0, _b0) \
    (p)->r0 = (_r0), (p)->g0 = (_g0), (p)->b0 = (_b0)
#define setRGB1(p, _r1, _g1, _b1) \
    (p)->r1 = (_r1), (p)->g1 = (_g1), (p)->b1 = (_b1)
#define setRGB2(p, _r2, _g2, _b2) \
    (p)->r2 = (_r2), (p)->g2 = (_g2), (p)->b2 = (_b2)
#define setRGB3(p, _r3, _g3, _b3) \
    (p)->r3 = (_r3), (p)->g3 = (_g3), (p)->b3 = (_b3)
#define setXY4(p, _x0, _y0, _x1, _y1, _x2, _y2, _x3, _y3) \
    (p)->x0 = (_x0), (p)->y0 = (_y0), \
    (p)->x1 = (_x1), (p)->y1 = (_y1), \
    (p)->x2 = (_x2), (p)->y2 = (_y2), \
    (p)->x3 = (_x3), (p)->y3 = (_y3)

typedef struct {
    u8 active;
    u8 step;
    u8 type;
    u8 arg;
    u8 unk_04[4];
    s16 unk_08[4];
} EffectState;

typedef struct {
    POLY_G4 g4[2];
    POLY_F4 f4[2];
    s16 y;
    s16 timer;
} WipeWork;

typedef struct {
    EffectState state;
    DR_TPAGE tpage[2];
    WipeWork work;
} WipeEffect;

extern WipeEffect D_801C0158;
extern s32 D_80179768;
extern s32 D_80179770;

void func_8005881C(void *p, s32 abe);
void func_800588BC(POLY_F4 *p);
void func_800588E4(POLY_G4 *p);
void func_80058A40(DR_TPAGE *p, s32 dfe, s32 dtd, s32 tpage);
void func_80058768(s32 ot, void *p);

void func_8003A420(void) {
    s32 i;
    WipeWork *w;

    w = &D_801C0158.work;
    switch (D_801C0158.state.unk_04[0]) {
    case 0:
        D_801C0158.state.unk_04[0] = 1;
        func_80058A40(&D_801C0158.tpage[0], 0, 1, 0x40);
        func_80058A40(&D_801C0158.tpage[1], 0, 1, 0x40);
        w->y = -0x40;
        w->timer = 0;
        for (i = 0; i < 2; i++) {
            func_800588E4(&w->g4[i]);
            func_8005881C(&w->g4[i], 1);
            setRGB0(&w->g4[i], 0xFF, 0xFF, 0xFF);
            setRGB1(&w->g4[i], 0xFF, 0xFF, 0xFF);
            setRGB2(&w->g4[i], 0, 0, 0);
            setRGB3(&w->g4[i], 0, 0, 0);
            func_800588BC(&w->f4[i]);
            setRGB0(&w->f4[i], 0, 0, 0);
        }
    case 1:
        w->y += 2;
        if (w->y < 0xF0) {
            setXY4(&w->g4[D_80179770], 0, w->y, 0x200, w->y, 0, w->y + 0x40, 0x200, w->y + 0x40);
            setXY4(&w->f4[D_80179770], 0, 0, 0x200, 0, 0, w->y, 0x200, w->y);
            func_80058768(D_80179768 + 0x70, &w->g4[D_80179770]);
            func_80058768(D_80179768 + 0x70, &w->f4[D_80179770]);
            func_80058768(D_80179768 + 0x70, &D_801C0158.tpage[D_80179770]);
        } else {
            D_801C0158.state.step = 1;
            w->timer = 0x10;
            D_801C0158.state.unk_04[0]++;
            setXY4(&w->f4[D_80179770], 0, 0, 0x200, 0, 0, 0xF0, 0x200, 0xF0);
            func_80058768(D_80179768 + 0x70, &w->f4[0]);
        }
        break;
    case 2:
        w->timer--;
        if (w->timer == 0) {
            D_801C0158.state.unk_04[0] = 0;
            D_801C0158.state.step = 0;
        } else {
            setXY4(&w->f4[D_80179770], 0, 0, 0x200, 0, 0, 0xF0, 0x200, 0xF0);
            func_80058768(D_80179768 + 0x70, &w->f4[0]);
        }
        break;
    }
}
