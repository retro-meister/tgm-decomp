#include "game.h"

typedef struct {
    u8 grade;
    char name[7];
    s32 score;
    u16 time;
    u8 unk_0E;
    u8 pad_0F[5];
} RankEntry;
extern RankEntry D_80170330[3];
extern RankEntry D_80171198[3];
void func_800403D0(s32);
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
    s16 w, h;
    s16 u, v;
    s16 x, y;
} SprDef;
extern HudShades D_80170698[2];
extern SPRT D_8013C7E8[2][96];
extern s16 D_8013D6E8[2];
extern SPRT D_8013D6F8[2][8];
extern s16 D_8013D838[2];
extern u16 D_8013D848[16];
extern u16 D_8013D868;
extern DR_TPAGE D_8013D878[2];
extern DR_TPAGE D_8013D888[2];
extern DR_TPAGE D_8013D898[2];
extern DR_TPAGE D_8013D8A8[2];
u16 func_80051DCC(s32 arg0);
u16 func_80051E48(s32 x, s32 y);
u16 func_80058678(s32 arg0, s32 arg1);
void func_80058844(void *p, s32 tge);
void func_80058A40(DR_TPAGE *p, s32 dfe, s32 dtd, s32 tpage);
s32 func_80055E9C(void *a, void *b, s32 size);
s32 func_8006DAD0(void *buf, s32 size, s32 addr);
s32 func_8006DA14(void *buf, s32 size, s32 offset);
extern u8 *D_80179768;
extern u8 *D_8013C7D8;
void func_8005018C(void *ot, void *prim);
extern u8 D_8013D8B8[];
void func_80055EEC(void *dst, s32 c, s32 n);
typedef struct {
    s16 state;
    s16 timer;
    s16 pos;
    s16 pad_06;
    u8 flags;
} RankAnim;
void func_800406E0(void);
char *func_800295B8(u32 val);
s32 func_8005610C(const char *a, const char *b, s32 n);
extern const char D_800702B0[];
typedef struct {
    char s[4];
} Name4;
extern u8 *D_800747F4;
typedef struct {
    SPRT sprt[6];
    DR_TPAGE tpage;
} SprtGroup6;
extern SprtGroup6 D_8013D8C8[2];
void func_80028518(u16 x, u16 y, char *str, s32 color);

s32 func_80044854(s16 x);
void func_800448C8(void);
void func_80044F94(void);
s32 func_80046170(char *arg0);
void func_8004626C(void);
void func_80046524(u16 x, u16 y, u8 *str, u8 color);
void func_80046708(u16 x, u16 y, u8 *str, u8 color);
s32 func_80046898(u8 *arg0, u8 *arg1, u8 arg2);
s32 func_800469F0(s32 value);
void func_80046A10(void);
void func_80046AF8(void);

u8 D_800746D4 = 0x80;

RankEntry D_800746D8[6] = {
    { 0x0B, { 83, 65, 75, 0, 0, 0, 0 }, 32400, 0x012C, 0, { 0, 0, 0, 0, 0 } },
    { 0x0A, { 67, 72, 73, 0, 0, 0, 0 }, 28800, 0x00C8, 0, { 0, 0, 0, 0, 0 } },
    { 9, { 78, 65, 73, 0, 0, 0, 0 }, 25200, 0x0064, 0, { 0, 0, 0, 0, 0 } },
    { 6, { 77, 73, 90, 0, 0, 0, 0 }, 21600, 0x012C, 0, { 0, 0, 0, 0, 0 } },
    { 5, { 75, 65, 82, 0, 0, 0, 0 }, 18000, 0x00C8, 0, { 0, 0, 0, 0, 0 } },
    { 4, { 78, 65, 71, 0, 0, 0, 0 }, 14400, 0x0064, 0, { 0, 0, 0, 0, 0 } },
};

s32 D_80074750[] = { 5526321, 0, 4476466, 0, 4477491, 0 };

SprDef D_80074768[2] = { { 208, 16, 0, 76, 20, 30 }, { 152, 16, 0, 60, 150, 130 } };

SprDef D_80074780[3] = { { 26, 6, 0, 92, 78, 0 }, { 28, 6, 40, 92, 135, 0 }, { 22, 6, 80, 92, 235, 0 } };

Pos16 D_800747A4[6] = { { 30, 63 }, { 35, 80 }, { 40, 97 }, { 30, 162 }, { 25, 179 }, { 20, 196 } };

Pos16 D_800747BC[2] = { { 330, 63 }, { -270, 162 } };

