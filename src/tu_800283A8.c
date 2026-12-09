#include "game.h"

typedef struct {
    SPRT a[10];
    SPRT b[10];
    SPRT c;
    SPRT d[2];
    DR_TPAGE tpage0;
    DR_TPAGE tpage1;
    DR_TPAGE tpage2;
} Panel;
extern u8 *D_80179768;
extern Panel D_8012B058[2];
void func_8005018C(u8 *ot, void *prim);
extern u16 D_8012B04A;
extern u16 D_8012B050[2];
extern s32 D_80072C84[];
extern u16 D_8012B054[2];
typedef struct {
    s16 w;
    s16 h;
    s16 u;
    s16 v;
} SprDef;
u16 func_80051DCC(s32 a);
u16 func_80051E48(s32 a, s32 b);
void func_80055EEC(void *p, s32 c, s32 n);
void func_80058844(SPRT *p, s32 abe);
void func_80058A40(DR_TPAGE *p, s32 dfe, s32 dtd, u16 tpage);
void func_8005BCBC(u32 *addr);
TIM_IMAGE *func_8005BCCC(TIM_IMAGE *tim);
typedef struct {
    u16 active;
    s16 x;
    s16 y;
} PanelPos;
extern s16 D_8012B04C;
extern PlayerState D_80176EE0;
typedef struct {
    u16 active;
    u16 x;
    u16 y;
} PanelPos_2;
extern char D_8012B038[];
u16 func_80058678(s32 x, s32 y);
typedef struct {
    s16 unk_00;
    s16 x;
    s16 y;
} PanelPos_3;
s32 func_80059098(s32 mode);
extern s32 D_800724D8;
extern u8 D_80073D28;
extern u8 D_80073D29;
extern u32 D_80073D2C;
extern u8 D_80073D30;
extern u8 D_80073D31;
extern u32 D_80073D34;
extern s16 D_80073CC4[];
typedef struct {
    u8 pad_00[0x62];
    u16 unk_62;
    u8 pad_64[2];
    u16 unk_66;
} Unk8002A2E8;
extern u32 D_80073D24;
void func_80053178(void);
extern s32 g_grade_score_table[];
typedef struct {
    u16 unk_0;
    u16 unk_2;
    u16 unk_4;
    u8 pad_6[0x36];
} Unk800722A0;
extern Unk800722A0 D_800722A0[];
extern POLY_G4 D_8012B428[2][4];
typedef struct {
    u16 enable;
    u16 x;
    u16 y;
} HudPos;
void func_80028D50(u8 arg0);
char *func_800295B8(u32 frames);
void func_80029BD4(u8 mode, s32 alt);
void func_8002A228(PlayerState *p);
s32 func_8002A2E8(Unk8002A2E8 *p);
s32 func_8002A544(s16 grade);
void func_8002A580(PlayerState *p);
void func_8002A63C(void);

SprDef D_80072244[10] = {
    { 20, 8, 0, 68 },
    { 20, 8, 40, 60 },
    { 28, 26, 0, 0 },
    { 52, 6, 80, 52 },
    { 42, 16, 144, 52 },
    { 24, 8, 0, 52 },
    { 24, 8, 0, 52 },
    { 20, 8, 0, 60 },
    { 14, 6, 40, 52 },
    { 42, 16, 144, 68 },
};

PanelPos D_80072294[2][2][10] = {
    {
        {
            { 1, 113, 14 },
            { 0, 246, 45 },
            { 1, 83, 22 },
            { 0, 246, 56 },
            { 1, 69, 52 },
            { 1, 86, 79 },
            { 1, 86, 123 },
            { 1, 89, 161 },
            { 0, 211, 210 },
            { 0, 210, 55 },
        },
        {
            { 1, 113, 14 },
            { 0, 246, 45 },
            { 1, 210, 22 },
            { 0, 246, 56 },
            { 0, 0, 55 },
            { 1, 210, 79 },
            { 1, 210, 123 },
            { 1, 210, 161 },
            { 0, 211, 210 },
            { 1, 210, 52 },
        },
    },
    {
        {
            { 1, 12, 14 },
            { 0, 280, 20 },
            { 0, 107, 25 },
            { 0, 280, 40 },
            { 0, 107, 55 },
            { 0, 107, 85 },
            { 0, 107, 170 },
            { 0, 109, 158 },
            { 0, 12, 202 },
            { 0, 0, 0 },
        },
        {
            { 1, 216, 14 },
            { 0, 280, 20 },
            { 0, 186, 25 },
            { 0, 280, 40 },
            { 0, 172, 55 },
            { 0, 190, 85 },
            { 0, 190, 170 },
            { 0, 190, 158 },
            { 0, 216, 202 },
            { 0, 0, 0 },
        },
    },
};

