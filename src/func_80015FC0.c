#include "game.h"

typedef struct {
    u32 tag;
    u32 color;
    u32 xy0;
    u32 xy1;
} LinePrim;

extern u32 *D_80179768;
void func_8005018C(u32 *ot, void *prim);

void func_80015FC0(LinePrim *prim) {
    s32 sz0;
    s32 sz1;

    gte_ldv0((SVECTOR *)0x1F800000);
    gte_rtps();
    gte_ldv0((SVECTOR *)0x1F800008);
    gte_stsz(&sz0);
    gte_stsxy(&prim->xy0);
    gte_rtps();
    gte_stsz(&sz1);
    gte_stsxy(&prim->xy1);
    sz0 = (sz0 + sz1) >> 4;
    if (sz0 >= 49 && sz0 < 1024) {
        func_8005018C(&D_80179768[sz0 + 0x20], prim);
    }
}