u16 D_800747C4 = 0;

void func_80044630(s32 arg0) {
    s32 i;

    switch (arg0) {
    case -1:
        for (i = 0; i < 3; i++) {
            D_800746D8[i].time = D_80073CC4[2 - i];
            D_800746D8[i + 3].time = D_80073CC4[2 - i];
            D_80170330[i] = D_800746D8[i];
            D_80171198[i] = D_800746D8[i + 3];
        }
        break;
    case 0:
        for (i = 0; i < 3; i++) {
            D_800746D8[i].time = D_80073CC4[2 - i];
            D_800746D8[i + 3].time = D_80073CC4[2 - i];
            D_80170330[i] = D_800746D8[i];
            D_80171198[i] = D_800746D8[i + 3];
        }
        func_80044F94();
        break;
    case 1:
        func_800403D0(func_80044854((s16)D_80171198[0].time) | 0x100);
        break;
    case 2:
        func_800448C8();
        break;
    }
}

s32 func_80044854(s16 x) {
    s32 i;
    for (i = 0; i < 9; i++) {
        if (D_80073CC4[i] >= x) {
            return i;
        }
        if (i < 9 && x < D_80073CC4[i + 1]) {
            return i + 1;
        }
    }
    return 9;
}

void func_800448C8(void) {
    HudShades *h;
    POLY_G4 *g;
    SPRT *s;
    s32 i, j, k;

    D_8013D868 = func_80051DCC(1);
    for (j = 0; j < 16; j++) {
        if (j == 0) {
            D_8013D848[0] = func_80051E48(0, 0);
        } else if (j == 8 || j == 15) {
            D_8013D848[j] = func_80058678(0x3E0, j == 8 ? 0x10 : 0x11);
        } else {
            D_8013D848[j] = func_80058678(0x3E0, j);
        }
    }

    for (i = 0; i < 2; i++) {
        h = &D_80170698[i];
        func_80058A40(&h->tpage[0], 0, 1, D_8013D868);
        func_80058A40(&h->tpage[1], 0, 1, D_8013D868);

        g = &h->bg[0];
        func_800588E4(g);
        g->r0 = 0x80;
        g->g0 = 0x80;
        g->b0 = 0x80;
        g->r1 = 0x80;
        g->g1 = 0x80;
        g->b1 = 0x80;
        g->r2 = 0xFF;
        g->g2 = 0xFF;
        g->b2 = 0xFF;
        g->r3 = 0xFF;
        g->g3 = 0xFF;
        g->b3 = 0xFF;
        g->x0 = 0xF;
        g->y0 = 0x2D;
        g->x1 = 0x140;
        g->y1 = 0x2D;
        g->x2 = 0xF;
        g->y2 = 0x2F;
        g->x3 = 0x140;
        g->y3 = 0x2F;

        g = &h->bg[1];
        func_800588E4(g);
        g->r0 = 0x80;
        g->g0 = 0x80;
        g->b0 = 0x80;
        g->r1 = 0x80;
        g->g1 = 0x80;
        g->b1 = 0x80;
        g->r2 = 0xFF;
        g->g2 = 0xFF;
        g->b2 = 0xFF;
        g->r3 = 0xFF;
        g->g3 = 0xFF;
        g->b3 = 0xFF;
        g->x0 = 0;
        g->y0 = 0x91;
        g->x1 = 0x12C;
        g->y1 = 0x91;
        g->x2 = 0;
        g->y2 = 0x93;
        g->x3 = 0x12C;
        g->y3 = 0x93;

        k = func_8005863C(0, 2, 0, 0);
        func_80058A40(&D_8013D878[i], 0, 1, k);
        k = func_8005863C(1, 1, 0, 0);
        func_80058A40(&D_8013D888[i], 0, 1, k);
        k = func_8005863C(0, 2, 0, 0);
        func_80058A40(&D_8013D898[i], 0, 1, k);
        k = func_8005863C(1, 1, 0, 0);
        func_80058A40(&D_8013D8A8[i], 0, 1, k);

        for (j = 0; j < 6; j++) {
            g = &h->shadeA[j];
            func_800588E4(g);
            func_8005881C(g, 1);
            g->r0 = 8;
            g->g0 = 8;
            g->b0 = 8;
            g->r1 = 8;
            g->g1 = 8;
            g->b1 = 8;
            g->r2 = 0x80;
            g->g2 = 0x80;
            g->b2 = 0x80;
            g->r3 = 0x80;
            g->g3 = 0x80;
            g->b3 = 0x80;
            g->x0 = D_800747A4[j].x;
            g->y0 = D_800747A4[j].y;
            g->x1 = D_800747A4[j].x + 0x10A;
            g->y1 = D_800747A4[j].y;
            g->x2 = D_800747A4[j].x;
            g->y2 = D_800747A4[j].y + 0xC;
            g->x3 = D_800747A4[j].x + 0x10A;
            g->y3 = D_800747A4[j].y + 0xC;

            g = &h->shadeB[j];
            func_800588E4(g);
            func_8005881C(g, 1);
            g->r0 = 8;
            g->g0 = 8;
            g->b0 = 8;
            g->r1 = 8;
            g->g1 = 8;
            g->b1 = 8;
            g->r2 = 0x80;
            g->g2 = 0x80;
            g->b2 = 0x80;
            g->r3 = 0x80;
            g->g3 = 0x80;
            g->b3 = 0x80;
            g->x0 = D_800747A4[j].x;
            g->y0 = D_800747A4[j].y;
            g->x1 = D_800747A4[j].x + 0x10A;
            g->y1 = D_800747A4[j].y;
            g->x2 = D_800747A4[j].x;
            g->y2 = D_800747A4[j].y + 0xC;
            g->x3 = D_800747A4[j].x + 0x10A;
            g->y3 = D_800747A4[j].y + 0xC;
        }

        for (k = 0; k < 2; k++) {
            s = &h->spr[k];
            func_80058934(s);
            func_80058844(s, 1);
            s->w = D_80074768[k].w;
            s->h = D_80074768[k].h;
            s->u0 = D_80074768[k].u;
            s->v0 = D_80074768[k].v;
            s->r0 = 0x80;
            s->g0 = 0x80;
            s->b0 = 0x80;
            s->x0 = D_80074768[k].x;
            s->y0 = D_80074768[k].y;
            s->clut = D_8013D848[0];
        }

        for (j = 0; j < 2; j++) {
            for (k = 0; k < 3; k++) {
                s = &h->row[j][k];
                func_80058934(s);
                func_80058844(s, 1);
                s->w = D_80074780[k].w;
                s->h = D_80074780[k].h;
                s->u0 = D_80074780[k].u;
                s->v0 = D_80074780[k].v;
                s->r0 = 0x80;
                s->g0 = 0x80;
                s->b0 = 0x80;
                s->x0 = D_80074780[k].x;
                s->y0 = j ? 0x98 : 0x34;
                s->clut = D_8013D848[0];
            }
        }

        D_8013D6E8[1] = 0;
        D_8013D6E8[0] = 0;
        for (j = 0; j < 96; j++) {
            s = &D_8013C7E8[i][j];
            func_80058934(s);
            func_80058844(s, 0);
            s->w = 0xC;
            s->h = 0xC;
            s->b0 = 0x80;
            s->g0 = 0x80;
            s->r0 = 0x80;
            s->clut = D_8013D848[0];
        }

        D_8013D838[1] = 0;
        D_8013D838[0] = 0;
        for (j = 0; j < 8; j++) {
            s = &D_8013D6F8[i][j];
            func_80058934(s);
            func_80058844(s, 0);
            s->w = 0x10;
            s->h = 0xC;
            s->b0 = 0x80;
            s->g0 = 0x80;
            s->r0 = 0x80;
            s->clut = D_8013D848[0];
        }
    }
    func_80046A10();
}