s32 D_80072384[] = { 786433, 14, 1311000 };

Unk800722A0 D_80072390[] = {
    {
        1,
        0x006B,
        0x0016,
        {
            0, 0, 0x18, 1, 0x28, 0, 0, 0, 0x6B, 0, 0x37, 0, 1, 0, 0x6C, 0, 0x4F, 0, 1, 0, 0x6C, 0,
            0x7B, 0, 1, 0, 0x6C, 0, 0xA1, 0, 0, 0, 0x0C, 0, 0xCA, 0, 1, 0, 0x6C, 0, 0x34, 0, 1, 0,
            0xD8, 0, 0x0E, 0, 0, 0, 0x18, 1, 0x14, 0,
        },
    },
};

s32 D_800723CC[] = {
    12189697, 22, 2621720, 11206657, 65588, 5177533, 12386305, 65659, 10551488, 15400960, 202,
    3604652,
};

PanelPos_2 D_800723FC[2][2][4] = {
    {
        {
            { 1, 0x006E, 0x0043 },
            { 0, 0x011D, 0x008A },
            { 1, 0x006E, 0x0085 },
            { 1, 0x0079, 0x00CB },
        },
        {
            { 1, 0x00D2, 0x0043 },
            { 0, 0x011D, 0x008A },
            { 1, 0x00D2, 0x0085 },
            { 1, 0x0079, 0x00CB },
        },
    },
    {
        {
            { 0, 0x006B, 0x0046 },
            { 0, 0x006B, 0x008C },
            { 0, 0x006B, 0x00B4 },
            { 1, 0x0079, 0x00CA },
        },
        {
            { 0, 0x00D6, 0x0046 },
            { 0, 0x00D6, 0x008C },
            { 0, 0x00D6, 0x00B4 },
            { 0, 0x00EB, 0x00CA },
        },
    },
};

s32 D_8007245C[] = { 7077889, 67, 9175147, 7077889, 65669, 13238290, 13959169, 67, 9175254, 13959169, 65669, 13238495 };

PanelPos D_8007248C[2] = { { 1, 93, 102 }, { 1, 210, 102 } };

s32 D_80072498[] = { 0, 0, 0 };

PanelPos D_800724A4[2] = { { 1, 108, 102 }, { 1, 196, 102 } };

PanelPos_3 D_800724B0[][2] = {
    { { 1, 50, 215 }, { 1, 280, 215 } },
    { { 1, 30, 217 }, { 1, 290, 217 } },
    { { 1, 90, 25 }, { 1, 290, 25 } },
};

s32 D_800724D4[2] = { -1, -1 };

HudPos D_800724DC[][2][3] = {
    {
        { { 1, 0x0055, 0x00B6 }, { 1, 0x0056, 0x00C1 }, { 1, 0x0055, 0x00C6 } },
        { { 1, 0x00D0, 0x00B6 }, { 1, 0x00D1, 0x00C1 }, { 1, 0x00D0, 0x00C6 } },
    },
    {
        { { 1, 0x006B, 0x00B3 }, { 1, 0x006C, 0x00BE }, { 1, 0x006B, 0x00C3 } },
        { { 1, 0x00BC, 0x00B3 }, { 1, 0x00BD, 0x00BE }, { 1, 0x00BC, 0x00C3 } },
    },
    {
        { { 1, 0x006B, 0x00B6 }, { 1, 0x006C, 0x00C1 }, { 1, 0x006B, 0x00C6 } },
        { { 1, 0x00BC, 0x00B6 }, { 1, 0x00BD, 0x00C1 }, { 1, 0x00BC, 0x00C6 } },
    },
};

s16 D_80072548 = 0;

void func_800283A8(void) {
    SPRT *p;
    s32 n;
    u8 *ot;

    p = D_801C1220[D_80179770].small;
    n = D_8012B050[D_80179770];
    ot = D_80179768 + 0x180;
    while (n-- > 0) {
        func_8005018C(ot, p++);
    }
    func_8005018C(ot, &D_8012B058[D_80179770].tpage0);
    n = D_8012B054[D_80179770];
    p = D_801C1220[D_80179770].big;
    while (n-- > 0) {
        func_8005018C(ot, p++);
    }
    func_8005018C(ot, &D_8012B058[D_80179770].tpage1);
    D_8012B054[D_80179770] = 0;
    D_8012B050[D_80179770] = 0;
}

