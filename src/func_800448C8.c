#include "game.h"

typedef struct {
    POLY_G4 bg[2];
    POLY_G4 shadeA[6];
    POLY_G4 shadeB[6];
    SPRT spr[2];
    SPRT row[2][3];
    DR_TPAGE tpage[2];
} HudPrims;

typedef struct {
    s16 x, y;
} Pos16;

typedef struct {
    s16 w, h;
    s16 u, v;
    s16 x, y;
} SprDef;

extern HudPrims D_80170698[2];
extern SprDef D_80074768[2];
extern SprDef D_80074780[3];
extern Pos16 D_800747A4[6];
extern SPRT D_8013C7E8[2][96];
extern s16 D_8013D6E8[2];
extern SPRT D_8013D6F8[2][8];
extern s16 D_8013D838[2];
extern u16 D_8013D848[16];
extern u16 D_8013D868;
extern DR_TPAGE D_8013D878[2];
extern DR_TPAGE D_8013D888[2];
extern DR_TPAGE D_8013D898[2];
extern DR_TPAGE D_8013D8A8[2];

u16 func_80051DCC(s32 arg0);
u16 func_80051E48(s32 x, s32 y);
u16 func_80058678(s32 arg0, s32 arg1);
u16 func_8005863C(s32 tp, s32 abr, s32 x, s32 y);
void func_8005881C(void *p, s32 abe);
void func_80058844(void *p, s32 tge);
void func_800588E4(POLY_G4 *p);
void func_80058934(SPRT *p);
void func_80058A40(DR_TPAGE *p, s32 dfe, s32 dtd, s32 tpage);
void func_80046A10(void);

