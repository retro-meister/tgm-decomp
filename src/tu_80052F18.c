#include "game.h"

typedef struct {
    SPRT sprt[2][38];
    DR_TPAGE tpage[2];
} Unk801606E0;
typedef struct {
    u16 unk_00;
    u8 u;
    u8 pad_03;
    u8 v;
    u8 pad_05;
    u16 unk_06;
    u8 r;
    u8 g;
    u8 b;
    u8 pad_0B;
} Unk8007A508;
extern Unk801606E0 D_801606E0[2];
void func_80029D44(void *buf, TimPos *pos);
u16 func_80058678(s32 x, s32 y);
void func_80058A40(DR_TPAGE *p, s32 dfe, s32 dtd, s32 tpage);
void func_80059098(s32 mode);
void func_80055EEC(void *dst, s32 c, s32 n);
typedef struct {
    u8 state;
    u8 pad_01[3];
    s16 timer;
    s16 count;
    s16 unk_08;
    s16 unk_0A;
    u16 unk_0C;
    s16 x;
    s16 unk_10;
    u8 pad_12[2];
    POLY_G4 g4[4];
    DR_TPAGE tpage[2];
} Unk801606D0;
extern Unk801606D0 *D_801606D0[2];
extern u8 *D_80179768;
void func_8005018C(u8 *ot, void *prim);
void func_8005881C(void *p, s32 abe);
void func_80058844(void *p, s32 tge);
#define CLAMP8(v) ((v) < 0 ? 0 : ((v) > 255 ? 255 : (v)))
#define SET_SPEED(s, p) if (D_801C2128[p->unk_34] & 0x800) s->unk_10 = 1; else s->unk_10 = 3
extern char *D_8007A6D8[6];
extern u8 D_8007A6F0[6];
void func_8004AE68(s32 x, s32 y, char *str, s32 color);
void func_8004AD28(s32 x, s32 y, char *str, s32 color);
s32 strlen(char *s);

s32 func_8005326C(PlayerState *p);
s32 func_80053C6C(PlayerState *p);
void func_80053FB8(PlayerState *p);

TimPos D_8007A500 = { 576, 0, 576, 128 };

Unk8007A508 D_8007A508[38] = {
    { 1, 0, 0, 0, 0, 0, 0x33, 0xEE, 0xFF, 0 },
    { 1, 0, 0, 8, 0, 0x001A, 0, 0xEE, 0, 0 },
    { 1, 0, 0, 0x10, 0, 0x000C, 0x70, 0x70, 0x70, 0 },
    { 1, 0, 0, 0x18, 0, 6, 0x70, 0x70, 0x70, 0 },
    { 1, 0, 0, 0x20, 0, 6, 0x70, 0x70, 0x70, 0 },
    { 1, 0, 0, 0x28, 0, 0x001A, 0, 0xEE, 0, 0 },
    { 1, 0, 0, 0x30, 0, 0x000C, 0x70, 0x70, 0x70, 0 },
    { 1, 0, 0, 0x38, 0, 6, 0x70, 0x70, 0x70, 0 },
    { 1, 0, 0, 0x40, 0, 0x001A, 0, 0xEE, 0, 0 },
    { 1, 0, 0, 0x48, 0, 2, 0, 0xEE, 0, 0 },
    { 1, 0, 0, 0x50, 0, 2, 0, 0xEE, 0, 0 },
    { 1, 0, 0, 0x58, 0, 0x000C, 0x70, 0x70, 0x70, 0 },
    { 1, 0x50, 0, 0, 0, 0x001A, 0, 0xEE, 0, 0 },
    { 1, 0x50, 0, 8, 0, 0x000C, 0x70, 0x70, 0x70, 0 },
    { 1, 0x50, 0, 0x10, 0, 6, 0x70, 0x70, 0x70, 0 },
    { 1, 0x50, 0, 0x18, 0, 6, 0x70, 0x70, 0x70, 0 },
    { 1, 0x50, 0, 0x20, 0, 0x001A, 0, 0xEE, 0, 0 },
    { 1, 0x50, 0, 0x28, 0, 2, 0, 0xEE, 0, 0 },
    { 1, 0x50, 0, 0x30, 0, 0x000C, 0x70, 0x70, 0x70, 0 },
    { 1, 0x50, 0, 0x38, 0, 2, 0x70, 0x70, 0x70, 0 },
    { 1, 0x50, 0, 0x40, 0, 3, 0x70, 0x70, 0x70, 0 },
    { 1, 0x50, 0, 0x38, 0, 2, 0x70, 0x70, 0x70, 0 },
    { 1, 0x50, 0, 0x48, 0, 6, 0x70, 0x70, 0x70, 0 },
    { 1, 0x50, 0, 0x50, 0, 6, 0x70, 0x70, 0x70, 0 },
    { 1, 0x50, 0, 0x58, 0, 2, 0x70, 0x70, 0x70, 0 },
    { 1, 0x50, 0, 0x60, 0, 2, 0x70, 0x70, 0x70, 0 },
    { 1, 0x50, 0, 0x58, 0, 2, 0x70, 0x70, 0x70, 0 },
    { 1, 0xA0, 0, 0, 0, 2, 0x70, 0x70, 0x70, 0 },
    { 1, 0x50, 0, 0x58, 0, 2, 0x70, 0x70, 0x70, 0 },
    { 1, 0xA0, 0, 8, 0, 0x001A, 0, 0xEE, 0, 0 },
    { 1, 0xA0, 0, 0x10, 0, 2, 0, 0xEE, 0, 0 },
    { 1, 0xA0, 0, 0x18, 0, 2, 0, 0xEE, 0, 0 },
    { 1, 0xA0, 0, 0x20, 0, 6, 0x70, 0x70, 0x70, 0 },
    { 1, 0xA0, 0, 0x28, 0, 0x0032, 0, 0xEE, 0xEE, 0 },
    { 1, 0xA0, 0, 0x30, 0, 2, 0, 0xEE, 0xEE, 0 },
    { 1, 0xA0, 0, 0x38, 0, 6, 0, 0xEE, 0xEE, 0 },
    { 1, 0xA0, 0, 0x40, 0, 2, 0, 0xEE, 0xEE, 0 },
    { 1, 0xA0, 0, 0x48, 0, 0x006E, 0xFF, 0xEE, 0, 0 },
};