void func_80028518(s32 x, s32 y, u8 *str, PlayerState *ps) {
    SPRT *p;
    s16 cx;
    s16 cy;
    s32 left;

    cx = x;
    cy = y;
    p = &D_801C1220[D_80179770].small[D_8012B050[D_80179770]];
    left = x;
    while (*str != 0) {
        if (*str == '\n') {
            cx = left;
            cy += 9;
            str++;
        } else {
            if ((*str >= '0' && *str <= '9') || *str == '?') {
                p->x0 = cx;
                p->y0 = cy;
                if (*str == '?') {
                    p->u0 = 0x50;
                } else {
                    p->u0 = (*str - '0') * 8;
                }
                p->v0 = 0x7B;
                p->clut = D_8012B04A;
                if (ps != NULL) {
                    if (D_80072C84[ps->unk_62] / 0x10000 >= 20 || (ps->flags & 0x800000)) {
                        p->clut = 0x43E;
                    }
                }
                p++;
                D_8012B050[D_80179770]++;
            }
            str++;
            cx += 8;
        }
    }
}

void func_80028688(s32 x, s32 y, u8 *str, PlayerState *ps) {
    SPRT *p;
    s16 cx;
    s16 cy;
    s32 left;

    cx = x;
    cy = y;
    p = &D_801C1220[D_80179770].big[D_8012B054[D_80179770]];
    left = x;
    while (*str != 0) {
        if (*str == '\n') {
            cx = left;
            cy += 14;
        } else {
            if (*str >= '0' && *str <= ':') {
                p->x0 = cx;
                p->y0 = cy;
                if (*str == ':') {
                    p->u0 = 0x65;
                    p->w = 8;
                    p->h = 13;
                } else {
                    p->u0 = (*str - '0') * 10;
                    p->w = 10;
                    p->h = 13;
                }
                p->v0 = 0x6D;
                p->clut = D_8012B04A;
                if (ps != NULL) {
                    if (D_80072C84[ps->unk_62] / 0x10000 >= 20 || (ps->flags & 0x800000)) {
                        p->clut = 0x43E;
                    }
                }
                p++;
                D_8012B054[D_80179770]++;
            }
            if (*str == ':') {
                cx += 8;
            } else {
                cx += 10;
            }
        }
        str++;
    }
}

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
        if (func_8003F4F4((u32 *)0x801C9000, "TIM/COL.TIM") >= 0) {
            break;
        }
    }
    func_8005BCBC((u32 *)0x801C9000);
    func_8005BCCC(&tim);
    tim.crect->x = 0xC0;
    tim.crect->y = 0x1E7;
    LoadImage(tim.crect, tim.caddr);
}

void func_80028D50(u8 arg0) {
    s32 j;
    s32 i;
    PanelPos *p1;
    PanelPos *p2;
    SPRT *a;
    SPRT *b;

    for (j = 0; j < 2; j++) {
        p1 = D_80072294[arg0][0];
        p2 = D_80072294[arg0][1];
        if (arg0 == 0 && (D_801C1208 & 0x400)) {
            p1 = D_80072294[arg0][1];
        }
        a = D_8012B058[j].a;
        b = D_8012B058[j].b;
        for (i = 0; i < 10; i++, a++, b++, p1++, p2++) {
            if (p1->active != 0) {
                if (i == 0 && (D_80176938[0].flags & 0x10000000)) {
                    a->x0 = p1->x;
                    a->y0 = p1->y + 0xC3;
                } else {
                    a->x0 = p1->x;
                    a->y0 = p1->y + 0xA;
                }
            }
            if (arg0 != 0 && p2->active != 0) {
                if (i == 0 && (D_80176EE0.flags & 0x10000000)) {
                    b->x0 = p2->x;
                    b->y0 = p2->y + 0xC3;
                } else {
                    b->x0 = p2->x;
                    b->y0 = p2->y + 0xA;
                }
            }
        }
    }
    D_8012B04C = arg0;
}

