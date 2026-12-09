#include "game.h"

typedef struct {
    POLY_FT4 prim[2];
    u8 pad_50[0x28];
} CellPrim;

typedef struct {
    POLY_F4 prim[2];
    u8 pad_30[0x2C];
} BarPrim;

typedef struct {
    s16 unk_00;
    s16 unk_02;
    CellPrim cells[200];
    u32 end;
} CellList;

typedef struct {
    s16 unk_00;
    s16 unk_02;
    BarPrim bars[800];
    u32 end;
} BarList;

typedef struct {
    u8 data[0x48EC];
} PlayerGfx;

extern PlayerGfx D_80117E10[];
extern DR_TPAGE D_8012B010[][2];

void func_800588D0(POLY_FT4 *p);
void func_800588BC(POLY_F4 *p);
void func_80058844(void *p, s32 tge);
u16 func_8005863C(s32 tp, s32 abr, s32 x, s32 y);
void func_80058A40(DR_TPAGE *p, s32 dfe, s32 dtd, s32 tpage);
void func_80017060(PlayerState *p, PlayerGfx *gfx);

void func_80015DF8(PlayerState *p, CellList *cl, BarList *bl) {
    s32 i;
    s32 j;
    CellPrim *cell;
    BarPrim *bar;
    DR_TPAGE *tp;

    cell = cl->cells;
    cl->unk_02 = 0x2C;
    for (i = 0; i < 200; i++, cell++) {
        for (j = 0; j < 2; j++) {
            POLY_FT4 *prim = &cell->prim[j];

            func_800588D0(prim);
            func_8005881C(prim, 0);
            func_80058844(prim, 0);
            prim->tpage = func_8005863C(0, 2, 0x140, 0);
            prim->u0 = 8;
            prim->v0 = 8;
            prim->u1 = 16;
            prim->v1 = 8;
            prim->u2 = 8;
            prim->v2 = 16;
            prim->u3 = 16;
            prim->v3 = 16;
        }
    }
    cell->prim[0].tag = -1;
    bl->unk_02 = 0x28;
    bar = bl->bars;
    for (i = 0; i < 800; i++, bar++) {
        for (j = 0; j < 2; j++) {
            func_800588BC(&bar->prim[j]);
            func_8005881C(&bar->prim[j], 0);
        }
    }
    bar->prim[0].tag = -1;
    func_80017060(p, &D_80117E10[p->unk_34]);
    i = p->unk_34;
    tp = D_8012B010[i];
    func_80058A40(tp, 1, 0, 0x40);
    tp[1] = tp[0];
}
