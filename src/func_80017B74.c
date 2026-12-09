#include "game.h"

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
    CellPrim cells[8];
    PrimHeader bar_hdr;
    BarPrim bars[32];
} PieceModel;

typedef struct {
    u16 x;
    u16 y;
    u16 flags;
    s16 rot;
} Piece;

extern u8 D_80079E88[][4][4][4];
extern u8 D_800721A4[][2];
extern u8 D_800721CB[];
extern u8 *D_80179768;
extern s32 D_80179770;

s32 func_80055F1C(void);
void func_80050BD0(void *obj, void *ot, s32 idx);

void func_80017B74(Piece *pc, PieceModel *model, PlayerState *p) {
    CellPrim *cell;
    BarPrim *bar;
    POLY_FT4 *ft;
    POLY_F4 *f;
    s32 type;
    s32 rot;
    s32 x0;
    s32 x1;
    s32 y0;
    s32 y1;
    u16 clut;
    u16 flash;
    u8 pal;
    u8 item;
    u8 u;
    u8 v;
    s32 i;
    s32 j;

    if (pc->flags & 0x400) {
        p->unk_6C = 0;
        return;
    }
    cell = model->cells;
    type = pc->flags & 0xF;
    bar = model->bars;
    rot = pc->rot;
    clut = func_80055F1C() % 7 + 0x7E02;
    y0 = pc->y;
    if ((pc->flags & 0xF0) == 0x50) {
        y0 += 14;
    }
    y1 = y0 + 14;
    if (p->unk_6C > 0) {
        if (p->unk_6C < 4) {
            p->unk_6C++;
        } else {
            func_8003F028(0, 0, -1);
            p->unk_6C = -1;
        }
    }
    pal = p->unk_34 * 3;
    if (pc->flags & 0x100) {
        item = D_800721CB[pc->flags >> 11];
    } else {
        item = 0;
    }
    flash = (((item >> 1) + (pal + 0x1F8)) << 6) | 9;
    for (i = 0; i < 4; i++) {
        x0 = pc->x;
        if ((pc->flags & 0xF0) == 0x50) {
            x0 -= 28;
            y0 -= 14;
        }
        x1 = x0 + 14;
        for (j = 0; j < 4; j++) {
            if ((pc->flags & 0xF0) == 0x50) {
                x1 += 14;
            }
            if (D_80079E88[type][i][rot][j] != 0) {
                v = 10;
                switch (pc->flags & 0xF0) {
                case 0x10:
                    clut = (((item >> 1) + (pal + 0x1F8)) << 6) + 1;
                    u = 10;
                    break;
                case 0x20:
                    clut = (((item >> 1) + (pal + 0x1F8)) << 6) + 9;
                    u = 50;
                    break;
                case 0x30:
                    clut = (((item >> 1) + (pal + 0x1F8)) << 6) + 10;
                    u = 70;
                    break;
                case 0x40:
                    u = 10;
                    break;
                default:
                    if (p->flags & 0x20000000) {
                        clut = (((item >> 1) + (pal + 0x1F8)) << 6) + 1;
                        u = 10;
                    } else {
                        u = 10;
                        clut = (((item >> 1) + (pal + 0x1F8)) << 6) | (type & 0x3F);
                    }
                    break;
                }
                if (item != 0) {
                    v = (pc->flags >> 11) - 1;
                    u = D_800721A4[v][0] + 10;
                    v = D_800721A4[v][1] + 10;
                }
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
                ft = &cell->prim[D_80179770];
                if (p->unk_6C > 0) {
                    ft->clut = flash;
                    ft->r0 = ft->g0 = ft->b0 = 0xFF;
                } else {
                    ft->clut = clut;
                    ft->r0 = ft->g0 = ft->b0 = p->unk_3C * 3 + 0x46;
                }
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
                ft = &cell->prim[D_80179770];
                ft->clut = clut;
                ft->r0 = ft->g0 = ft->b0 = 0x60;
                ft->u0 = u;
                ft->v0 = v;
                ft->u1 = u + 8;
                ft->v1 = v;
                ft->u2 = u;
                ft->v2 = v + 8;
                ft->u3 = u + 8;
                ft->v3 = v + 8;
                cell++;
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
                f->r0 = f->g0 = f->b0 = 0x40;
                bar++;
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
                f->r0 = f->g0 = f->b0 = 8;
                bar++;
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
                f->r0 = f->g0 = f->b0 = 0x10;
                bar++;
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
                f->r0 = f->g0 = f->b0 = 0x20;
                bar++;
            }
            x0 = x1;
            x1 += 14;
        }
        y1 = y0;
        y0 -= 14;
    }
    func_80050BD0(model, D_80179768 + 0x84, D_80179770);
}
