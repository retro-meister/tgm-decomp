#include "game.h"
#include "psyq.h"

typedef struct {
    TILE tile[2];
    s32 step;
    s32 level;
    s16 alpha;
} FadeWork;
extern s32 D_80179768;
void func_8005881C(void *p, s32 abe);
void func_80058A40(DR_TPAGE *p, s32 dfe, s32 dtd, s32 tpage);
void func_80058984(TILE *p);
typedef struct {
    POLY_G4 g4[2];
    POLY_F4 f4[2];
    s16 y;
    s16 timer;
} WipeWork;
typedef struct {
    EffectState state;
    DR_TPAGE tpage[2];
    union {
        FadeWork fade;
        WipeWork wipe;
    } work;
} Effect;
Effect D_801C0158;
void func_800588BC(POLY_F4 *p);
void func_800588E4(POLY_G4 *p);

void func_800397B4(void);
void func_80039B34(void);
void func_80039DE8(void);
void func_8003A16C(void);
void func_800396DC(void);
void func_8003A420(void);

void (*D_80074148[])(void) = {
    func_800397B4, func_80039B34, func_80039DE8, func_8003A16C, func_800396DC, func_800396DC,
    func_8003A420,
};

void func_800396DC(void) {
}

void func_800396E4(void)
{
    s32 i;

    D_801C0158.state.active = 0;
    D_801C0158.state.arg = 0;
    D_801C0158.state.type = 0;
    for (i = 0; i < 4; i++) {
        D_801C0158.state.unk_08[i] = 0;
        D_801C0158.state.unk_04[i] = 0;
    }
}

s32 func_80039728(u8 type, u8 arg, s16 timer)
{
    if (D_801C0158.state.active == 0) {
        D_801C0158.state.active = 1;
        D_801C0158.state.step = 0;
        D_801C0158.state.type = type;
        D_801C0158.state.arg = arg;
        D_801C0158.state.unk_08[0] = timer;
        return 0;
    }
    return 1;
}

void func_80039768(void)
{
    if (D_801C0158.state.active) {
        D_80074148[D_801C0158.state.type]();
    }
}

void func_800397B4(void) {
    s32 i;
    FadeWork *w;

    w = &D_801C0158.work.fade;
    switch (D_801C0158.state.unk_04[0]) {
    case 0:
        D_801C0158.state.unk_04[0] = 1;
        func_80058A40(&D_801C0158.tpage[0], 0, 1, 0x40);
        func_80058A40(&D_801C0158.tpage[1], 0, 1, 0x40);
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
        w->tile[0].r0 = 0;
        w->tile[0].g0 = 0;
        w->tile[0].b0 = 0;
        w->tile[1].r0 = 0;
        w->tile[1].g0 = 0;
        w->tile[1].b0 = 0;
        func_80058768(D_80179768 + 0x70, &w->tile[D_80179770]);
        func_80058768(D_80179768 + 0x70, &D_801C0158.tpage[D_80179770]);
        break;
    case 2:
        func_80058768(D_80179768 + 0x70, &w->tile[D_80179770]);
        func_80058768(D_80179768 + 0x70, &D_801C0158.tpage[D_80179770]);
        break;
    }
}

void func_80039B34(void) {
    s32 i;
    FadeWork *w;

    w = &D_801C0158.work.fade;
    switch (D_801C0158.state.unk_04[0]) {
    case 0:
        D_801C0158.state.unk_04[0] = 1;
        func_80058A40(&D_801C0158.tpage[0], 0, 1, 0x40);
        func_80058A40(&D_801C0158.tpage[1], 0, 1, 0x40);
        D_801C0158.state.unk_08[1] = 0;
        if (D_801C0158.state.unk_08[0] > 0) {
            w->step = 0xFF0000 / D_801C0158.state.unk_08[0];
            w->level = 0xFF0000 - 0xFF0000 % D_801C0158.state.unk_08[0];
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
        break;
    case 1:
        if (D_801C0158.state.unk_08[1]++ < D_801C0158.state.unk_08[0]) {
            w->level -= w->step;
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
        break;
    case 2:
        D_801C0158.state.active = 0;
        D_801C0158.state.arg = 0;
        D_801C0158.state.type = 0;
        {
            s32 j;
            for (j = 0; j < 4; j++) {
                D_801C0158.state.unk_08[j] = 0;
                D_801C0158.state.unk_04[j] = 0;
            }
        }
        break;
    }
}

void func_80039DE8(void) {
    s32 i;
    FadeWork *w;

    w = &D_801C0158.work.fade;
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

void func_8003A16C(void) {
    s32 i;
    FadeWork *w;

    w = &D_801C0158.work.fade;
    switch (D_801C0158.state.unk_04[0]) {
    case 0:
        D_801C0158.state.unk_04[0] = 1;
        func_80058A40(&D_801C0158.tpage[0], 0, 1, 0x20);
        func_80058A40(&D_801C0158.tpage[1], 0, 1, 0x20);
        D_801C0158.state.unk_08[1] = 0;
        if (D_801C0158.state.unk_08[0] > 0) {
            w->step = 0xFF0000 / D_801C0158.state.unk_08[0];
            w->level = 0xFF0000 - 0xFF0000 % D_801C0158.state.unk_08[0];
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
        break;
    case 1:
        if (D_801C0158.state.unk_08[1]++ < D_801C0158.state.unk_08[0]) {
            w->level -= w->step;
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
        break;
    case 2:
        D_801C0158.state.active = 0;
        D_801C0158.state.arg = 0;
        D_801C0158.state.type = 0;
        {
            s32 j;
            for (j = 0; j < 4; j++) {
                D_801C0158.state.unk_08[j] = 0;
                D_801C0158.state.unk_04[j] = 0;
            }
        }
        break;
    }
}

void func_8003A420(void) {
    s32 i;
    WipeWork *w;

    w = &D_801C0158.work.wipe;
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
