#include "common.h"
#include "psyq.h"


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