void func_80028F10(u8 arg0) {
    char buf1[64];
    char buf2[64];
    PlayerState *p1;
    PlayerState *p2;
    PanelPos_2 *pos1;
    PanelPos_2 *pos2;
    s32 i;
    s32 x;

    pos1 = D_800723FC[arg0][0];
    pos2 = D_800723FC[arg0][1];
    p1 = &D_80176938[0];
    p2 = &D_80176938[1];
    if (arg0 == 0 && (D_801C1208 & 0x400)) {
        p1 = p2;
        pos1 = D_800723FC[0][1];
    }
    if (D_80172300.unk_10 != 0) {
        func_80029BD4(arg0, ((u32)D_801C1208 >> 12) & 1);
    }
    for (i = 0; i < 4; i++, pos1++, pos2++) {
        switch (i) {
        case 0:
            if (p1->grade >= 17) {
                memcpy(buf1, "??????", 7);
            } else {
                sprintf(buf1, "%d", p1->unk_70);
            }
            if (p2->grade >= 17) {
                memcpy(buf2, "??????", 7);
            } else {
                sprintf(buf2, "%d", p2->unk_70);
            }
            break;
        case 1:
            sprintf(buf1, "%d", (u16)p1->unk_60);
            sprintf(buf2, "%d", (u16)p2->unk_60);
            break;
        case 2:
            sprintf(buf1, "%d", p1->score);
            sprintf(buf2, "%d", p2->score);
            break;
        case 3:
            strcpy(buf1, func_800295B8(p1->unk_54));
            strcpy(buf2, func_800295B8(p2->unk_54));
            break;
        }
        if (pos1->active != 0) {
            if (i == 3) {
                if (p1->flags & 0x10000000) {
                    func_80028688((u16)pos1->x, (u16)(pos1->y - 0xBB), buf1, p1);
                } else {
                    func_80028688((u16)pos1->x, (u16)(pos1->y + 0xA), buf1, p1);
                }
            } else {
                if (arg0 == 0 && (D_801C1208 & 0x200)) {
                    x = pos1->x - strlen(buf1) * 8;
                    func_80028518((u16)x, (u16)(pos1->y + 0xA), buf1, p1);
                } else {
                    func_80028518((u16)pos1->x, (u16)(pos1->y + 0xA), buf1, p1);
                }
            }
        }
        if (arg0 != 0 && pos2->active != 0) {
            if (i == 3) {
                if (p2->flags & 0x10000000) {
                    func_80028688((u16)pos2->x, (u16)(pos2->y - 0xBB), buf2, p2);
                } else {
                    func_80028688((u16)pos2->x, (u16)(pos2->y + 0xA), buf2, p2);
                }
            } else {
                x = pos2->x - strlen(buf2) * 8;
                func_80028518((u16)x, (u16)(pos2->y + 0xA), buf2, p2);
            }
        }
    }
}

void func_800292E4(u8 arg0) {
    char buf[8];
    s16 i;
    s16 x;
    s16 w;
    u8 *ot;
    SPRT *s;
    PanelPos *pos;
    PanelPos *pos2;
    PlayerState *p;
    PlayerState *p2;

    ot = D_80179768 + 0x190;
    p = &D_80176938[0];
    p2 = &D_80176938[1];
    if (arg0 == 0) {
        for (i = 0; i < 2; i++) {
            p = &D_80176938[i];
            pos = &D_8007248C[i];
            if (p->unk_35 != 0) {
                break;
            }
        }
        if (i < 2) {
            s = &D_8012B058[D_80179770].d[0];
            s->x0 = pos->x;
            s->y0 = pos->y;
            func_8005018C(ot, s);
            sprintf(buf, "%d", p->unk_35);
            if (i == 0) {
                w = strlen(buf) * 8 + 1;
                x = pos->x - w;
            } else {
                x = pos->x + s->w + 2;
            }
            func_80028518((u16)x, (u16)(pos->y + 6), buf, p);
        }
    } else {
        pos = &D_800724A4[0];
        sprintf(buf, "%d", 2);
        pos2 = &D_800724A4[1];
        if (p->unk_35 != 0) {
            s = &D_8012B058[D_80179770].d[0];
            s->x0 = pos->x;
            s->y0 = pos->y;
            func_8005018C(ot, s);
            sprintf(buf, "%d", p->unk_35);
            x = pos->x + s->w + 2;
            func_80028518((u16)x, (u16)(pos->y + 6), buf, p);
        }
        if (p2->unk_35 != 0) {
            s = &D_8012B058[D_80179770].d[1];
            s->x0 = pos2->x;
            s->y0 = pos2->y;
            func_8005018C(ot, s);
            sprintf(buf, "%d", p2->unk_35);
            w = strlen(buf) * 8 + 1;
            x = pos2->x - w;
            func_80028518((u16)x, (u16)(pos2->y + 6), buf, p2);
        }
    }
}