void func_80044F94(void) {
    s32 retry;
    s32 i;
    RankEntry *buf;

    buf = (RankEntry *)0x1F800000;
    D_801C0068.unk_12 = 1;
    for (retry = 0; retry < 10; retry++) {
        if (func_8006DAD0(buf, 0x78, 0x58) == 0x78) {
            break;
        }
    }
    for (i = 0; i < 3; i++) {
        if (func_80055E9C(&buf[i], &buf[i + 3], 0x14) == 0) {
            D_80170330[i] = buf[i];
        }
    }
    D_801C0068.unk_12 = 0;
}

void func_80045088(void) {
    u32 i;
    s32 size;

    D_801C0068.unk_12 = 1;
    size = 0x3C;
    for (i = 0; i < 3; i++) {
        if (func_8006DA14((u8 *)D_80170330, size, 0x58) == size) {
            break;
        }
    }
    for (i = 0; i < 3; i++) {
        if (func_8006DA14((u8 *)D_80170330, size, 0x58 + size) == size) {
            break;
        }
    }
    D_801C0068.unk_12 = 0;
}

void func_8004512C(void) {
    SPRT *s;
    s32 i;
    HudShades *h;

    s = D_8013C7E8[D_80179770];
    i = (*(u16 (*)[2])&D_8013D6E8)[D_80179770];
    D_8013C7D8 = D_80179768 + 0x180;
    h = &D_80170698[D_80179770];
    while (i-- > 0) {
        func_8005018C(D_8013C7D8, s++);
    }
    i = (*(u16 (*)[2])&D_8013D838)[D_80179770];
    s = D_8013D6F8[D_80179770];
    while (i-- > 0) {
        func_8005018C(D_8013C7D8, s++);
    }
    func_8005018C(D_8013C7D8, &h->tpage[0]);
    (*(u16 (*)[2])&D_8013D6E8)[D_80179770] = 0;
    (*(u16 (*)[2])&D_8013D838)[D_80179770] = 0;
}

