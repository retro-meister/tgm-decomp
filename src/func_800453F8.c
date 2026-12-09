#include "game.h"

#define setXY4(p, _x0, _y0, _x1, _y1, _x2, _y2, _x3, _y3) \
    (p)->x0 = (_x0), (p)->y0 = (_y0), \
    (p)->x1 = (_x1), (p)->y1 = (_y1), \
    (p)->x2 = (_x2), (p)->y2 = (_y2), \
    (p)->x3 = (_x3), (p)->y3 = (_y3)

typedef struct {
    POLY_G4 bg[2];
    POLY_G4 shadeA[6];
    POLY_G4 shadeB[6];
    SPRT spr[2];
    SPRT row[2][3];
    DR_TPAGE tpage[2];
} HudShades;

typedef struct {
    s16 x, y;
} Pos16;

typedef struct {
    s16 state;
    s16 timer;
    s16 pos;
    s16 pad_06;
    u8 flags;
} RankAnim;

extern HudShades D_80170698[2];
extern u8 *D_80179768;
extern u8 *D_8013C7D8;
extern RankAnim D_8013D8B8;
extern Pos16 D_800747A4[6];
extern Pos16 D_800747BC[2];
extern DR_TPAGE D_8013D898[2];
extern DR_TPAGE D_8013D8A8[2];

void func_8005018C(void *ot, void *prim);
void func_800452C8(void);
void func_800406E0(void);
void func_8004626C(void);

s32 func_800453F8(void) {
    HudShades *h;
    RankAnim *s;
    POLY_G4 *p;
    s16 i, j;
    s16 x, y;
    s16 a, b;
    s32 k;
    s16 t;

    h = &D_80170698[D_80179770];
    s = &D_8013D8B8;
    if (s->state >= 5) {
        func_8004626C();
    } else {
        func_800452C8();
        func_800406E0();
    }
    switch (s->state) {
    case 0:
        for (j = 0; j < 2; j++) {
            h = &D_80170698[j];
            for (i = 0; i < 6; i++) {
                p = &h->shadeB[i];
                func_8005881C(p, 1);
                p->r0 = 0x1E;
                p->g0 = 0x1E;
                p->b0 = 0x1E;
                p->r1 = 0x1E;
                p->g1 = 0x1E;
                p->b1 = 0x1E;
                p->r2 = 0xB4;
                p->g2 = 0xB4;
                p->b2 = 0xB4;
                p->r3 = 0xB4;
                p->g3 = 0xB4;
                p->b3 = 0xB4;
            }
        }
        break;
    case 1:
        s->timer++;
        for (j = 0; j < 2; j++) {
            for (i = 0; i < 3; i++) {
                p = &h->shadeB[j * 3 + i];
                k = D_800747BC[j].x;
                if (j == 0) {
                    x = k - s->timer * 3;
                } else {
                    x = k + s->timer * 3;
                }
                y = D_800747BC[j].y;
                p->x0 = x;
                p->x1 = x + 0x10A;
                p->x2 = x;
                p->x3 = x + 0x10A;
                p->y0 = y;
                p->y1 = y;
                p->y2 = y + 0xC;
                p->y3 = y + 0xC;
            }
        }
        if (D_800747BC[0].x - s->timer * 3 == D_800747A4[0].x) {
            D_80170698[D_80179770 ^ 1] = D_80170698[D_80179770];
            func_8003F028(0, 3, -1);
            s->timer = 40;
            s->state++;
        }
        break;
    case 2:
        if (--s->timer == 0) {
            s->pos = 0;
            s->state++;
        }
        break;
    case 3:
        s->pos++;
        for (i = 1; i < 3; i++) {
            p = &h->shadeB[i];
            x = D_800747A4[i].x;
            t = D_800747A4[0].x + s->pos;
            if (t < x) {
                x = t;
            } else {
                s->flags |= (i == 1) ? 1 : 2;
            }
            y = D_800747A4[i].y;
            t = D_800747A4[0].y + s->pos;
            if (t < y) {
                y = t;
            } else {
                s->flags |= (i == 1) ? 4 : 8;
            }
            setXY4(p, x, y, x + 0x10A, y, x, y + 0xC, x + 0x10A, y + 0xC);
        }
        for (i = 4; i < 6; i++) {
            p = &h->shadeB[i];
            x = D_800747A4[i].x;
            k = s->pos;
            t = D_800747A4[3].x - k;
            if (x < t) {
                x = t;
            } else {
                s->flags |= (i == 4) ? 0x10 : 0x20;
            }
            y = D_800747A4[i].y;
            t = D_800747A4[3].y + s->pos;
            if (t < y) {
                y = t;
            } else {
                s->flags |= (i == 4) ? 0x40 : 0x80;
            }
            setXY4(p, x, y, x + 0x10A, y, x, y + 0xC, x + 0x10A, y + 0xC);
        }
        if (s->flags == 0xFF) {
            s->flags = 0;
            s->pos = 30;
            D_80170698[D_80179770 ^ 1] = D_80170698[D_80179770];
            s->state++;
        }
        break;
    case 4:
        if (--s->pos == 0) {
            s->timer = 0;
            s->pos = 0;
            s->state++;
        }
        break;
    case 5:
        s->timer++;
        b = 0xFF;
        a = b - s->timer * 4;
        if (a < 0) {
            a = 0;
        }
        b = b - s->timer * 2;
        if (b < 0) {
            b = 0;
        }
        for (i = 0; i < 6; i++) {
            p = &h->shadeB[i];
            func_8005881C(p, 1);
            p->r0 = a;
            p->g0 = a;
            p->b0 = a;
            p->r1 = a;
            p->g1 = a;
            p->b1 = a;
            p->r2 = b;
            p->g2 = b;
            p->b2 = b;
            p->r3 = b;
            p->g3 = b;
            p->b3 = b;
        }
        if (a <= 0 && b <= 0) {
            D_80170698[D_80179770 ^ 1] = D_80170698[D_80179770];
            s->timer = 0;
            s->pos = 0;
            s->state++;
        }
        break;
    case 6:
    default:
        return 0;
    }
    D_8013C7D8 = D_80179768 + 0x178;
    if (s->state != 0) {
        for (i = 0; i < 6; i++) {
            func_8005018C(D_8013C7D8, &h->shadeB[i]);
        }
        if (s->state >= 5) {
            func_8005018C(D_8013C7D8, &D_8013D8A8[D_80179770]);
        } else {
            func_8005018C(D_8013C7D8, &D_8013D898[D_80179770]);
        }
    } else {
        s->state++;
    }
    return 1;
}
