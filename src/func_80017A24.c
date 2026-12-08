#include "game.h"

typedef struct {
    POLY_FT4 prim[2];
    u8 pad_50[0x28];
} PanelCell;

typedef struct {
    POLY_F4 prim[2];
    u8 pad_30[0x2C];
} PanelBar;

typedef struct {
    s16 cell_w;
    s16 cell_h;
    PanelCell cells[8];
    s16 bar_w;
    s16 bar_h;
    PanelBar bars[16];
    u32 end;
} Panel;

void func_800588D0(POLY_FT4 *p);
void func_800588BC(POLY_F4 *p);
void func_8005881C(void *p, s32 abe);
void func_80058844(void *p, s32 tge);
u16 func_8005863C(s32 tp, s32 abr, s32 x, s32 y);

void func_80017A24(Panel *panel) {
    s32 i;
    s32 j;
    PanelCell *cell;
    PanelBar *bar;

    panel->cell_w = 8;
    panel->cell_h = 0x2C;
    cell = panel->cells;
    for (i = 0; i < 8; i++, cell++) {
        for (j = 0; j < 2; j++) {
            POLY_FT4 *p = &cell->prim[j];

            func_800588D0(p);
            func_8005881C(p, 0);
            func_80058844(p, 0);
            p->tpage = func_8005863C(0, 2, 0x140, 0);
            p->u0 = 8;
            p->v0 = 8;
            p->u1 = 16;
            p->v1 = 8;
            p->u2 = 8;
            p->v2 = 16;
            p->u3 = 16;
            p->v3 = 16;
        }
    }
    panel->bar_w = 16;
    panel->bar_h = 0x28;
    bar = panel->bars;
    for (i = 0; i < 16; i++, bar++) {
        for (j = 0; j < 2; j++) {
            func_800588BC(&bar->prim[j]);
            func_8005881C(&bar->prim[j], 0);
        }
    }
    bar->prim[0].tag = -1;
}