void func_80045294(void) {
    func_800469F0(0);
    func_80055EEC(D_8013D8B8, 0, 10);
}

void func_800452C8(void) {
    HudShades *h;
    s16 i;
    s16 j;

    D_8013C7D8 = D_80179768 + 0x180;
    h = &D_80170698[D_80179770];
    func_8005018C(D_8013C7D8, &h->spr[0]);
    func_8005018C(D_8013C7D8, &h->spr[1]);
    func_8005018C(D_8013C7D8, &h->bg[0]);
    func_8005018C(D_8013C7D8, &h->bg[1]);
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 3; j++) {
            func_8005018C(D_8013C7D8, &h->row[i][j]);
        }
    }
    func_8005018C(D_8013C7D8, &h->tpage[1]);
}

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
    s = &(*(RankAnim *)&D_8013D8B8);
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

void func_80045CD0(void) {
    char buf[128];
    s32 i;
    u32 grade;

    D_800747C4++;
    for (i = 0; i < 3; i++) {
        sprintf(buf, "%d", i + 1);
        func_80046524(D_800747A4[i].x, D_800747A4[i].y + 1, buf, 0);
        sprintf(buf, "%s", D_80170330[i].name);
        if (func_80046170(buf)) {
            func_80046524(D_800747A4[i].x + 0x28, D_800747A4[i].y + 1, buf, (D_800747C4 & 4) ? 8 : 15);
        } else {
            func_80046524(D_800747A4[i].x + 0x28, D_800747A4[i].y + 1, buf, 0);
        }
        grade = D_80170330[i].grade;
        if (grade < 9) {
            sprintf(buf, "%d", 9 - grade);
            func_80046524(D_800747A4[i].x + 0x6E, D_800747A4[i].y + 1, buf, 0);
        } else if (grade >= 9 && grade < 19) {
            buf[0] = grade + 0x58;
            buf[1] = 0;
            if (grade == 18) {
                func_80046708(D_800747A4[i].x + 0x6E, D_800747A4[i].y + 1, buf, (D_800747C4 & 4) ? 8 : 15);
            } else {
                func_80046708(D_800747A4[i].x + 0x6E, D_800747A4[i].y + 1, buf, 8);
            }
        } else {
            func_80046524(D_800747A4[i].x + 0x6E, D_800747A4[i].y + 1, "?", 0);
        }
        func_80046524(D_800747A4[i].x + 0xB1, D_800747A4[i].y + 1, func_800295B8(D_80170330[i].score), 0);
    }
    for (i = 0; i < 3; i++) {
        sprintf(buf, "%d", i + 1);
        func_80046524(D_800747A4[i + 3].x, D_800747A4[i + 3].y + 1, buf, 0);
        sprintf(buf, "%s", D_80171198[i].name);
        if (func_80046170(buf)) {
            func_80046524(D_800747A4[i + 3].x + 0x28, D_800747A4[i + 3].y + 1, buf, (D_800747C4 & 4) ? 8 : 15);
        } else {
            func_80046524(D_800747A4[i + 3].x + 0x28, D_800747A4[i + 3].y + 1, buf, 0);
        }
        grade = D_80171198[i].grade;
        if (grade < 9) {
            sprintf(buf, "%d", 9 - grade);
            func_80046524(D_800747A4[i + 3].x + 0x6E, D_800747A4[i + 3].y + 1, buf, 0);
        } else if (grade >= 9 && grade < 19) {
            buf[0] = grade + 0x58;
            buf[1] = 0;
            if (grade == 18) {
                func_80046708(D_800747A4[i + 3].x + 0x6E, D_800747A4[i + 3].y + 1, buf, (D_800747C4 & 4) ? 8 : 15);
            } else {
                func_80046708(D_800747A4[i + 3].x + 0x6E, D_800747A4[i + 3].y + 1, buf, 8);
            }
        } else {
            func_80046524(D_800747A4[i + 3].x + 0x6E, D_800747A4[i + 3].y + 1, "?", 0);
        }
        func_80046524(D_800747A4[i + 3].x + 0xB1, D_800747A4[i + 3].y + 1, func_800295B8(D_80171198[i].score), 0);
    }
    func_80046AF8();
}

