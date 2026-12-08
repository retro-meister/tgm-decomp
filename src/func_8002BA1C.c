#include "game.h"

typedef struct {
    RECT clip;
    s16 ofs[2];
    RECT tw;
    u16 tpage;
    u8 dtd;
    u8 dfe;
    u8 isbg;
    u8 r0, g0, b0;
    u8 dr_env[0x40];
} DRAWENV;

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    s16 x1, y1;
} LINE_F2;

typedef struct {
    LINE_F2 line[2];
} GridLine;

typedef struct {
    GridLine lines[49];
    s32 seq;
} Grid;

#define GRID ((Grid *)0x801E6000)

extern char D_8006E6F8[];
extern char D_8006E718[];
extern char D_8006E730[];
extern u16 D_8007256C[];
extern u32 *D_80179768;

void func_8005018C(u32 *ot, void *prim);

void func_8002BA1C(void) {
    u32 *ot;
    s32 i;
    LINE_F2 *l;
    Grid *g;
    GridLine *p;

    g = GRID;
    p = GRID->lines;
    ot = &D_80179768[0x421];
    switch (D_801711D4->state[2]) {
    case 0:
        D_801711D4->state[2] = 1;
        ((DRAWENV *)0x801E8014)->r0 = 0;
        ((DRAWENV *)0x801E8014)->g0 = 0;
        ((DRAWENV *)0x801E8014)->b0 = 0;
        ((DRAWENV *)0x801E90EC)->r0 = 0;
        ((DRAWENV *)0x801E90EC)->g0 = 0;
        ((DRAWENV *)0x801E90EC)->b0 = 0;
        SetLineF2(&g->lines[47].line[0]);
        g->lines[47].line[0].r0 = 0xFF;
        g->lines[47].line[0].g0 = 0;
        g->lines[47].line[0].b0 = 0;
        g->lines[47].line[0].x0 = 0x1FF;
        g->lines[47].line[0].y0 = 0;
        g->lines[47].line[0].x1 = 0x1FF;
        g->lines[47].line[0].y1 = 0xF0;
        g->lines[47].line[1] = g->lines[47].line[0];
        SetLineF2(&g->lines[48].line[0]);
        g->lines[48].line[0].r0 = 0xFF;
        g->lines[48].line[0].g0 = 0;
        g->lines[48].line[0].b0 = 0;
        g->lines[48].line[0].x0 = 0;
        g->lines[48].line[0].y0 = 0xEF;
        g->lines[48].line[0].x1 = 0x1FF;
        g->lines[48].line[0].y1 = 0xEF;
        g->lines[48].line[1] = g->lines[48].line[0];
        for (i = 0; i < 15; i++) {
            l = &p[i].line[0];
            SetLineF2(l);
            if (i == 0 || i == 15 || i == 2 || i == 13) {
                l->r0 = 0xFF;
                l->g0 = 0;
                l->b0 = 0;
            } else {
                l->r0 = 0xFF;
                l->g0 = 0xFF;
                l->b0 = 0xFF;
            }
            l->x0 = 0;
            l->y0 = i * 16;
            l->x1 = 0x200;
            l->y1 = i * 16;
            p[i].line[1] = *l;
        }
        for (i = 15; i < 47; i++) {
            l = &p[i].line[0];
            SetLineF2(l);
            if (i == 15 || i == 47 || i == 17 || i == 45) {
                l->r0 = 0xFF;
                l->g0 = 0;
                l->b0 = 0;
            } else {
                l->r0 = 0xFF;
                l->g0 = 0xFF;
                l->b0 = 0xFF;
            }
            l->x0 = (i - 15) * 16;
            l->y0 = 0;
            l->x1 = (i - 15) * 16;
            l->y1 = 0xF0;
            p[i].line[1] = *l;
        }
        g->seq = 0;
    case 1:
        for (i = 0; i < 49; i++, p++) {
            func_8005018C(ot, &p->line[D_80179770]);
        }
        i = D_801C2120[0] & 0xF0FA;
        if (i != 0) {
            if (i == D_8007256C[g->seq]) {
                g->seq++;
            } else {
                g->seq = 0;
            }
        }
        if (D_8007256C[g->seq] == 0xFFFF) {
            D_801859A0 |= 2;
        }
        break;
    }
    func_8004AD28(0xA0, 0x18, D_8006E6F8, 0);
    func_8004AD28(0xA0, 0xD8, D_8006E718, 0);
    if (D_801859A0 & 2) {
        func_8004AD28(0x14, 0xBD, D_8006E730, 6);
    }
    if ((D_801C2128[0] & 0x880) == 0x880) {
        D_801711D4->state[0]--;
        for (i = 1; i < 7; i++) {
            D_801711D4->state[i] = 0;
        }
    }
}
