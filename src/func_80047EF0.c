#include "game.h"

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    s16 x1, y1;
} LINE_F2;

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    s16 x1, y1;
    s16 x2, y2;
    u32 pad;
} LINE_F3;

typedef struct {
    POLY_G4 bg[2];
    POLY_G4 bar[2];
    POLY_G4 back[2];
    POLY_G4 shade[2];
    LINE_F3 frame[2][2];
    LINE_F2 tick[2][3];
    SPRT icon[2][3];
    DR_TPAGE tpage0[2];
    DR_TPAGE tpage1[2];
    DR_TPAGE tpage2[2];
} Gauge;

typedef struct {
    u8 pad00[0xC];
    s16 unk0C;
    s16 unk0E;
    s16 unk10;
    u8 pad12[4];
} GaugeState;

typedef struct {
    u16 x;
    u16 pad02;
    u16 y;
    u16 pad06;
} GaugePos;

extern Gauge D_8013DC48[2];
extern GaugeState D_8013E158[2];
extern GaugePos D_800748C0[];

void func_80055EEC(void *p, s32 c, s32 n);
u16 func_8005863C(s32 tp, s32 abr, s32 x, s32 y);
void func_80058A40(DR_TPAGE *p, s32 dfe, s32 dtd, s32 tpage);
void func_800588E4(POLY_G4 *p);
void func_8005881C(void *p, s32 abe);
void func_800589C0(LINE_F3 *p);
void func_80058934(SPRT *p);
u16 func_80051DCC(s32 a);
u16 func_80051E48(s32 a, s32 b);

void func_80047EF0(void) {
    s16 j, i;
    Gauge *g;
    POLY_G4 *pg;
    LINE_F3 *lf;
    LINE_F2 *ln;
    SPRT *sp;
    s16 y, x;

    func_80055EEC(D_8013DC48, 0, sizeof(D_8013DC48));
    func_80055EEC(D_8013E158, 0, sizeof(D_8013E158));
    for (i = 0; i < 2; i++) {
        g = &D_8013DC48[i];
        D_8013E158[i].unk0C = D_8013E158[i].unk0E = D_8013E158[i].unk10 = -1;
        for (j = 0; j < 2; j++) {
            func_80058A40(&g->tpage1[j], 0, 1, func_8005863C(1, 1, 0, 0));
            func_80058A40(&g->tpage2[j], 0, 1, func_8005863C(0, 2, 0, 0));

            pg = &g->bg[j];
            func_800588E4(pg);
            pg->r0 = 0;
            pg->g0 = 0xFF;
            pg->b0 = 0;
            pg->r1 = 0;
            pg->g1 = 0xFF;
            pg->b1 = 0;
            pg->r2 = 0;
            pg->g2 = 0xA0;
            pg->b2 = 0;
            pg->r3 = 0;
            pg->g3 = 0xA0;
            pg->b3 = 0;

            pg = &g->bar[j];
            func_800588E4(pg);
            pg->r0 = 0xC8;
            pg->g0 = 0;
            pg->b0 = 0;
            pg->r1 = 0xC8;
            pg->g1 = 0;
            pg->b1 = 0;
            pg->r2 = 0xC8;
            pg->g2 = 0xC8;
            pg->b2 = 0;
            pg->r3 = 0xC8;
            pg->g3 = 0xC8;
            pg->b3 = 0;

            pg = &g->shade[j];
            func_800588E4(pg);
            func_8005881C(pg, 1);
            pg->r0 = 0x78;
            pg->g0 = 0x78;
            pg->b0 = 0x78;
            pg->r1 = 0x78;
            pg->g1 = 0x78;
            pg->b1 = 0x78;
            pg->r2 = 0x78;
            pg->g2 = 0x78;
            pg->b2 = 0x78;
            pg->r3 = 0x78;
            pg->g3 = 0x78;
            pg->b3 = 0x78;

            func_800588E4(&g->back[j]);

            lf = g->frame[j];
            x = D_800748C0[j].x;
            y = D_800748C0[j].y;
            func_800589C0(lf);
            lf->r0 = 0xC8;
            lf->g0 = 0xC8;
            lf->b0 = 0xC8;
            lf->x0 = x;
            lf->y0 = y;
            lf->x1 = x + 8;
            lf->y1 = y;
            lf->x2 = x + 8;
            lf->y2 = y + 0x3D;
            lf++;
            func_800589C0(lf);
            lf->r0 = 0xC8;
            lf->g0 = 0xC8;
            lf->b0 = 0xC8;
            lf->x0 = x;
            lf->y0 = y;
            lf->x1 = x;
            lf->y1 = y + 0x3D;
            lf->x2 = x + 8;
            lf->y2 = y + 0x3D;

            if (j == 0) {
                x = D_800748C0[0].x + 10;
            } else {
                x = D_800748C0[j].x - 5;
            }
            ln = &g->tick[j][0];
            y = D_800748C0[j].y;
            SetLineF2(ln);
            ln->r0 = 0xC8;
            ln->g0 = 0xC8;
            ln->b0 = 0xC8;
            ln->x0 = x;
            ln->y0 = y;
            ln->x1 = x + 3;
            ln->y1 = y;
            ln = &g->tick[j][1];
            SetLineF2(ln);
            y += 0x1F;
            ln->r0 = 0xC8;
            ln->g0 = 0xC8;
            ln->b0 = 0xC8;
            ln->x0 = x;
            ln->y0 = y;
            ln->x1 = x + 3;
            ln->y1 = y;
            ln = &g->tick[j][2];
            SetLineF2(ln);
            y += 0x1E;
            ln->r0 = 0xC8;
            ln->g0 = 0xC8;
            ln->b0 = 0xC8;
            ln->x0 = x;
            ln->y0 = y;
            ln->x1 = x + 3;
            ln->y1 = y;

            func_80058A40(&g->tpage0[j], 1, 0, func_80051DCC(0));

            sp = &g->icon[j][0];
            func_80058934(sp);
            sp->clut = func_80051E48(0, 0);
            sp->w = 0x14;
            sp->h = 0xE;
            sp->r0 = 0x80;
            sp->g0 = 0x80;
            sp->b0 = 0x80;
            x = D_800748C0[j].x;
            y = D_800748C0[j].y;
            if (j == 0) {
                sp->x0 = x;
                sp->y0 = y - 0x12;
                sp->u0 = 0;
                sp->v0 = 0xDF;
            } else {
                sp->x0 = x - 10;
                sp->y0 = y - 0x12;
                sp->u0 = 0x18;
                sp->v0 = 0xDF;
            }

            sp = &g->icon[j][1];
            func_80058934(sp);
            sp->clut = func_80051E48(0, 0);
            sp->u0 = 0x38;
            sp->v0 = 0xDF;
            sp->w = 4;
            sp->h = 6;
            sp->r0 = 0x80;
            sp->g0 = 0x80;
            sp->b0 = 0x80;
            if (j == 0) {
                sp->x0 = x + 0x10;
                sp->y0 = y;
            } else {
                sp->x0 = x - 0xB;
                sp->y0 = y;
            }

            sp = &g->icon[j][2];
            func_80058934(sp);
            sp->clut = func_80051E48(0, 0);
            sp->u0 = 0x30;
            sp->v0 = 0xDF;
            sp->w = 4;
            sp->h = 6;
            sp->r0 = 0x80;
            sp->g0 = 0x80;
            sp->b0 = 0x80;
            if (j == 0) {
                sp->x0 = x + 0x10;
                sp->y0 = y + 0x38;
            } else {
                sp->x0 = x - 0xB;
                sp->y0 = y + 0x38;
            }
        }
    }
}