const char D_800702B0[] = "end";

char *D_800747C8[] = { "NIN", "KRB", "MEG", "AYA", "J99", D_800702B0 };

char *D_800747E0[] = { "TZW", "B G", "B.G", "ART", D_800702B0 };

s32 func_80046170(char *arg0) {
    s16 i;

    for (i = 0; func_8005610C(D_800747C8[i], D_800702B0, 3) != 0; i++) {
        if (func_8005610C(D_800747C8[i], arg0, 3) == 0) {
            return 1;
        }
    }
    for (i = 0; func_8005610C(D_800747E0[i], D_800702B0, 3) != 0; i++) {
        if (func_8005610C(D_800747E0[i], arg0, 3) == 0) {
            *(Name4 *)arg0 = *(Name4 *)"SZK";
            return 0;
        }
    }
    return 0;
}

void func_8004626C(void) {
    HudShades *h = &D_80170698[D_80179770];
    POLY_G4 *p;
    s32 i;
    s32 hit;

    func_800452C8();
    func_80045CD0();
    D_8013C7D8 = D_80179768 + 0x180;
    for (i = 0; i < 6; i++) {
        hit = 0;
        if (i < 3) {
            if (D_80170330[i].time >= D_80073CC4[9]) {
                hit = 1;
            }
        } else if (D_80171198[i - 3].time >= D_80073CC4[9]) {
            hit = 1;
        }
        p = &h->shadeA[i];
        if (hit) {
            func_8005881C(p, 1);
            p->g0 = 0x10;
            p->g1 = 0x10;
            p->g2 = 0x80;
            p->g3 = 0x80;
            p->r0 = 0;
            p->b0 = 0;
            p->r1 = 0;
            p->b1 = 0;
            p->r2 = 0;
            p->b2 = 0;
            p->r3 = 0;
            p->b3 = 0;
            func_8005018C(D_8013C7D8 + 4, p);
        }
    }
    func_8005018C(D_8013C7D8 + 4, &D_8013D888[D_80179770]);
    for (i = 0; i < 6; i++) {
        hit = 0;
        if (i < 3) {
            if (D_80170330[i].time >= D_80073CC4[9]) {
                hit = 1;
            }
        } else if (D_80171198[i - 3].time >= D_80073CC4[9]) {
            hit = 1;
        }
        p = &h->shadeA[i];
        if (!hit) {
            func_8005881C(p, 1);
            p->r0 = 8;
            p->g0 = 8;
            p->b0 = 8;
            p->r1 = 8;
            p->g1 = 8;
            p->b1 = 8;
            p->r2 = 0x80;
            p->g2 = 0x80;
            p->b2 = 0x80;
            p->r3 = 0x80;
            p->g3 = 0x80;
            p->b3 = 0x80;
            func_8005018C(D_8013C7D8 + 4, p);
        }
    }
    func_8005018C(D_8013C7D8 + 4, &D_8013D878[D_80179770]);
    func_800406E0();
}

void func_80046524(u16 x, u16 y, u8 *str, u8 color) {
    u8 u;
    u8 v;
    SPRT *s;
    s16 start_x;
    s16 step;
    u8 c;

    s = &D_8013C7E8[D_80179770][(*(u16 (*)[2])&D_8013D6E8)[D_80179770]];
    start_x = x;
    step = 12;
    if (color == 0xFF) {
        step = 10;
        color = 0;
    }
    while (*str != 0) {
        if (*str == '\n') {
            x = start_x;
            y += 12;
            str++;
            continue;
        }
        c = *str;
        if (func_80046898(&u, &v, c) != 0 && c != ' ') {
            s->u0 = u;
            s->x0 = x;
            s->y0 = y;
            s->v0 = v;
            s->clut = D_8013D848[color];
            if (func_800469F0(-1) == 0) {
                s->r0 = 0x80;
                s->g0 = 0x80;
                s->b0 = 0x80;
            } else {
                s->r0 = D_800746D4;
                s->g0 = D_800746D4;
                s->b0 = D_800746D4;
            }
            s++;
            (*(u16 (*)[2])&D_8013D6E8)[D_80179770]++;
        }
        if (c == ':') {
            s16 narrow = step - 4;

            x += narrow;
        } else {
            x += step;
        }
        str++;
    }
}