u16 D_8007A6D0[] = { 0x0078, 0x0011, 0x00DE, 0 };

void func_80052F18(void) {
    s32 i;
    s32 j;
    Unk801606E0 *p;
    SPRT *sp0;
    SPRT *sp1;

    for (j = 0; j < 10; j++) {
        if (func_8003F4F4((void *)0x801C9000, "TIM/STAFF.TIM") >= 0) {
            break;
        }
    }
    func_80029D44((void *)0x801C9000, &D_8007A500);
    func_80059098(0);

    for (i = 0; i < 2; i++) {
        p = &D_801606E0[i];
        for (j = 0; j < 38; j++) {
            func_80058A40(&p->tpage[0], 0, 1, func_8005863C(0, 1, D_8007A500.px, D_8007A500.py));
            func_80058A40(&p->tpage[1], 0, 1, func_8005863C(0, 1, D_8007A500.px, D_8007A500.py));
            sp0 = &p->sprt[0][j];
            sp1 = &p->sprt[1][j];
            func_80058934(sp0);
            func_80058934(sp1);
            sp0->clut = func_80058678(D_8007A500.cx, D_8007A500.cy);
            sp1->clut = func_80058678(D_8007A500.cx, D_8007A500.cy);
            sp0->r0 = D_8007A508[j].r;
            sp0->g0 = D_8007A508[j].g;
            sp0->b0 = D_8007A508[j].b;
            sp1->r0 = D_8007A508[j].r;
            sp1->g0 = D_8007A508[j].g;
            sp1->b0 = D_8007A508[j].b;
            if (j == 37) {
                sp0->w = 80;
                sp0->h = 33;
                sp1->w = 80;
                sp1->h = 33;
            } else {
                sp0->w = 80;
                sp0->h = 8;
                sp1->w = 80;
                sp1->h = 8;
            }
            sp0->u0 = D_8007A508[j].u;
            sp0->v0 = D_8007A508[j].v;
            sp1->u0 = D_8007A508[j].u;
            sp1->v0 = D_8007A508[j].v;
        }
    }
}

inline Unk801606D0 *func_80053144(s32 idx) {
    D_801606D0[0] = (Unk801606D0 *)0x801DEFD0;
    D_801606D0[1] = (Unk801606D0 *)0x801E7400;
    return D_801606D0[idx];
}

void func_80053178(PlayerState *p) {
    Unk801606D0 *s;
    s32 n;
    s32 idx;

    idx = p->unk_34;
    D_801606D0[0] = (Unk801606D0 *)0x801DEFD0;
    D_801606D0[1] = (Unk801606D0 *)0x801E7400;
    s = D_801606D0[idx];
    func_80055EEC(s, 0, 0xB4);
    n = 0;
    if (D_801C1208 & 0x100) {
        n = p->unk_34 + 1;
    }
    s->unk_0C = n;
    s->x = D_8007A6D0[n];
}

void func_80053228(PlayerState *p) {
    if (p->grade < 18) {
        func_80053C6C(p);
    } else {
        func_8005326C(p);
    }
}

