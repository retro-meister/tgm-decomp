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
    TILE tile[2];
    s32 step;
    s32 level;
    s16 alpha;
} FadeWork;

typedef struct {
    EffectState state;
    DR_TPAGE tpage[2];
    FadeWork work;
} FadeEffect;

extern FadeEffect D_801C0158;
extern s32 D_80179768;
extern s32 D_80179770;

void func_8005881C(void *p, s32 abe);
void func_80058A40(DR_TPAGE *p, s32 dfe, s32 dtd, s32 tpage);
void func_80058984(TILE *p);
void func_80058768(s32 ot, void *p);

void func_80039DE8(void) {
    s32 i;
    FadeWork *w;

    w = &D_801C0158.work;
    switch (D_801C0158.state.unk_04[0]) {
    case 0:
        D_801C0158.state.unk_04[0] = 1;
        func_80058A40(&D_801C0158.tpage[0], 0, 1, 0x20);
        func_80058A40(&D_801C0158.tpage[1], 0, 1, 0x20);
        D_801C0158.state.unk_08[1] = 0;
        if (D_801C0158.state.unk_08[0] > 0) {
            w->step = 0xFF0000 / D_801C0158.state.unk_08[0];
            w->level = 0xFF0000 % D_801C0158.state.unk_08[0];
            w->alpha = w->level >> 16;
            for (i = 0; i < 2; i++) {
                func_80058984(&w->tile[i]);
                func_8005881C(&w->tile[i], 1);
                w->tile[i].x0 = 0;
                w->tile[i].y0 = 0;
                w->tile[i].w = 0x200;
                w->tile[i].h = 0xF0;
                w->tile[i].r0 = w->alpha;
                w->tile[i].g0 = w->alpha;
                w->tile[i].b0 = w->alpha;
            }
            func_80058768(D_80179768 + 0x70, &w->tile[D_80179770]);
            func_80058768(D_80179768 + 0x70, &D_801C0158.tpage[D_80179770]);
            break;
        }
        D_801C0158.state.step = 1;
        D_801C0158.state.unk_04[0]++;
        for (i = 0; i < 2; i++) {
            func_80058984(&w->tile[i]);
            func_8005881C(&w->tile[i], 0);
            w->tile[i].x0 = 0;
            w->tile[i].y0 = 0;
            w->tile[i].w = 0x200;
            w->tile[i].h = 0xF0;
            w->tile[i].r0 = 0;
            w->tile[i].g0 = 0;
            w->tile[i].b0 = 0;
        }
        func_80058768(D_80179768 + 0x70, &w->tile[D_80179770]);
        func_80058768(D_80179768 + 0x70, &D_801C0158.tpage[D_80179770]);
        break;
    case 1:
        if (D_801C0158.state.unk_08[1]++ < D_801C0158.state.unk_08[0]) {
            w->level += w->step;
            w->alpha = w->level >> 16;
            w->tile[D_80179770].r0 = w->alpha;
            w->tile[D_80179770].g0 = w->alpha;
            w->tile[D_80179770].b0 = w->alpha;
            func_80058768(D_80179768 + 0x70, &w->tile[D_80179770]);
            func_80058768(D_80179768 + 0x70, &D_801C0158.tpage[D_80179770]);
            break;
        }
        D_801C0158.state.step = 1;
        D_801C0158.state.unk_04[0]++;
        func_8005881C(&w->tile[0], 0);
        func_8005881C(&w->tile[1], 0);
        w->tile[0].r0 = 0xFF;
        w->tile[0].g0 = 0xFF;
        w->tile[0].b0 = 0xFF;
        w->tile[1].r0 = 0xFF;
        w->tile[1].g0 = 0xFF;
        w->tile[1].b0 = 0xFF;
        func_80058768(D_80179768 + 0x70, &w->tile[D_80179770]);
        func_80058768(D_80179768 + 0x70, &D_801C0158.tpage[D_80179770]);
        break;
    case 2:
        func_80058768(D_80179768 + 0x70, &w->tile[D_80179770]);
        func_80058768(D_80179768 + 0x70, &D_801C0158.tpage[D_80179770]);
        break;
    }
}
