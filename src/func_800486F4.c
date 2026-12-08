#include "game.h"

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    s16 x1, y1;
    s16 x2, y2;
    u32 pad;
} LINE_F3;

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
    u8 r1, g1, b1, p1;
    s16 x1, y1;
} LINE_G2;

typedef struct {
    POLY_G4 bar[3][2];
    POLY_G4 frame[2];
    LINE_F3 l3[2][2];
    LINE_F2 l2[2][3];
    LINE_G2 lg[2][3];
    DR_TPAGE tp0[2];
    DR_TPAGE tp1[2];
    DR_TPAGE tp2[2];
} MeterPrims;

typedef struct {
    s16 state;
    s16 timer;
    s16 level;
    s16 unk6[6];
    s16 flag;
    s16 unk14;
} Meter;

typedef struct {
    u16 x;
    u16 unk2;
    u16 y;
    u16 unk6;
} MeterPos;

extern u8 *D_80179768;
extern s32 D_800748BC;
extern MeterPos D_800748C0[2];
extern MeterPrims D_8013DC48[2];
extern Meter D_8013E158[2];

void func_80048BA8(Meter *m, POLY_G4 *poly, s16 i, PlayerState *pl);
void func_8005018C(u8 *ot, void *prim);

void func_800486F4(void) {
    s16 j;
    s16 i;
    s16 h;
    MeterPrims *p;
    u8 *ot;
    PlayerState *pl;
    Meter *m;
    POLY_G4 *poly;
    s16 lv;
    s32 x0, x1, y, y1;

    ot = D_80179768 + 0x204;
    p = &D_8013DC48[D_80179770];
    for (i = 0; i < 2; i++) {
        pl = &D_80176938[i];
        m = &D_8013E158[i];
        if (D_800748BC != 0) {
            lv = m->level;
        } else {
            lv = m->level = pl->unk_38;
        }
        if (lv >= 2) {
            m->flag = 1;
        }
        for (;;) {
            switch (m->state) {
            case 0:
                h = lv * 3;
                if (m->flag == 1 && lv == 0) {
                    m->state = 1;
                    continue;
                }
                break;
            case 1:
                h = 60;
                if (m->flag == 1 && lv == 1) {
                    m->timer = 0;
                    m->state = 2;
                    continue;
                }
                break;
            case 2:
                h = 60;
                if (pl->unk_AB != 0 || (m->flag == 1 && lv != 1)) {
                    m->state = 0;
                    continue;
                }
                break;
            }
            break;
        }
        switch (m->state) {
        case 0:
            poly = &p->bar[0][i];
            break;
        case 1:
            poly = &p->bar[1][i];
            break;
        case 2:
            poly = &p->bar[2][i];
            break;
        }
        if (!(D_801C1208 & 3)) {
            func_80048BA8(m, poly, i, pl);
        }
        x0 = D_800748C0[i].x + 1;
        x1 = D_800748C0[i].x + 8;
        y = D_800748C0[i].y;
        y1 = y + 0x3D;
        poly->x0 = x0;
        poly->y0 = y - (s16)(h - 0x3D);
        poly->x1 = x1;
        poly->y1 = y - (s16)(h - 0x3D);
        poly->x2 = x0;
        poly->y2 = y1;
        poly->x3 = x1;
        poly->y3 = y1;
        func_8005018C(ot, poly);
        func_8005018C(ot, &p->tp1[i]);
        func_8005018C(ot, &p->l3[i][0]);
        func_8005018C(ot, &p->l3[i][1]);
        poly = &p->frame[i];
        poly->x0 = x0;
        poly->y0 = y + 1;
        poly->x1 = x1;
        poly->y1 = y + 1;
        poly->x2 = x0;
        poly->y2 = y1;
        poly->x3 = x1;
        poly->y3 = y1;
        func_8005018C(ot + 4, poly);
        func_8005018C(ot + 4, &p->tp2[i]);
        func_8005018C(ot, &p->l2[i][0]);
        func_8005018C(ot, &p->l2[i][1]);
        func_8005018C(ot, &p->l2[i][2]);
        for (j = 0; j < 3; j++) {
            func_8005018C(ot, &p->lg[i][j]);
        }
        func_8005018C(ot, &p->tp0[i]);
    }
}