s32 func_8005326C(PlayerState *p) {
    Unk801606D0 *s;
    Unk801606E0 *q;
    SPRT *sp;
    u8 *ot;
    u8 *ot2;
    s32 i;
    s32 j;
    s32 y;
    s32 h;
    s32 sum;
    s32 last;
    s32 r;
    s32 gr;
    s32 b;

    s = func_80053144(p->unk_34);
    ot = D_80179768 + 0x1D4;
    ot2 = D_80179768 + 0x1D0;

    switch (s->state) {
    case 0:
        if (!(p->flags & 0x100000)) {
            return 0;
        }
        s->count = 200;
        s->timer = 0;
        s->unk_08 = 0;
        s->unk_0A = 0;
        s->unk_10 = 3;
        for (j = 0; j < 2; j++) {
            q = &D_801606E0[j];
            for (i = 37; i < 38; i++) {
                sp = &q->sprt[p->unk_34][i];
                sp->r0 = D_8007A508[i].r;
                sp->g0 = D_8007A508[i].g;
                sp->b0 = D_8007A508[i].b;
            }
        }
        for (i = 0; i < 4; i++) {
            y = (s32)&s->g4[i];
            func_800588E4((POLY_G4 *)y);
            func_8005881C((POLY_G4 *)y, 1);
            func_80058844((POLY_G4 *)y, 0);
            if (i & 1) {
                setRGB0((POLY_G4 *)y, 0, 0, 0);
                setRGB1((POLY_G4 *)y, 0, 0, 0);
                setRGB2((POLY_G4 *)y, 255, 255, 255);
                setRGB3((POLY_G4 *)y, 255, 255, 255);
                setXY4((POLY_G4 *)y, s->x, 180, s->x + 80, 180, s->x, 200, s->x + 80, 200);
            } else {
                setRGB0((POLY_G4 *)y, 255, 255, 255);
                setRGB1((POLY_G4 *)y, 255, 255, 255);
                setRGB2((POLY_G4 *)y, 0, 0, 0);
                setRGB3((POLY_G4 *)y, 0, 0, 0);
                setXY4((POLY_G4 *)y, s->x, 35, s->x + 80, 35, s->x, 55, s->x + 80, 55);
            }
        }
        func_80058A40(&s->tpage[0], 0, 1, func_8005863C(0, 2, 0, 0));
        func_80058A40(&s->tpage[1], 0, 1, func_8005863C(0, 2, 0, 0));
        s->state++;
        break;
    case 1:
        SET_SPEED(s, p);
        if (!(D_801C1208 & 3)) {
            if (++s->timer % s->unk_10 == 0) {
                s->unk_0A++;
            }
            s->unk_0A += (3 - s->unk_10) * 2;
        }
        for (i = 0; i < 2; i++) {
            func_8005018C(ot2, &s->g4[D_80179770 * 2 + i]);
        }
        func_8005018C(ot2, &s->tpage[D_80179770]);
        sum = 0;
        last = 0;
        q = &D_801606E0[D_80179770];
        for (i = 0; i < 38; i++) {
            sp = &q->sprt[p->unk_34][i];
            if (D_8007A508[i].unk_00 != 0) {
                sum += D_8007A508[i].unk_06;
                y = i * 8 + (200 - s->unk_0A) + sum;
                if (y >= 36 && y < 200) {
                    if (i == 37) {
                        if (y < 100) {
                            y = 100;
                        }
                        h = 200 - y;
                        if (h < 33) {
                            sp->w = 80;
                            sp->h = h;
                        } else {
                            sp->w = 80;
                            sp->h = 33;
                        }
                        last = y;
                        setXY0(sp, s->x, last);
                        func_8005018C(ot, sp);
                    } else {
                        setXY0(sp, s->x, y);
                        func_8005018C(ot, sp);
                    }
                }
            }
        }
        func_8005018C(ot, &q->tpage[p->unk_34]);
        if (last == 100) {
            s->timer = 300;
            s->state++;
        }
        break;
    case 2:
        for (i = 0; i < 2; i++) {
            func_8005018C(ot2, &s->g4[D_80179770 * 2 + i]);
        }
        func_8005018C(ot2, &s->tpage[D_80179770]);
        q = &D_801606E0[D_80179770];
        sp = &q->sprt[p->unk_34][37];
        y = 100;
        setXY0(sp, s->x, y);
        if (s->timer & 4) {
            setRGB0(sp, 0xEE, 0xEE, 0);
        } else {
            setRGB0(sp, 0, 0xFF, 0);
        }
        func_8005018C(ot, sp);
        func_8005018C(ot, &q->tpage[p->unk_34]);
        if (D_801C1208 & 3) {
            break;
        }
        SET_SPEED(s, p);
        s->timer += s->unk_10 - 4;
        if (s->timer > 0) {
            break;
        }
        q = D_801606E0;
        q->sprt[p->unk_34][37].r0 = 0xEE;
        q->sprt[p->unk_34][37].g0 = 0xEE;
        q->sprt[p->unk_34][37].b0 = 0;
        q++;
        q->sprt[p->unk_34][37].r0 = 0xEE;
        q->sprt[p->unk_34][37].g0 = 0xEE;
        q->sprt[p->unk_34][37].b0 = 0;
        s->state++;
        break;
    case 3:
        for (i = 0; i < 2; i++) {
            func_8005018C(ot2, &s->g4[D_80179770 * 2 + i]);
        }
        func_8005018C(ot2, &s->tpage[D_80179770]);
        y = 100;
        q = &D_801606E0[D_80179770];
        sp = &q->sprt[p->unk_34][37];
        setXY0(sp, s->x, y);
        if (!(D_801C1208 & 3)) {
            SET_SPEED(s, p);
            r = sp->r0;
            gr = sp->g0;
            b = sp->b0;
            i = 8 - s->unk_10;
            r -= i;
            gr -= i;
            b -= i;
            r = CLAMP8(r);
            gr = CLAMP8(gr);
            b = CLAMP8(b);
            sp->r0 = r;
            sp->g0 = gr;
            sp->b0 = b;
        }
        func_8005018C(ot, sp);
        func_8005018C(ot, &q->tpage[p->unk_34]);
        if (r > 0 || gr > 0 || b > 0) {
            break;
        }
        s->state++;
        break;
    case 4:
        p->flags = (p->flags & ~0x100000) | 0x200000;
        return 0;
    default:
        return 0;
    }
    if (!(p->flags & 0x100000)) {
        p->flags |= 0x200000;
    }
    return 1;
}

