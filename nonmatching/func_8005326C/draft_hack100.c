#include "game.h"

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

typedef struct {
    SPRT sprt[2][38];
    DR_TPAGE tpage[2];
} Unk801606E0;

typedef struct {
    u8 state;
    u8 pad_01[3];
    s16 unk_04;
    s16 unk_06;
    s16 unk_08;
    s16 unk_0A;
    u16 unk_0C;
    u16 x;
    s16 unk_10;
    u8 pad_12[2];
    POLY_G4 g4[4];
    DR_TPAGE tpage[2];
} Unk801606D0;

extern Unk801606D0 *D_801606D0[2];
extern Unk8007A508 D_8007A508[38];
extern Unk801606E0 D_801606E0[2];
extern u8 *D_80179768;

void func_8005018C(u8 *ot, void *prim);
void func_8005881C(void *p, s32 abe);
void func_80058844(void *p, s32 tge);
void func_80058A40(DR_TPAGE *p, s32 dfe, s32 dtd, s32 tpage);

#define setRGB0(p, _r0, _g0, _b0) \
    (p)->r0 = (_r0), (p)->g0 = (_g0), (p)->b0 = (_b0)
#define setRGB1(p, _r1, _g1, _b1) \
    (p)->r1 = (_r1), (p)->g1 = (_g1), (p)->b1 = (_b1)
#define setRGB2(p, _r2, _g2, _b2) \
    (p)->r2 = (_r2), (p)->g2 = (_g2), (p)->b2 = (_b2)
#define setRGB3(p, _r3, _g3, _b3) \
    (p)->r3 = (_r3), (p)->g3 = (_g3), (p)->b3 = (_b3)
#define setXY4(p, _x0, _y0, _x1, _y1, _x2, _y2, _x3, _y3) \
    (p)->x0 = (_x0), (p)->y0 = (_y0), \
    (p)->x1 = (_x1), (p)->y1 = (_y1), \
    (p)->x2 = (_x2), (p)->y2 = (_y2), \
    (p)->x3 = (_x3), (p)->y3 = (_y3)

#define setXY0(p, _x0, _y0) (p)->x0 = (_x0), (p)->y0 = (_y0)
#define CLAMP8(v) ((v) < 0 ? 0 : ((v) > 255 ? 255 : (v)))
#define SET_SPEED(s, p) if (D_801C2128[p->unk_34] & 0x800) s->unk_10 = 1; else s->unk_10 = 3

static inline Unk801606D0 *func_80053144(s32 idx) {
    D_801606D0[0] = (Unk801606D0 *)0x801DEFD0;
    D_801606D0[1] = (Unk801606D0 *)0x801E7400;
    return D_801606D0[idx];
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
        s->unk_06 = 200;
        s->unk_04 = 0;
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
            if (++s->unk_04 % s->unk_10 == 0) {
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
            s->unk_04 = 300;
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
        if (s->unk_04 & 4) {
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
        s->unk_04 += s->unk_10 - 4;
        if (s->unk_04 > 0) {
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