void func_80046708(u16 x, u16 y, u8 *str, u8 color) {
    SPRT *s;
    s16 start_x;
    u8 c;

    s = &D_8013D6F8[D_80179770][(*(u16 (*)[2])&D_8013D838)[D_80179770]];
    start_x = x;
    while ((c = *str) != 0) {
        if (c == '\n') {
            x = start_x;
            y += 12;
            str++;
        } else {
            if (c >= 'a' && c <= 'j') {
                s->u0 = (c - 'a') * 16;
                s->v0 = 0x30;
                s->x0 = x;
                s->y0 = y;
                s->clut = D_8013D848[color];
                (*(u16 (*)[2])&D_8013D838)[D_80179770]++;
                if (func_800469F0(-1) == 0) {
                    s->r0 = 0x80;
                    s->g0 = 0x80;
                    s->b0 = 0x80;
                } else {
                    s->r0 = D_800746D4;
                    s->g0 = D_800746D4;
                    s->b0 = D_800746D4;
                }
                s++;
            }
            str++;
            x += 16;
        }
    }
}

s32 func_80046898(u8 *arg0, u8 *arg1, u8 arg2) {
    s32 i;

    *arg1 = 0;
    *arg0 = 0;
    if (arg2 >= 'A' && arg2 <= 'Z') {
        if (arg2 < 'V') {
            *arg0 = (arg2 - 'A') * 12;
            *arg1 = 0;
        } else {
            *arg0 = (arg2 - 'V') * 12;
            *arg1 = 12;
        }
        return 1;
    }
    if (arg2 >= '0' && arg2 <= '9') {
        *arg0 = (arg2 - '0') * 12;
        *arg1 = 36;
        return 1;
    }
    for (i = 0; i < 10; i++) {
        if (arg2 == D_800747F4[i]) {
            *arg0 = i * 12;
            *arg1 = 24;
            return 1;
        }
    }
    if (arg2 == 'y' || arg2 == 'z') {
        *arg0 = (arg2 == 'y') ? 0x3C : 0x48;
        *arg1 = 12;
        return 1;
    }
    if (arg2 == ':') {
        *arg0 = 0x79;
        *arg1 = 36;
        return 1;
    }
    return 0;
}

s32 func_800469F0(s32 value) {
    if (value != -1) {
        D_800747F8 = value;
    }
    return D_800747F8;
}

void func_80046A10(void) {
    s32 i;
    s32 j;
    SprtGroup6 *g;
    SPRT *s;

    for (i = 0; i < 2; i++) {
        g = &D_8013D8C8[i];
        func_80058A40(&g->tpage, 0, 1, func_80051DCC(0));
        for (j = 0; j < 6; j++) {
            s = &g->sprt[j];
            func_80058934(s);
            func_80058844(s, 1);
            s->h = 0xC;
            s->w = 0xC;
            s->u0 = 0x10;
            s->v0 = 0xCF;
            s->b0 = 0x80;
            s->g0 = 0x80;
            s->r0 = 0x80;
            s->clut = func_80051E48(0, 0);
        }
    }
}

void func_80046AF8(void) {
    char buf[8];
    SprtGroup6 *g;
    SPRT *s;
    s32 i;
    s32 count;
    u8 val;
    s32 x;
    s32 y;

    count = 0;
    g = &D_8013D8C8[D_80179770];
    D_8013C7D8 = D_80179768 + 0x180;
    for (i = 0; i < 6; i++) {
        if (i < 3) {
            val = D_80170330[i].unk_0E;
        } else {
            val = D_80171198[i - 3].unk_0E;
        }
        if (val != 0) {
            s = &g->sprt[i];
            x = D_800747A4[i].x;
            y = D_800747A4[i].y;
            sprintf(buf, "%d", val);
            func_80028518(x + 0x94, y + 4, buf, 0);
            s->x0 = x + 0x87;
            s->y0 = y + 1;
            func_8005018C(D_8013C7D8, s);
            count++;
        }
    }
    if (count != 0) {
        func_8005018C(D_8013C7D8, &g->tpage);
    }
}

u8 *D_800747F4 = "#$%&'.!?*_";

s32 D_800747F8 = 0;