char *func_800295B8(u32 frames) {
    s32 cs;

    frames %= 216000;
    cs = frames % 3600 % 60;
    if (cs != 0) {
        cs = cs * 5 / 3;
    }
    sprintf(D_8012B038, "%02d:%02d:%02d", frames / 3600, frames % 3600 / 60, cs);
    return D_8012B038;
}

void func_800296A4(u8 arg0) {
    PanelPos *pos1;
    PanelPos *pos2;
    SPRT *a;
    SPRT *b;
    u8 *ot;
    PlayerState *p;
    s32 i;
    u16 u;
    u16 v;
    PlayerState *p2;
    s32 m;
    s32 off;

    ot = D_80179768 + 0x190;
    func_80028D50(arg0);
    pos1 = D_80072294[0][arg0 << 1];
    pos2 = D_80072294[0][(arg0 << 1) + 1];
    a = D_8012B058[D_80179770].a;
    p2 = &D_80176EE0;
    p = &D_80176938[0];
    b = D_8012B058[D_80179770].b;
    if (arg0 == 0 && (D_801C1208 & 0x400)) {
        p = &D_80176EE0;
        pos1 = D_80072294[0][1];
    }
    if (D_80172300.unk_10 != 0) {
        func_8005018C(ot, &D_8012B058[D_80179770].c);
    }
    if (!(D_801C1208 & 8)) {
        func_800292E4(arg0);
    }
    for (i = 0; i < 10; i++, a++, b++, pos1++, pos2++) {
        if (pos1->active != 0) {
            if (i == 2) {
                if (p->grade >= 18) {
                    u = 0xBE;
                    v = 0x41;
                    a->clut = 0x7C0C;
                } else {
                    off = 0;
                    if (p->grade != 0) {
                        off = (u16)(p->grade % 9) * 28;
                    }
                    v = D_80072244[2].v;
                    u = D_80072244[2].u + off;
                    m = p->grade % 9;
                    if (p->grade >= 9) {
                        v += 0x1A;
                        a->clut = ((m + 0x1E7) << 6) | 0xC;
                    } else {
                        a->clut = func_80051E48(0, m);
                    }
                    if (p->flags & 0x800000) {
                        a->clut = ((m + 0x1E7) << 6) | 0xC;
                    }
                }
                a->u0 = u;
                a->v0 = v;
            } else if (D_80072C84[p->unk_62] / 0x10000 >= 20 || (p->flags & 0x800000)) {
                a->clut = func_80058678(0x3E0, 0x10);
            } else {
                a->clut = D_8012B04A;
            }
            func_8005018C(ot, a);
        }
        if (arg0 != 0 && pos2->active != 0) {
            if (i == 2) {
                if (p2->grade >= 18) {
                    u = 0xBE;
                    v = 0x41;
                    b->clut = 0x7C0C;
                } else {
                    off = 0;
                    if (p2->grade != 0) {
                        off = (u16)(p2->grade % 9) * 28;
                    }
                    v = D_80072244[2].v;
                    u = D_80072244[2].u + off;
                    m = p2->grade % 9;
                    if (p2->grade >= 9) {
                        v += 0x1A;
                        b->clut = ((m + 0x1E7) << 6) | 0xC;
                    } else {
                        b->clut = func_80051E48(0, m);
                    }
                    if (p2->flags & 0x800000) {
                        b->clut = ((m + 0x1E7) << 6) | 0xC;
                    }
                }
                b->u0 = u;
                b->v0 = v;
            } else if (D_80072C84[p2->unk_62] / 0x10000 >= 20 || (p2->flags & 0x800000)) {
                b->clut = func_80058678(0x3E0, 0x10);
            } else {
                b->clut = D_8012B04A;
            }
            func_8005018C(ot, b);
        }
    }
    func_8005018C(ot, &D_8012B058[D_80179770].tpage2);
}

