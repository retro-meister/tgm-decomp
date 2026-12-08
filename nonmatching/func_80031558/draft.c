#include "game.h"

extern VECTOR *D_80170284;
extern VECTOR *D_80170290;
extern s32 *D_80170C80;
extern s32 *D_80176924;
extern s32 *D_80176928;
extern s32 *D_8017692C;
extern VECTOR *D_80185BC8;
extern VECTOR *D_80185BCC;
extern VECTOR *D_80185BD4;
extern MATRIX *D_801C2124;
extern MATRIX *D_801C214C;

void func_80060D2C(s32 x, s32 y);

static inline void mat_zero(MATRIX *m) {
    s32 i = 8;
    s32 *p = (s32 *)m;
    do {
        *p++ = 0;
    } while (--i != 0);
}

void func_80031558(void) {
    D_801C2150 = (MATRIX *)0x1F800100;
    D_801C1218 = (MATRIX *)0x1F800120;
    D_801C2148 = (MATRIX *)0x1F800140;
    D_801C1200 = (MATRIX *)0x1F800160;
    D_801C214C = (MATRIX *)0x1F800180;
    D_801C1214 = (MATRIX *)0x1F8001A0;
    D_801C11FC = (MATRIX *)0x1F8001C0;
    D_80170284 = (VECTOR *)0x1F8001E0;
    D_80170290 = (VECTOR *)0x1F8001F0;
    D_80185BC8 = (VECTOR *)0x1F800200;
    D_80185BCC = (VECTOR *)0x1F800210;
    D_80185BD4 = (VECTOR *)0x1F800220;
    D_801857B0 = (SVECTOR *)0x1F800230;
    D_80170C80 = (s32 *)0x1F800238;
    D_80176924 = (s32 *)0x1F80023C;
    D_80176928 = (s32 *)0x1F800240;
    D_8017692C = (s32 *)0x1F800244;
    D_80170298 = (MATRIX *)0x1F800260;
    D_801C2124 = (MATRIX *)0x1F800280;
    D_80185848 = (MatrixStack *)0x1F8002A0;
    D_80185848->sp = 0;
    D_80170290->vy = 0x1000;
    D_80170290->vz = 0x1000;

    {
        s32 i;
        s32 *p = (s32 *)D_801C1200;
        MATRIX *m = D_801C1200;
        for (i = 0; i < 8; i++) {
            *p++ = 0;
        }
        m->m[0][0] = m->m[1][1] = m->m[2][2] = 0x1000;
    }
    {
        s32 i;
        MATRIX *m = D_80170298;
        s32 *p = (s32 *)m;
        for (i = 0; i < 8; i++) {
            *p++ = 0;
        }
        i = 0x1000;
        m->m[0][0] = i;
        m->m[2][2] = i;
        m->m[1][1] = i;
    }
    mat_zero(D_801C1214);
    mat_zero(D_801C11FC);

    func_80060D2C(0xA0, 0x78);
}
