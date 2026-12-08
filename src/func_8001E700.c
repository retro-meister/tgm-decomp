#include "game.h"

typedef struct {
    unsigned addr : 24;
    unsigned len : 8;
} P_TAG;

#define setaddr(p, _addr) (((P_TAG *)(p))->addr = (u32)(_addr))
#define getaddr(p) (u32)(((P_TAG *)(p))->addr)
#define addPrim(ot, p) setaddr(p, getaddr(ot)), setaddr(ot, p)

extern u32 *D_80179768;
extern s32 D_80179770;

void func_80058984(TILE *p);

void func_8001E700(TILE *tiles, s32 x, s32 y, s32 w, s32 h, s16 z) {
    TILE *p = &tiles[D_80179770];
    s16 x0 = x - 2;
    s16 y0 = y - 2;
    s16 tw = w + 4;
    s16 th = h + 4;

    func_80058984(p);
    p->b0 = 0x78;
    p->r0 = 0;
    p->g0 = 0;
    p->x0 = x0;
    p->y0 = y0;
    p->w = tw;
    p->h = th;
    addPrim(&D_80179768[z + 0x1C], p);
}