void func_80029BD4(u8 mode, s32 alt) {
    char buf[8];
    PanelPos_3 *pos;
    SPRT *s;
    s32 i;
    u16 x;

    if (mode == 0) {
        alt = 0;
        if (D_801C1208 & 0x400) {
            alt = 1;
        }
    }
    pos = &D_800724B0[mode][alt];
    for (i = 0; i < 2; i++) {
        s = &D_8012B058[i].c;
        s->x0 = pos->x;
        s->y0 = pos->y;
        if (D_80172300.unk_10 >= 2) {
            s->u0 = 0x50;
            s->v0 = 0x44;
        } else {
            s->u0 = 0x28;
            s->v0 = 0x44;
        }
    }
    sprintf(buf, "%d", D_80172300.unk_10);
    if (mode != 0) {
        x = pos->x - 3 - strlen(buf) * 8;
        func_80028518((u16)x, (u16)(pos->y - 3), buf, NULL);
    } else {
        x = pos->x - 3 - strlen(buf) * 10;
        func_80028688((u16)x, (u16)(pos->y - 7), buf, NULL);
    }
}

void func_80029D44(u32 *addr, TimPos *pos) {
    TIM_IMAGE img;

    func_8005BCBC(addr);
    func_8005BCCC(&img);
    img.prect->x = pos->px;
    img.prect->y = pos->py;
    LoadImage(img.prect, img.paddr);
    img.crect->x = pos->cx;
    img.crect->y = pos->cy;
    LoadImage(img.crect, img.caddr);
    func_80059098(0);
}

s32 func_80029DDC(void) {
    PlayerState *p1;
    PlayerState *p2;
    u8 active;
    s16 lv1;
    s16 lv2;

    active = 0;
    p1 = &D_80176938[0];
    p2 = &D_80176938[1];
    if ((p1->flags & 0x100001) == 1) {
        active = 1;
    } else {
        D_800724D4[0] = -1;
    }
    if ((p2->flags & 0x100001) == 1) {
        active |= 0x10;
    } else {
        D_800724D8 = -1;
    }
    if (active == 0) {
        return 0;
    }
    lv1 = func_8002A2E8(p1);
    lv2 = func_8002A2E8(p2);
    if (active & 1) {
        if (active & 0x10) {
            if (lv1 == 0 && lv2 == 0) {
                return 0;
            }
            if (lv1 != 0) {
                if (D_800724D4[0] == p1->unk_62) {
                    return 0;
                }
                if (p1->unk_4C == 0 && !(D_801C1208 & 8)) {
                    p1->unk_62 = D_80073CC4[lv1 - 1] - 1;
                    D_800724D4[0] = p1->unk_62;
                } else {
                    if (p1->unk_66 >= 9) {
                        return 0;
                    }
                    p1->unk_66++;
                    func_8002A228(p1);
                    if (!(D_801C1208 & 8)) {
                        func_8003F028(0, 0x1B, -1);
                    }
                    D_800724D4[0] = p1->unk_62;
                    if (p1->unk_62 >= p2->unk_62) {
                        return p1->unk_66;
                    }
                    goto end;
                }
            }
            if (lv2 != 0) {
                if (D_800724D8 == p2->unk_62) {
                    return 0;
                }
                if (p2->unk_4C == 0 && !(D_801C1208 & 8)) {
                    p2->unk_62 = D_80073CC4[lv2 - 1] - 1;
                    D_800724D8 = p2->unk_62;
                } else {
                    if (p2->unk_66 >= 9) {
                        return 0;
                    }
                    p2->unk_66++;
                    func_8002A228(p2);
                    if (!(D_801C1208 & 8)) {
                        func_8003F028(0, 0x1B, -1);
                    }
                    D_800724D8 = p2->unk_62;
                    if (p2->unk_62 >= p1->unk_62) {
                        return p2->unk_66;
                    }
                }
            }
        } else {
            if (D_800724D4[0] == p1->unk_62) {
                return 0;
            }
            if (lv1 == 0) {
                return 0;
            }
            if (p1->unk_4C == 0 && !(D_801C1208 & 8)) {
                p1->unk_62 = D_80073CC4[lv1 - 1] - 1;
                D_800724D4[0] = p1->unk_62;
            } else {
                if (p1->unk_66 < 9) {
                    p1->unk_66++;
                    func_8002A228(p1);
                    if (!(D_801C1208 & 8)) {
                        func_8003F028(0, 0x1B, -1);
                    }
                }
                D_800724D4[0] = p1->unk_62;
                return p1->unk_66;
            }
        }
    } else if (active & 0x10) {
        if (*(D_800724D4 + 1) == p2->unk_62) {
            return 0;
        }
        if (lv2 == 0) {
            return 0;
        }
        if (p2->unk_4C == 0 && !(D_801C1208 & 8)) {
            p2->unk_62 = D_80073CC4[lv2 - 1] - 1;
            *(D_800724D4 + 1) = p2->unk_62;
        } else if (p2->unk_66 < 9) {
            p2->unk_66++;
            func_8002A228(p2);
            if (!(D_801C1208 & 8)) {
                func_8003F028(0, 0x1B, -1);
            }
            *(D_800724D4 + 1) = p2->unk_62;
            return p2->unk_66;
        }
    }
end:
    return 0;
}

