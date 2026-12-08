#include "game.h"

typedef struct {
    s16 w;
    s16 h;
    s16 u;
    s16 v;
} SprDef;

typedef struct {
    SPRT small[64];
    SPRT big[32];
} TextPrims;

typedef struct {
    SPRT a[10];
    SPRT b[10];
    SPRT c;
    SPRT d[2];
    DR_TPAGE tpage0;
    DR_TPAGE tpage1;
    DR_TPAGE tpage2;
} Panel;

extern u16 D_8012B048;
extern u16 D_8012B04A;
extern u16 D_8012B050[2];
extern u16 D_8012B054[2];
extern Panel D_8012B058[2];
extern TextPrims D_801C1220[2];
extern SprDef D_80072244[10];
extern char D_8006E4FC[];

u16 func_80051DCC(s32 a);
u16 func_80051E48(s32 a, s32 b);
void func_80055EEC(void *p, s32 c, s32 n);
void func_80058934(SPRT *p);
void func_80058844(SPRT *p, s32 abe);
void func_80058A40(DR_TPAGE *p, s32 dfe, s32 dtd, u16 tpage);
void func_80028D50(s32 a);
void func_8002A63C(void);
void func_8005BCBC(u32 *addr);
TIM_IMAGE *func_8005BCCC(TIM_IMAGE *tim);

void func_8002882C(void) {
    RECT rect;
    TIM_IMAGE tim;
    SPRT *a;
    SPRT *b;
    s32 i;
    s32 j;

    D_8012B048 = func_80051DCC(0);
    D_8012B04A = func_80051E48(0, 0);
    func_80055EEC(D_801C1220, 0, 0xF00);

    a = D_801C1220[0].small;
    b = D_801C1220[1].small;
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

    a = D_801C1220[0].big;
    b = D_801C1220[1].big;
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
        a = D_8012B058[j].a;
        b = D_8012B058[j].b;
        for (i = 0; i < 10; i++, a++, b++) {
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
        a = &D_8012B058[j].c;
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
        a = &D_8012B058[j].d[0];
        b = &D_8012B058[j].d[1];
        func_80058934(a);
        func_80058934(b);
        func_80058844(a, 1);
        func_80058844(b, 1);
        b->w = b->h = a->w = a->h = 0x10;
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
    func_80058A40(&D_8012B058[0].tpage0, 0, 1, D_8012B048);
    func_80058A40(&D_8012B058[1].tpage0, 0, 1, D_8012B048);
    func_80058A40(&D_8012B058[0].tpage1, 0, 1, D_8012B048);
    func_80058A40(&D_8012B058[1].tpage1, 0, 1, D_8012B048);
    func_80058A40(&D_8012B058[0].tpage2, 0, 1, D_8012B048);
    func_80058A40(&D_8012B058[1].tpage2, 0, 1, D_8012B048);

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