s32 func_80053C6C(PlayerState *p) {
    Unk801606D0 *s;
    s32 i;
    s32 y;
    s32 idx;
    s32 x;
    s32 y2;
    s32 c;
    s32 t;

    idx = p->unk_34;
    s = func_80053144(idx);
    switch (s->state) {
    case 0:
        s->timer = 60;
        s->count = 0;
        s->state++;
        break;
    case 1:
        if (--s->timer == 0) {
            p->flags |= 8;
            func_8003F028(0, 0xC, -1);
            s->timer = 600;
            s->state++;
        }
        break;
    case 2:
        if (!(D_801C1208 & 3)) {
            s->timer--;
        }
        if (s->timer == 0) {
            s->state++;
        }
        if (s->timer % 50 == 0) {
            func_80053FB8(p);
        }
        if (D_801C2120[p->unk_34] & 0xF0F0) {
            if (++s->count % 10 == 0) {
                func_80053FB8(p);
            }
        }
        for (i = 0; i < 6; i++) {
            y = i * 10 + 80;
            if (i == 0) {
                y2 = y;
                t = s->x;
                x = t - 2;
                c = s->timer < 181;
                if (!c && (s->timer & 2)) {
                    do {
                        func_8004AE68(x, y2, D_8007A6D8[0], 15);
                    } while (0);
                } else {
                    func_8004AE68(x, y2, D_8007A6D8[0], 8);
                }
            } else {
                y2 = y;
                x = s->x - (strlen(D_8007A6D8[i]) * 4 - 40);
                func_8004AD28(x, y2, D_8007A6D8[i], D_8007A6F0[i]);
            }
        }
        break;
    case 3:
        p->flags &= ~8;
        p->flags &= ~0x100000;
        p->flags |= 0x200000;
        return 0;
    default:
        return 0;
    }
    if (!(p->flags & 0x100000)) {
        p->flags |= 0x200000;
    }
    return 1;
}

void func_80053FB8(PlayerState *p) {
    Object *o;
    s16 x;
    s16 y;

    if (D_801C1208 & 0x100) {
        x = 0x104;
        if (p->unk_34 == 0) {
            x = 0x3C;
        }
    } else if (D_801C1208 & 8) {
        x = 0x104;
        if (p->unk_34 == 0) {
            x = 0x3C;
        }
    } else {
        x = 0xA0;
    }
    y = 0x78;
    o = func_8004FDF4();
    if (o != NULL) {
        o->active = 1;
        o->type = 6;
        o->arg = 0;
        o->unk_0E = 0;
        o->unk_AA = x;
        o->unk_AE = y;
    }
    o = func_8004FDF4();
    if (o != NULL) {
        o->active = 1;
        o->type = 6;
        o->arg = 1;
        o->unk_0E = 0xCC;
        o->unk_AA = x;
        o->unk_AE = y;
    }
}

char *D_8007A6D8[6] = { "EXCELLENT", "\n", "TRY AGAIN", "TO BE A", "GRAND", "MASTER!!" };

u8 D_8007A6F0[6] = { 0, 0, 0x0C, 0x0D, 0x0E, 0x0E };