void func_8002A228(PlayerState *p) {
    if (p->unk_66 == D_80073D28 && p->unk_54 <= D_80073D2C && p->grade >= D_80073D29) {
        p->unk_68 |= 1;
    }
    if (p->unk_66 == D_80073D30 && p->unk_54 <= D_80073D34 && p->grade >= D_80073D31) {
        p->unk_68 |= 2;
    }
}

s32 func_8002A2E8(Unk8002A2E8 *p)
{
    s32 i;

    for (i = p->unk_66; i < 10; i++) {
        if (p->unk_62 >= D_80073CC4[i]) {
            return i + 1;
        }
    }
    return 0;
}

s16 func_8002A33C(s16 level)
{
    if (level >= 10) {
        level = 9;
    }
    return D_80073CC4[level];
}

s32 func_8002A378(PlayerState *p) {
    u8 promoted;

    if (p->flags & 0x300000) {
        return 0;
    }
    promoted = 0;
    if (p->grade > 16) {
        p->grade = 17;
        return 0;
    }
    while (p->score >= func_8002A544(p->grade)) {
        promoted = 1;
        p->grade++;
    }
    if (p->grade > 17) {
        p->grade = 17;
        return 0;
    }
    if (promoted) {
        func_8002A580(p);
        func_8003F028(0, 0x1D, -1);
        p->unk_58 = p->unk_54;
        p->unk_70 = func_8002A544(p->grade);
        return 1;
    }
    return 0;
}

void func_8002A460(PlayerState *p) {
    if (p->flags & 0x300000) {
        return;
    }
    if (p->unk_62 < D_80073CC4[9]) {
        return;
    }
    func_80053178();
    p->flags |= 0x100000;
    if (p->grade > 16 && p->score >= func_8002A544(p->grade) && p->unk_54 <= D_80073D24 && p->unk_68 == 3) {
        func_8002A580(p);
        func_8003F028(0, 0x1E, -1);
        p->grade = 18;
        p->unk_58 = p->unk_54;
    }
}

s32 func_8002A544(s16 grade)
{
    if (grade >= 18) {
        grade = 17;
    }
    return g_grade_score_table[grade];
}

void func_8002A580(PlayerState *p) {
    Unk800722A0 *e;
    Object *o;

    if (!(D_801C1208 & 0x100)) {
        e = &D_800722A0[p->unk_34];
    } else {
        e = &D_80072390[p->unk_34];
    }
    o = func_8004FDF4();
    if (o != NULL) {
        o->active = 1;
        o->type = 10;
        o->arg = p->grade;
        o->unk_08 = e->unk_2;
        o->unk_0A = e->unk_4;
        o->owner = p;
    }
}

void func_8002A63C(void) {
    s16 i;
    s16 j;
    POLY_G4 *p;
    POLY_G4 *row;

    for (j = 0; j < 2; j++) {
        row = D_8012B428[j];
        for (i = 0; i < 2; i++) {
            p = &row[i];
            func_800588E4(p);
            p->r0 = 0xC8;
            p->g0 = 0xC8;
            p->b0 = 0xC8;
            p->r1 = 0xC8;
            p->g1 = 0xC8;
            p->b1 = 0xC8;
            p->r2 = 0;
            p->g2 = 0;
            p->b2 = 0;
            p->r3 = 0;
            p->g3 = 0;
            p->b3 = 0;
            p->x0 = 0;
            p->y0 = 0;
            p->x1 = 0;
            p->y1 = 0;
            p->x2 = 0;
            p->y2 = 0;
            p->x3 = 0;
            p->y3 = 0;
            p = &row[i + 2];
            func_800588E4(p);
            p->r0 = 0x60;
            p->g0 = 0xC0;
            p->b0 = 0x60;
            p->r1 = 0x60;
            p->g1 = 0xC0;
            p->b1 = 0x60;
            p->r2 = 0;
            p->g2 = 0;
            p->b2 = 0;
            p->r3 = 0;
            p->g3 = 0;
            p->b3 = 0;
            p->x0 = 0;
            p->y0 = 0;
            p->x1 = 0;
            p->y1 = 0;
            p->x2 = 0;
            p->y2 = 0;
            p->x3 = 0;
            p->y3 = 0;
        }
    }
}

