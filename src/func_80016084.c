#include "game.h"
#include "gtemac.h"

typedef struct {
    POLY_FT4 prim[2];
    SVECTOR v[4];
    u8 pad_70[0x08];
} CellPrim;

typedef struct {
    POLY_F4 prim[2];
    u8 pad_30[0x04];
    SVECTOR v[4];
    u8 pad_54[0x08];
} BarPrim;

typedef struct {
    s16 count;
    s16 type;
} PrimHeader;

typedef struct {
    PrimHeader hdr;
    CellPrim cells[1];
} CellModel;

typedef struct {
    PrimHeader hdr;
    BarPrim bars[1];
} BarModel;

typedef struct {
    u32 tag;
    u32 color;
    u32 xy0;
    u32 xy1;
} LinePrim;

typedef struct {
    DR_TPAGE tpage[2];
} FieldTPage;

extern SVECTOR *D_80185BC8;
extern s32 *D_80176924;
extern s32 *D_80176928;
extern s32 *D_8017692C;
extern u8 D_800721A4[][2];
extern u8 D_800721CB[];
extern u8 D_801859B8[];
extern u32 *D_80179768;
extern u8 D_8012B010[][2][8];
extern u8 D_80117E10[][0x48EC];

void func_80060C3C(PlayerState *p);
void func_80060CCC(PlayerState *p);
s32 func_80060F9C(s32 a, s32 b, s32 c);
void func_80050BD0(void *obj, void *ot, s32 idx);
void func_8005018C(u32 *ot, void *prim);
void func_800174B8(PlayerState *p, void *arg1);

