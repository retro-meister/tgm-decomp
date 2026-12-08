#include "game.h"

typedef struct {
    s16 w;
    s16 h;
    s16 u;
    s16 v;
} SprDef;

typedef struct {
    SPRT a[10];
    SPRT b[10];
    SPRT c;
    SPRT d[2];
    DR_TPAGE tpage[3];
} Panel;

extern u16 D_8012B048;
extern u16 D_8012B04A;
extern s16 D_8012B050[2];
extern s16 D_8012B054[2];
extern SPRT D_8012B058[];
extern SPRT D_8012B120[];
extern SPRT D_8012B1E8[];
extern SPRT D_8012B1FC[];
extern DR_TPAGE D_8012B224[];
extern SPRT D_801C1220[][96];
extern SPRT D_801C1720[][96];
extern SprDef D_80072244[10];
extern u8 D_8006E4FC[];

u16 func_80051DCC(s32 a);
u16 func_80051E48(s32 a, s32 b);
void func_80055EEC(void *p, s32 c, s32 n);
void func_80058934(SPRT *p);
void func_80058844(SPRT *p, s32 abe);
void func_80058A40(DR_TPAGE *p, s32 dfe, s32 dtd, u16 tpage);
void func_80028D50(s32 a);
void func_8002A63C(void);
s32 func_8003F4F4(u32 *addr, u8 *name);
void func_8005BCBC(u32 *addr);
TIM_IMAGE *func_8005BCCC(TIM_IMAGE *tim);

#define PANEL(base, j) ((SPRT *)((u8 *)(base) + (j) * sizeof(Panel)))

void func_8002882C(void) {
    TIM_IMAGE tim;
    SPRT *a;
    SPRT *b;
    s32 i;
    s32 j;

    D_8012B048 = func_80051DCC(0);
    D_8012B04A = func_80051E48(0, 0);
    func_80055EEC(D_801C1220, 0, 0xF00);

    a = D_801C1220[0];
    b = D_801C1220[1];
    for (i = 0; i < 32; i++, a++, b++) {
        func_80058934(a);
        func_80058934(b);
        func_80058844(a, 1);
        func_80058844(b, 1);
        a->w = b->w = 8;
        a->h = b->h = 9;
        b->r0 = b->g0 = b->b0 = 0x80;
        a->r0 = a->g0 = a->b0 = 0x80;
        a->clut = b->clut = D_8012B04A;
    }

    a = D_801C1720[0];
    b = D_801C1720[1];
    for (i = 0; i < 32; i++, a++, b++) {
        func_80058934(a);
        func_80058934(b);
        func_80058844(a, 1);
        func_80058844(b, 1);
        a->w = b->w = 10;
        a->h = b->h = 13;
        b->r0 = b->g0 = b->b0 = 0x80;
        a->r0 = a->g0 = a->b0 = 0x80;
        a->clut = b->clut = D_8012B04A;
    }

    for (j = 0; j < 2; j++) {
        D_8012B050[j] = 0;
        D_8012B054[j] = 0;
        for (i = 0; i < 10; i++) {
            a = &PANEL(D_8012B058, j)[i];
            b = &PANEL(D_8012B120, j)[i];
            func_80058934(a);
            func_80058934(b);
            func_80058844(a, 1);
            func_80058844(b, 1);
            a->w = b->w = D_80072244[i].w;
            a->h = b->h = D_80072244[i].h;
            a->u0 = D_80072244[i].u;
            a->v0 = D_80072244[i].v;
            b->u0 = D_80072244[i].u;
            b->v0 = D_80072244[i].v;
            b->r0 = b->g0 = b->b0 = 0x80;
            a->r0 = a->g0 = a->b0 = 0x80;
            a->clut = b->clut = D_8012B04A;
        }
    }

    for (j = 0; j < 2; j++) {
        a = PANEL(D_8012B1E8, j);
        func_80058934(a);
        func_80058844(a, 1);
        a->w = 0x14;
        a->u0 = 0x28;
        a->v0 = 0x44;
        a->r0 = a->g0 = a->b0 = 0x80;
        a->h = 8;
        a->clut = D_8012B04A;
    }

    for (j = 0; j < 2; j++) {
        a = PANEL(D_8012B1FC, j);
        b = a + 1;
        func_80058934(a);
        func_80058934(b);
        func_80058844(a, 1);
        func_80058844(b, 1);
        a->h = a->w = b->h = b->w = 0x10;
        a->u0 = 0;
        a->v0 = 0xCF;
        b->u0 = 0;
        b->v0 = 0xCF;
        a->r0 = a->g0 = a->b0 = 0x80;
        b->r0 = b->g0 = b->b0 = 0x80;
        a->clut = func_80051E48(0, 0);
        b->clut = func_80051E48(0, 0);
    }

    func_80028D50(0);
    func_8002A63C();
    func_80058A40(&D_8012B224[0], 0, 1, D_8012B048);
    func_80058A40((DR_TPAGE *)((u8 *)D_8012B224 + sizeof(Panel)), 0, 1, D_8012B048);
    func_80058A40(&D_8012B224[1], 0, 1, D_8012B048);
    func_80058A40((DR_TPAGE *)((u8 *)D_8012B224 + sizeof(Panel)) + 1, 0, 1, D_8012B048);
    func_80058A40(&D_8012B224[2], 0, 1, D_8012B048);
    func_80058A40((DR_TPAGE *)((u8 *)D_8012B224 + sizeof(Panel)) + 2, 0, 1, D_8012B048);

    for (i = 0; i < 10; i++) {
        if (func_8003F4F4((u32 *)0x801C9000, D_8006E4FC) >= 0) {
            break;
        }
    }
    func_8005BCBC((u32 *)0x801C9000);
    func_8005BCCC(&tim);
    tim.crect->x = 0xC0;
    tim.crect->y = 0x1E7;
    LoadImage(tim.crect, tim.caddr);
}