static inline s16 clamp(s16 v) {
    v = v < 0 ? 0 : v > 20 ? 20 : v;
    return v;
}

void func_8002A7D4(u8 arg0) {
    HudPos *pos[2];
    char buf[8];
    PlayerState *ps0;
    POLY_G4 *row;
    u8 *ot;
    PlayerState *ps;
    PlayerState *ps1;
    POLY_G4 *bg;
    POLY_G4 *bar;
    s16 i;
    s16 lv;
    s16 lim;
    s16 n;
    u16 x;
    u16 y;

    ps0 = D_80176938;
    ot = D_80179768 + 0x180;
    pos[0] = D_800724DC[arg0][0];
    pos[1] = D_800724DC[arg0][1];
    ps1 = &D_80176938[1];
    if (arg0 == 0 && (D_801C1208 & 0x400)) {
        ps0 = ps1;
        pos[0] = D_800724DC[0][1];
    }
    row = D_8012B428[D_80179770];
    for (i = 0; i < 2; i++) {
        if (arg0 == 0 && i != 0) {
            continue;
        }
        ps = ps1;
        bg = &row[i];
        bar = &row[i + 2];
        if (i == 0) {
            ps = ps0;
        }
        if (ps->unk_62 > D_80073CC4[9]) {
            ps->unk_62 = D_80073CC4[9];
        }
        lv = clamp(D_80072C84[(s16)ps->unk_62] / 0x10000);
        if (ps->flags & 0x800000) {
            lv = 20;
        }
        if (pos[i][1].enable != 0) {
            x = pos[i][1].x;
            y = pos[i][1].y;
            bg->x0 = x;
            bg->y0 = y;
            bg->x1 = x + 22;
            bg->y1 = y;
            bg->x2 = x;
            bg->y2 = y + 2;
            bg->x3 = x + 22;
            bg->y3 = y + 2;
            x++;
            if (lv >= 20) {
                if (D_80072548 < 2) {
                    bar->r0 = 0x60;
                    bar->g0 = 0xC0;
                    bar->b0 = 0x60;
                    bar->r1 = 0x60;
                    bar->g1 = 0xC0;
                    bar->b1 = 0x60;
                } else {
                    bar->r0 = 0xC0;
                    bar->g0 = 0xC0;
                    bar->b0 = 0;
                    bar->r1 = 0xC0;
                    bar->g1 = 0xC0;
                    bar->b1 = 0;
                }
                D_80072548 = (D_80072548 + 1) % 4;
            } else {
                bar->r0 = 0x60;
                bar->g0 = 0xC0;
                bar->b0 = 0x60;
                bar->r1 = 0x60;
                bar->g1 = 0xC0;
                bar->b1 = 0x60;
            }
            bar->x0 = x;
            bar->y0 = y;
            bar->x1 = x + lv;
            bar->y1 = y;
            bar->x2 = x;
            bar->y2 = y + 2;
            bar->x3 = x + lv;
            bar->y3 = y + 2;
            func_8005018C(ot + 4, bg);
            func_8005018C(ot, bar);
        }
        n = ps->unk_66;
        if (D_80073CC4[(s16)(n < 10 ? n : 9)] > D_80073CC4[9]) {
            lim = D_80073CC4[9];
        } else {
            lim = D_80073CC4[(s16)(n < 10 ? n : 9)];
        }
        if (ps->unk_62 > lim) {
            ps->unk_62 = lim;
        }
        if (pos[i][0].enable != 0) {
            x = pos[i][0].x;
            y = pos[i][0].y;
            sprintf(buf, "%3d", ps->unk_62);
            func_80028518(x, y, buf, ps);
        }
        if (pos[i][2].enable != 0) {
            x = pos[i][2].x;
            y = pos[i][2].y;
            sprintf(buf, "%3d", lim);
            func_80028518(x, y, buf, ps);
        }
    }
}