void func_800448C8(void) {
    HudPrims *h;
    POLY_G4 *g;
    SPRT *s;
    s32 i, j, k;

    D_8013D868 = func_80051DCC(1);
    for (j = 0; j < 16; j++) {
        if (j == 0) {
            D_8013D848[0] = func_80051E48(0, 0);
        } else if (j == 8 || j == 15) {
            D_8013D848[j] = func_80058678(0x3E0, j == 8 ? 0x10 : 0x11);
        } else {
            D_8013D848[j] = func_80058678(0x3E0, j);
        }
    }

    for (i = 0; i < 2; i++) {
        h = &D_80170698[i];
        func_80058A40(&h->tpage[0], 0, 1, D_8013D868);
        func_80058A40(&h->tpage[1], 0, 1, D_8013D868);

        g = &h->bg[0];
        func_800588E4(g);
        g->r0 = 0x80;
        g->g0 = 0x80;
        g->b0 = 0x80;
        g->r1 = 0x80;
        g->g1 = 0x80;
        g->b1 = 0x80;
        g->r2 = 0xFF;
        g->g2 = 0xFF;
        g->b2 = 0xFF;
        g->r3 = 0xFF;
        g->g3 = 0xFF;
        g->b3 = 0xFF;
        g->x0 = 0xF;
        g->y0 = 0x2D;
        g->x1 = 0x140;
        g->y1 = 0x2D;
        g->x2 = 0xF;
        g->y2 = 0x2F;
        g->x3 = 0x140;
        g->y3 = 0x2F;

        g = &h->bg[1];
        func_800588E4(g);
        g->r0 = 0x80;
        g->g0 = 0x80;
        g->b0 = 0x80;
        g->r1 = 0x80;
        g->g1 = 0x80;
        g->b1 = 0x80;
        g->r2 = 0xFF;
        g->g2 = 0xFF;
        g->b2 = 0xFF;
        g->r3 = 0xFF;
        g->g3 = 0xFF;
        g->b3 = 0xFF;
        g->x0 = 0;
        g->y0 = 0x91;
        g->x1 = 0x12C;
        g->y1 = 0x91;
        g->x2 = 0;
        g->y2 = 0x93;
        g->x3 = 0x12C;
        g->y3 = 0x93;

        k = func_8005863C(0, 2, 0, 0);
        func_80058A40(&D_8013D878[i], 0, 1, k);
        k = func_8005863C(1, 1, 0, 0);
        func_80058A40(&D_8013D888[i], 0, 1, k);
        k = func_8005863C(0, 2, 0, 0);
        func_80058A40(&D_8013D898[i], 0, 1, k);
        k = func_8005863C(1, 1, 0, 0);
        func_80058A40(&D_8013D8A8[i], 0, 1, k);

        for (j = 0; j < 6; j++) {
            g = &h->shadeA[j];
            func_800588E4(g);
            func_8005881C(g, 1);
            g->r0 = 8;
            g->g0 = 8;
            g->b0 = 8;
            g->r1 = 8;
            g->g1 = 8;
            g->b1 = 8;
            g->r2 = 0x80;
            g->g2 = 0x80;
            g->b2 = 0x80;
            g->r3 = 0x80;
            g->g3 = 0x80;
            g->b3 = 0x80;
            g->x0 = D_800747A4[j].x;
            g->y0 = D_800747A4[j].y;
            g->x1 = D_800747A4[j].x + 0x10A;
            g->y1 = D_800747A4[j].y;
            g->x2 = D_800747A4[j].x;
            g->y2 = D_800747A4[j].y + 0xC;
            g->x3 = D_800747A4[j].x + 0x10A;
            g->y3 = D_800747A4[j].y + 0xC;

            g = &h->shadeB[j];
            func_800588E4(g);
            func_8005881C(g, 1);
            g->r0 = 8;
            g->g0 = 8;
            g->b0 = 8;
            g->r1 = 8;
            g->g1 = 8;
            g->b1 = 8;
            g->r2 = 0x80;
            g->g2 = 0x80;
            g->b2 = 0x80;
            g->r3 = 0x80;
            g->g3 = 0x80;
            g->b3 = 0x80;
            g->x0 = D_800747A4[j].x;
            g->y0 = D_800747A4[j].y;
            g->x1 = D_800747A4[j].x + 0x10A;
            g->y1 = D_800747A4[j].y;
            g->x2 = D_800747A4[j].x;
            g->y2 = D_800747A4[j].y + 0xC;
            g->x3 = D_800747A4[j].x + 0x10A;
            g->y3 = D_800747A4[j].y + 0xC;
        }

        for (k = 0; k < 2; k++) {
            s = &h->spr[k];
            func_80058934(s);
            func_80058844(s, 1);
            s->w = D_80074768[k].w;
            s->h = D_80074768[k].h;
            s->u0 = D_80074768[k].u;
            s->v0 = D_80074768[k].v;
            s->r0 = 0x80;
            s->g0 = 0x80;
            s->b0 = 0x80;
            s->x0 = D_80074768[k].x;
            s->y0 = D_80074768[k].y;
            s->clut = D_8013D848[0];
        }

        for (j = 0; j < 2; j++) {
            for (k = 0; k < 3; k++) {
                s = &h->row[j][k];
                func_80058934(s);
                func_80058844(s, 1);
                s->w = D_80074780[k].w;
                s->h = D_80074780[k].h;
                s->u0 = D_80074780[k].u;
                s->v0 = D_80074780[k].v;
                s->r0 = 0x80;
                s->g0 = 0x80;
                s->b0 = 0x80;
                s->x0 = D_80074780[k].x;
                s->y0 = j ? 0x98 : 0x34;
                s->clut = D_8013D848[0];
            }
        }

        D_8013D6E8[1] = 0;
        D_8013D6E8[0] = 0;
        for (j = 0; j < 96; j++) {
            s = &D_8013C7E8[i][j];
            func_80058934(s);
            func_80058844(s, 0);
            s->w = 0xC;
            s->h = 0xC;
            s->b0 = 0x80;
            s->g0 = 0x80;
            s->r0 = 0x80;
            s->clut = D_8013D848[0];
        }

        D_8013D838[1] = 0;
        D_8013D838[0] = 0;
        for (j = 0; j < 8; j++) {
            s = &D_8013D6F8[i][j];
            func_80058934(s);
            func_80058844(s, 0);
            s->w = 0x10;
            s->h = 0xC;
            s->b0 = 0x80;
            s->g0 = 0x80;
            s->r0 = 0x80;
            s->clut = D_8013D848[0];
        }
    }
    func_80046A10();
}