void func_80016084(PlayerState *p, CellModel *cellModel, BarModel *barModel, LinePrim *line) {
    s32 sz0;
    s32 sz1;
    s32 i;
    s32 j;
    PrimHeader *cellHdr;
    PrimHeader *barHdr;
    CellPrim *cell;
    BarPrim *bar;
    POLY_FT4 *ft;
    POLY_F4 *f;
    SVECTOR *sv;
    s32 front;
    s32 left;
    s32 x0;
    s32 x1;
    s32 y0;
    s32 y1;
    s32 c;
    u8 item;
    u8 u;
    u8 v;
    u16 clut;
    u8 pal;
    u8 alpha;

    alpha = D_80179764[p->unk_34] * 255 / 100;
    func_80060C3C(p);
    func_80060CCC(p);
    sv = (SVECTOR *)0x1F800000;
    D_80185BC8->vx = 0;
    D_80185BC8->vy = 100;
    D_80185BC8->vz = 0;
    gte_ldv0(D_80185BC8);
    gte_rtps();
    gte_stsxy(D_80176924);
    D_80185BC8->vx = 100;
    gte_ldv0(D_80185BC8);
    gte_rtps();
    gte_stsxy(D_80176928);
    D_80185BC8->vy = 0;
    gte_ldv0(D_80185BC8);
    gte_rtps();
    gte_stsxy(D_8017692C);
    front = func_80060F9C(*D_80176924, *D_80176928, *D_8017692C) >= 0;
    D_80185BC8->vx = 0;
    D_80185BC8->vy = 100;
    D_80185BC8->vz = 0;
    gte_ldv0(D_80185BC8);
    gte_rtps();
    gte_stsxy(D_80176924);
    D_80185BC8->vz = 100;
    gte_ldv0(D_80185BC8);
    gte_rtps();
    gte_stsxy(D_80176928);
    D_80185BC8->vy = 0;
    gte_ldv0(D_80185BC8);
    gte_rtps();
    gte_stsxy(D_8017692C);
    y0 = 14;
    y1 = 28;
    left = func_80060F9C(*D_80176924, *D_80176928, *D_8017692C) >= 0;
    cell = cellModel->cells;
    cellHdr = &cellModel->hdr;
    bar = barModel->bars;
    barHdr = &barModel->hdr;
    pal = p->unk_34 * 3;
    for (i = 1; i < 21; i++) {
        x0 = -70;
        x1 = -56;
        for (j = 1; j < 11; j++) {
            c = p->field[i][j];
            if (c & 0x100) {
                item = D_800721CB[(c >> 11) & 0x1F];
            } else {
                item = 0;
            }
            if (c != 0 && !(c & 0x200)) {
                ft = &cell->prim[D_80179770];
                if (front) {
                    cell->v[0].vx = x0;
                    cell->v[0].vy = y1;
                    cell->v[0].vz = 5;
                    cell->v[1].vx = x1;
                    cell->v[1].vy = y1;
                    cell->v[1].vz = 5;
                    cell->v[2].vx = x0;
                    cell->v[2].vy = y0;
                    cell->v[2].vz = 5;
                    cell->v[3].vx = x1;
                    cell->v[3].vy = y0;
                    cell->v[3].vz = 5;
                    ft->r0 = ft->g0 = ft->b0 = 0x46;
                } else {
                    cell->v[0].vx = x1;
                    cell->v[0].vy = y1;
                    cell->v[0].vz = -5;
                    cell->v[1].vx = x0;
                    cell->v[1].vy = y1;
                    cell->v[1].vz = -5;
                    cell->v[2].vx = x1;
                    cell->v[2].vy = y0;
                    cell->v[2].vz = -5;
                    cell->v[3].vx = x0;
                    cell->v[3].vy = y0;
                    cell->v[3].vz = -5;
                    ft->r0 = ft->g0 = ft->b0 = 0x60;
                }
                v = 10;
                switch (c & 0xF0) {
                case 0x10:
                    u = 10;
                    clut = (((item >> 1) + (pal + 0x1F8)) << 6) | 1;
                    break;
                case 0x20:
                    u = 50;
                    clut = (((item >> 1) + (pal + 0x1F8)) << 6) | 9;
                    break;
                case 0x30:
                    u = 70;
                    clut = (((item >> 1) + (pal + 0x1F8)) << 6) | 10;
                    break;
                default:
                    u = 10;
                    if (p->flags & 0x20000000) {
                        clut = (((item >> 1) + (pal + 0x1F8)) << 6) | 1;
                    } else {
                        clut = (((item >> 1) + (pal + 0x1F8)) << 6) | (c & 0xF);
                    }
                    break;
                }
                if (item != 0) {
                    c = (c >> 11) & 0x1F;
                    c--;
                    u = D_800721A4[c][0] + 10;
                    v = D_800721A4[c][1] + 10;
                }
                if ((p->flags & 0x1000) && (c & 0xF) == D_801859B8[p->unk_34]) {
                    u = 10;
                    v = 50;
                    clut = ((pal + 0x1F8) << 6) + 1;
                }
                ft->clut = clut;
                if (p->flags & 0x10000000) {
                    if (p->unk_88[2] != 0x800) {
                        ft->u0 = u - 1;
                        ft->v0 = v - 1;
                        ft->u1 = u + 7;
                        ft->v1 = v - 1;
                        ft->u2 = u - 1;
                        ft->v2 = v + 7;
                        ft->u3 = u + 7;
                        ft->v3 = v + 7;
                    } else {
                        ft->u0 = u;
                        ft->v0 = v;
                        ft->u1 = u + 8;
                        ft->v1 = v;
                        ft->u2 = u;
                        ft->v2 = v + 8;
                        ft->u3 = u + 8;
                        ft->v3 = v + 8;
                    }
                } else {
                    if (p->unk_88[2] == -0x800) {
                        ft->u0 = u - 1;
                        ft->v0 = v - 1;
                        ft->u1 = u + 7;
                        ft->v1 = v - 1;
                        ft->u2 = u - 1;
                        ft->v2 = v + 7;
                        ft->u3 = u + 7;
                        ft->v3 = v + 7;
                    } else {
                        ft->u0 = u;
                        ft->v0 = v;
                        ft->u1 = u + 8;
                        ft->v1 = v;
                        ft->u2 = u;
                        ft->v2 = v + 8;
                        ft->u3 = u + 8;
                        ft->v3 = v + 8;
                    }
                }
                cell++;
                if (p->field[i + 1][j] == 0) {
                    bar->v[0].vx = x1;
                    bar->v[0].vy = y1;
                    bar->v[0].vz = 5;
                    bar->v[1].vx = x0;
                    bar->v[1].vy = y1;
                    bar->v[1].vz = 5;
                    bar->v[2].vx = x1;
                    bar->v[2].vy = y1;
                    bar->v[2].vz = -5;
                    bar->v[3].vx = x0;
                    bar->v[3].vy = y1;
                    bar->v[3].vz = -5;
                    f = &bar->prim[D_80179770];
                    bar++;
                    f->r0 = f->g0 = f->b0 = 0x40;
                    f->code &= ~2;
                }
                if (p->field[i - 1][j] == 0) {
                    bar->v[0].vx = x1;
                    bar->v[0].vy = y0;
                    bar->v[0].vz = -5;
                    bar->v[1].vx = x0;
                    bar->v[1].vy = y0;
                    bar->v[1].vz = -5;
                    bar->v[2].vx = x1;
                    bar->v[2].vy = y0;
                    bar->v[2].vz = 5;
                    bar->v[3].vx = x0;
                    bar->v[3].vy = y0;
                    bar->v[3].vz = 5;
                    f = &bar->prim[D_80179770];
                    bar++;
                    f->r0 = f->g0 = f->b0 = 8;
                    f->code &= ~2;
                }
                if (left) {
                    if (p->field[i][j - 1] == 0) {
                        bar->v[0].vx = x0;
                        bar->v[0].vy = y1;
                        bar->v[0].vz = -5;
                        bar->v[1].vx = x0;
                        bar->v[1].vy = y1;
                        bar->v[1].vz = 5;
                        bar->v[2].vx = x0;
                        bar->v[2].vy = y0;
                        bar->v[2].vz = -5;
                        bar->v[3].vx = x0;
                        bar->v[3].vy = y0;
                        bar->v[3].vz = 5;
                        f = &bar->prim[D_80179770];
                        bar++;
                        f->r0 = f->g0 = f->b0 = 0x10;
                        f->code &= ~2;
                    }
                } else if (p->field[i][j + 1] == 0) {
                    bar->v[0].vx = x1;
                    bar->v[0].vy = y1;
                    bar->v[0].vz = 5;
                    bar->v[1].vx = x1;
                    bar->v[1].vy = y1;
                    bar->v[1].vz = -5;
                    bar->v[2].vx = x1;
                    bar->v[2].vy = y0;
                    bar->v[2].vz = 5;
                    bar->v[3].vx = x1;
                    bar->v[3].vy = y0;
                    bar->v[3].vz = -5;
                    f = &bar->prim[D_80179770];
                    bar++;
                    f->r0 = f->g0 = f->b0 = 0x20;
                    f->code &= ~2;
                }
            } else if ((((p->unk_34 == 0) ? (D_801C1208 & 0x200) : (D_801C1208 & 0x400)) && (p->flags & 1)) || D_801C0068.unk_03 != 0) {
                if (!(p->flags & 0x10000)) {
                    if (p->field[i + 1][j] != 0 && i - 1 < 21) {
                        sv[0].vx = x0;
                        sv[0].vy = y1;
                        sv[0].vz = 5;
                        sv[1].vx = x1;
                        sv[1].vy = y1;
                        sv[1].vz = 5;
                        func_8005881C(line, 0);
                        gte_ldv0((SVECTOR *)0x1F800000);
                        gte_rtps();
                        gte_ldv0((SVECTOR *)0x1F800008);
                        gte_stsz(&sz0);
                        gte_stsxy(&line->xy0);
                        gte_rtps();
                        gte_stsz(&sz1);
                        gte_stsxy(&line->xy1);
                        sz0 = (sz0 + sz1) >> 4;
                        if (sz0 >= 49 && sz0 < 1024) {
                            func_8005018C(&D_80179768[sz0 + 0x20], line);
                        }
                        line++;
                    }
                    if (p->field[i - 1][j] != 0 && i - 1 > 0) {
                        sv[0].vx = x0;
                        sv[0].vy = y0;
                        sv[0].vz = 5;
                        sv[1].vx = x1;
                        sv[1].vy = y0;
                        sv[1].vz = 5;
                        func_8005881C(line, 0);
                        gte_ldv0((SVECTOR *)0x1F800000);
                        gte_rtps();
                        gte_ldv0((SVECTOR *)0x1F800008);
                        gte_stsz(&sz0);
                        gte_stsxy(&line->xy0);
                        gte_rtps();
                        gte_stsz(&sz1);
                        gte_stsxy(&line->xy1);
                        sz0 = (sz0 + sz1) >> 4;
                        if (sz0 >= 49 && sz0 < 1024) {
                            func_8005018C(&D_80179768[sz0 + 0x20], line);
                        }
                        line++;
                    }
                    if (p->field[i][j - 1] != 0 && j - 1 > 0) {
                        if (i == 1) {
                            sv[0].vx = x0;
                            sv[0].vy = y1;
                            sv[0].vz = 5;
                            sv[1].vx = x0;
                            sv[1].vy = y0 + 2;
                            sv[1].vz = 5;
                        } else {
                            sv[0].vx = x0;
                            sv[0].vy = y1;
                            sv[0].vz = 5;
                            sv[1].vx = x0;
                            sv[1].vy = y0;
                            sv[1].vz = 5;
                        }
                        func_8005881C(line, 0);
                        gte_ldv0((SVECTOR *)0x1F800000);
                        gte_rtps();
                        gte_ldv0((SVECTOR *)0x1F800008);
                        gte_stsz(&sz0);
                        gte_stsxy(&line->xy0);
                        gte_rtps();
                        gte_stsz(&sz1);
                        gte_stsxy(&line->xy1);
                        sz0 = (sz0 + sz1) >> 4;
                        if (sz0 >= 49 && sz0 < 1024) {
                            func_8005018C(&D_80179768[sz0 + 0x20], line);
                        }
                        line++;
                    }
                    if (p->field[i][j + 1] != 0 && j + 1 < 11) {
                        if (i == 1) {
                            sv[0].vx = x1;
                            sv[0].vy = y1;
                            sv[0].vz = 5;
                            sv[1].vx = x1;
                            sv[1].vy = y0 + 2;
                            sv[1].vz = 5;
                        } else {
                            sv[0].vx = x1;
                            sv[0].vy = y1;
                            sv[0].vz = 5;
                            sv[1].vx = x1;
                            sv[1].vy = y0;
                            sv[1].vz = 5;
                        }
                        func_8005881C(line, 0);
                        gte_ldv0((SVECTOR *)0x1F800000);
                        gte_rtps();
                        gte_ldv0((SVECTOR *)0x1F800008);
                        gte_stsz(&sz0);
                        gte_stsxy(&line->xy0);
                        gte_rtps();
                        gte_stsz(&sz1);
                        gte_stsxy(&line->xy1);
                        sz0 = (sz0 + sz1) >> 4;
                        if (sz0 >= 49 && sz0 < 1024) {
                            func_8005018C(&D_80179768[sz0 + 0x20], line);
                        }
                        line++;
                    }
                }
            }
            x0 = x1;
            x1 += 14;
        }
        y0 = y1;
        y1 += 14;
    }
    if (front) {
        bar->v[0].vx = -70;
        bar->v[0].vy = 294;
        bar->v[0].vz = 0;
        bar->v[1].vx = 70;
        bar->v[1].vy = 294;
        bar->v[1].vz = 0;
        bar->v[2].vx = -70;
        bar->v[2].vy = 14;
        bar->v[2].vz = 0;
        bar->v[3].vx = 70;
        bar->v[3].vy = 14;
        bar->v[3].vz = 0;
    } else {
        bar->v[0].vx = 70;
        bar->v[0].vy = 294;
        bar->v[0].vz = 0;
        bar->v[1].vx = -70;
        bar->v[1].vy = 294;
        bar->v[1].vz = 0;
        bar->v[2].vx = 70;
        bar->v[2].vy = 14;
        bar->v[2].vz = 0;
        bar->v[3].vx = -70;
        bar->v[3].vy = 14;
        bar->v[3].vz = 0;
    }
    i = cell - cellModel->cells;
    f = &bar->prim[D_80179770];
    f->r0 = f->g0 = f->b0 = alpha;
    f->code |= 2;
    cellHdr->count = i;
    bar++;
    if (i != 0) {
        func_80050BD0(cellModel, D_80179768 + 0x20, D_80179770);
    }
    j = bar - barModel->bars;
    barHdr->count = j;
    if (j != 0) {
        func_80050BD0(barModel, D_80179768 + 0x30, D_80179770);
    }
    func_8005018C(D_80179768 + 0x9C, D_8012B010[p->unk_34][D_80179770]);
    func_800174B8(p, D_80117E10[p->unk_34]);
}
