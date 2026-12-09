#include "game.h"

#define setRGB0(p, _r0, _g0, _b0) \
    (p)->r0 = _r0, (p)->g0 = _g0, (p)->b0 = _b0

#define setXY0(p, _x0, _y0) \
    (p)->x0 = (_x0), (p)->y0 = (_y0)

#define setWH(p, _w, _h) \
    (p)->w = (_w), (p)->h = (_h)

#define setUV0(p, _u0, _v0) \
    (p)->u0 = (_u0), (p)->v0 = (_v0)

#define setXYWH(p, _x0, _y0, _w, _h) \
    (p)->x0 = (_x0), (p)->y0 = (_y0), \
    (p)->x1 = (_x0) + (_w), (p)->y1 = (_y0), \
    (p)->x2 = (_x0), (p)->y2 = (_y0) + (_h), \
    (p)->x3 = (_x0) + (_w), (p)->y3 = (_y0) + (_h)

#define setUVWH(p, _u0, _v0, _w, _h) \
    (p)->u0 = (_u0), (p)->v0 = (_v0), \
    (p)->u1 = (_u0) + (_w), (p)->v1 = (_v0), \
    (p)->u2 = (_u0), (p)->v2 = (_v0) + (_h), \
    (p)->u3 = (_u0) + (_w), (p)->v3 = (_v0) + (_h)

typedef struct {
    TILE tile1[2];
    TILE tile0[2];
    POLY_FT4 bg0[2];
    POLY_FT4 bg1[2];
    SPRT dir[2];
    SPRT btnA[2];
    SPRT btnB[2];
    SPRT btnC[2];
    SPRT frame[2];
    DR_TPAGE tpage[2];
    s32 dirCnt;
    s32 btnCnt;
    POLY_FT4 bar[2];
    u16 *replayPtr;
    u8 pad_214[4];
    TILE tile3[2];
    TILE tile2[2];
} TutorialWork;

typedef struct {
    u8 data[32];
} PieceSeq;

extern char D_8006F5C0[];
extern char D_8006F5D0[];
extern char D_8006F5E0[];
extern char D_8006F5EC[];
extern char D_8006F6A4[];
extern PieceSeq D_80073EC0;
extern PieceSeq D_80073F00;
extern char **D_8007A4B0;
extern char **D_8007A4B4;
extern char **D_8007A4B8;
extern char **D_8007A4BC;
extern char **D_8007A4C0;
extern char **D_8007A4CC;
extern char **D_8007A4D8;
extern char **D_8007A4DC;
extern char **D_8007A4E0;
extern char **D_8007A4E4;
extern char **D_8007A4E8;
extern char **D_8007A4F4;
extern u8 *D_80179768;
extern u16 D_801C42C8[2];

void func_800100C4(void);
void func_8001026C(PlayerState *p);
void func_800107CC(PlayerState *p);
void func_800155B4(void);
void func_8001A0FC(void);
void func_8001A320(PlayerState *p);
void func_8001E7E4(void);
void func_80031558(void);
void func_80033DA4(void);
void func_800396E4(void);
void func_80039728(u8 type, u8 arg, s16 timer);
void func_8003F8F0(void *buf, s32 arg1);
void func_8004AD28(s32 x, s32 y, char *str, s32 color);
void func_8004EF04(void);
void func_8004FD6C(void);
void func_8004FEA0(void);
void func_8004FF24(void *buf, s32 x, s32 y, s32 clut);
void func_8005018C(u8 *ot, void *prim);
u16 func_80051DCC(s32 arg0);
u16 func_80051E10(s32 arg0);
void func_80055EEC(void *dst, s32 val, s32 size);
void func_80057ABC(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7, s32 a8, s32 a9);
void func_80057DE4(s32 arg0);
void func_800581A4(char *str);
void func_80058984(TILE *p);
void func_80058A40(DR_TPAGE *p, s32 dfe, s32 dtd, s32 tpage);
void func_80060D2C(s32 x, s32 y);

static inline void draw_text(char **t) {
    s32 i;
    for (i = 0; t[i] != NULL; i++) {
        if (D_801C0068.region == 0) {
            func_800581A4(t[i]);
        } else {
            func_8004AD28(0x82, 0x78 + i * 10, t[i], 8);
        }
    }
    if (D_801C0068.region == 0) {
        func_80057DE4(-1);
    }
}

s32 func_80036304(void) {
    TutorialWork *w = (TutorialWork *)0x801C9000;
    PlayerState *p;
    s32 i;
    s32 j;

    switch (D_801711D4->state[2]) {
    case 0:
        D_801711D4->state[2]++;
        func_80031558();
        func_8004FD6C();
        func_8001A0FC();
        func_800100C4();
        func_8004EF04();
        func_800396E4();
        func_80039728(1, 0, 30);
        func_80057ABC(0x70, 0x78, 0x100, 0xC8, 0x2C0, 0, 0x300, 0x100, 0, 0x200);
        func_8003F4F4((void *)0x801C9000, D_8006F5C0);
        func_8003F8F0((void *)0x801C9000, 0);
        func_8003F4F4((void *)0x801C9000, D_8006F5D0);
        func_8004FF24((void *)0x801C9000, 0x340, 0x100, 0x7C34);
        func_80055EEC((void *)0x80200000, 0, 0x2000);
        while (func_8003F4F4((void *)0x80201000, D_8006F5E0) < 0) {
        }
        break;
    case 1:
        D_801711D4->state[3] = 0;
        D_801711D4->unk_5C = 2000;
        D_801711D4->unk_5E = 0;
        D_801711D4->unk_60 = 0;
        D_801711D4->state[2]++;
        func_80059000(1);
        w->dirCnt = 0;
        w->btnCnt = 0;
        D_801C2128[0] = 0;
        D_80176938[0].unk_9A = 2;

        func_80058984(&w->tile0[0]);
        setRGB0(&w->tile0[0], 0, 0, 0);
        setXY0(&w->tile0[0], 0x9C, 0x23);
        setWH(&w->tile0[0], 0x78, 0x4A);
        w->tile0[1] = w->tile0[0];

        func_80058984(&w->tile1[0]);
        setRGB0(&w->tile1[0], 0xF0, 0xF0, 0xF0);
        setXY0(&w->tile1[0], 0x9B, 0x21);
        setWH(&w->tile1[0], 0x7A, 0x4E);
        w->tile1[1] = w->tile1[0];

        func_80058984(&w->tile2[0]);
        setRGB0(&w->tile2[0], 0, 0, 0);
        setXY0(&w->tile2[0], 0x76, 0x74);
        setWH(&w->tile2[0], 0xC4, 0x58);
        w->tile2[1] = w->tile2[0];

        func_80058984(&w->tile3[0]);
        setRGB0(&w->tile3[0], 0xF0, 0xF0, 0xF0);
        setXY0(&w->tile3[0], 0x74, 0x72);
        setWH(&w->tile3[0], 0xC8, 0x5C);
        w->tile3[1] = w->tile3[0];

        func_800588D0(&w->bg0[0]);
        func_8005881C(&w->bg0[0], 0);
        w->bg0[0].tpage = 0xBD;
        w->bg0[0].clut = 0x7C34;
        setRGB0(&w->bg0[0], 0x80, 0x80, 0x80);
        setXYWH(&w->bg0[0], 0, 0, 0x100, 0xEF);
        setUVWH(&w->bg0[0], 0, 0, 0xFF, 0xEF);
        w->bg0[1] = w->bg0[0];

        func_800588D0(&w->bg1[0]);
        func_8005881C(&w->bg1[0], 0);
        w->bg1[0].tpage = 0xBF;
        w->bg1[0].clut = 0x7C34;
        setRGB0(&w->bg1[0], 0x80, 0x80, 0x80);
        setXYWH(&w->bg1[0], 0x100, 0, 0x40, 0xEF);
        setUVWH(&w->bg1[0], 0, 0, 0x3F, 0xEF);
        w->bg1[1] = w->bg1[0];

        func_80058934(&w->frame[0]);
        func_8005881C(&w->frame[0], 0);
        w->frame[0].clut = 0x7C54;
        setRGB0(&w->frame[0], 0x80, 0x80, 0x80);
        setXY0(&w->frame[0], 0xA8, 0x2B);
        setUV0(&w->frame[0], 0, 0x90);
        setWH(&w->frame[0], 0x60, 0x10);
        w->frame[1] = w->frame[0];

        func_80058934(&w->dir[0]);
        func_8005881C(&w->dir[0], 0);
        setXY0(&w->dir[0], 0xA0, 0x46);
        w->dir[0].clut = 0x7C54;
        setRGB0(&w->dir[0], 0x80, 0x80, 0x80);
        setUV0(&w->dir[0], 0xBE, 0x80);
        setWH(&w->dir[0], 0x26, 0x20);
        w->dir[1] = w->dir[0];

        func_80058934(&w->btnA[0]);
        func_8005881C(&w->btnA[0], 0);
        setXY0(&w->btnA[0], 0xC8, 0x53);
        w->btnA[0].clut = 0x7C54;
        setRGB0(&w->btnA[0], 0x80, 0x80, 0x80);
        setUV0(&w->btnA[0], 0x8C, 0x80);
        setWH(&w->btnA[0], 0x14, 0x10);
        w->btnA[1] = w->btnA[0];
        w->btnB[0] = w->btnA[1];
        w->btnB[1] = w->btnB[0];
        w->btnC[0] = w->btnB[1];
        w->btnC[1] = w->btnC[0];
        setXY0(&w->btnB[0], 0xDC, 0x4F);
        setXY0(&w->btnB[1], 0xDC, 0x4F);
        setXY0(&w->btnC[0], 0xF0, 0x52);
        setXY0(&w->btnC[1], 0xF0, 0x52);

        func_80058A40(&w->tpage[0], 1, 0, 0xB8);
        w->tpage[1] = w->tpage[0];

        func_80060D2C(0xA0, 0x78);
        func_8001E7E4();
        p = &D_80176938[0];
        D_801C005C |= 0x100;
        D_801C005C &= ~0x2000;
        D_801C005C &= ~0x20;
        D_801C005C &= ~1;
        D_801C005C |= 0x4000;
        p->unk_24 = 4;
        p->flags &= ~0x10;
        p->flags |= 1;
        func_8001A320(p);

        for (i = 0; i < 22; i++) {
            for (j = 0; j < 12; j++) {
                if (i == 0 || j == 0 || j == 11) {
                    p->field[i][j] = 1;
                } else {
                    p->field[i][j] = 0;
                }
            }
        }
        w->replayPtr = (u16 *)0x80201000;
        *(PieceSeq *)0x80200000 = D_80073EC0;
        func_8003F4F4(&D_80176938[0].field, D_8006F5EC);
        p->unk_9A = *(u8 *)0x80200000;
    case 2:
        if (D_801711D4->unk_5C == 0) {
            D_801711D4->unk_5C = 60;
            D_801711D4->state[2]++;
            func_800396E4();
            func_80039728(0, 0, 60);
        }
        if (!(D_801C1208 & 1) && D_80176938[0].unk_25 < 110) {
            u16 pad = *w->replayPtr++ & 0xFF9D;
            D_801C2128[0] = pad;
            D_801C2120[0] = pad & ~D_801C2128[4];
            D_801C42C8[0] = D_801C2128[4] ^ pad;
            D_801711D4->unk_60++;
        } else {
            D_801C2128[0] = D_801C2128[4];
        }
        D_801C1208 = D_801C005C;
        p = &D_80176938[0];
        func_800107CC(p);
        func_8004FEA0();
        func_800155B4();
        func_80033DA4();
        func_8005018C(D_80179768 + 0x280, &w->tile0[D_80179770]);
        func_8005018C(D_80179768 + 0x280, &w->tile1[D_80179770]);
        func_8005018C(D_80179768 + 0x280, &w->bg0[D_80179770]);
        func_8005018C(D_80179768 + 0x280, &w->bg1[D_80179770]);
        switch (D_801711D4->state[3]) {
        case 0:
            if (D_801C2128[0] & 0xA000) {
                D_801711D4->unk_62 = 90;
                D_801711D4->state[3]++;
                D_801C005C |= 1;
                D_80176938[0].flags |= 8;
            }
            break;
        case 1:
            draw_text(D_801C0068.region == 0 ? D_8007A4B0 : D_8007A4D8);
            if (--D_801711D4->unk_62 == 0) {
                D_801C005C &= ~1;
                D_80176938[0].flags &= ~8;
            }
            if (D_801C2128[0] & 0x80) {
                D_801711D4->unk_62 = 90;
                D_801711D4->state[3]++;
                D_801C005C |= 1;
                D_80176938[0].flags |= 8;
            }
            break;
        case 2:
            draw_text(D_801C0068.region == 0 ? D_8007A4B4 : D_8007A4DC);
            if (--D_801711D4->unk_62 == 0) {
                D_801C005C &= ~1;
                D_80176938[0].flags &= ~8;
            }
            if (D_801C2128[0] & 0x4000) {
                D_801711D4->unk_62 = 90;
                D_801711D4->state[3]++;
                D_801C005C |= 1;
                D_80176938[0].flags |= 8;
            }
            break;
        case 3:
            draw_text(D_801C0068.region == 0 ? D_8007A4B8 : D_8007A4E0);
            if (--D_801711D4->unk_62 == 0) {
                D_801C005C &= ~1;
                D_80176938[0].flags &= ~8;
            }
            if (p->unk_25 == 30) {
                D_801711D4->unk_62 = 90;
                D_801711D4->state[3]++;
                D_801C005C |= 1;
                D_80176938[0].flags |= 8;
            }
            break;
        case 4:
            p->unk_6C = 1;
            draw_text(D_801C0068.region == 0 ? D_8007A4BC : D_8007A4E4);
            if (D_801711D4->unk_62 == 0) {
                D_801711D4->state[3]++;
                D_801C005C &= ~1;
                D_80176938[0].flags &= ~8;
                p->unk_6C = 0;
            } else {
                D_801711D4->unk_62--;
            }
            break;
        case 5:
            draw_text(D_801C0068.region == 0 ? D_8007A4C0 : D_8007A4E8);
            if (p->unk_25 == 113) {
                D_801711D4->unk_62 = 30;
                D_801711D4->state[3]++;
                D_801C005C |= 1;
                D_80176938[0].flags |= 8;
            }
            break;
        case 6:
            draw_text(D_801C0068.region == 0 ? D_8007A4C0 : D_8007A4E8);
            if (--D_801711D4->unk_62 == 0) {
                D_801711D4->unk_62 = 20;
                D_801711D4->state[3]++;
                func_800396E4();
                func_80039728(0, 0, 20);
            }
            break;
        case 7:
            if (--D_801711D4->unk_62 == 0) {
                D_801711D4->state[2]++;
                func_80059000(0);
            }
            break;
        }
        break;
    case 3:
        D_801711D4->state[3] = 0;
        D_801711D4->state[2]++;
        p = &D_80176938[0];
        for (i = 0; i < 22; i++) {
            for (j = 0; j < 12; j++) {
                if (i == 0 || j == 0 || j == 11) {
                    p->field[i][j] = 1;
                } else {
                    p->field[i][j] = 0;
                }
            }
        }
        func_8001026C(p);
        p->unk_24 = 4;
        p->unk_25 = 0;
        p->unk_26 = 0;
        p->unk_27 = 0;
        p->unk_62 = 40;

        func_800588D0(&w->bar[0]);
        func_8005881C(&w->bar[0], 0);
        w->bar[0].tpage = func_80051DCC(0);
        w->bar[0].clut = func_80051E10(0);
        setRGB0(&w->bar[0], 0x80, 0x80, 0x80);
        setXYWH(&w->bar[0], 0x7E, 0x79, 0xB4, 7);
        setUVWH(&w->bar[0], 0x20, 0xCF, 0xB4, 7);
        w->bar[1] = w->bar[0];

        D_801C005C &= ~1;
        p->flags &= ~8;
        p->flags |= 1;
        w->replayPtr = (u16 *)0x80201000;
        while (func_8003F4F4((void *)0x80201000, D_8006F6A4) < 0) {
        }
        *(PieceSeq *)0x80200000 = D_80073F00;
        p->unk_9A = ((PieceSeq *)0x80200000)->data[0];
        func_800396E4();
        func_80039728(1, 0, 20);
        func_80059000(1);
        break;
    case 4:
        if (!(D_801C1208 & 1) && D_80176938[0].unk_25 < 110) {
            u16 pad = *w->replayPtr++ & 0xFF9D;
            D_801C2128[0] = pad;
            D_801C2120[0] = pad & ~D_801C2128[4];
            D_801C42C8[0] = D_801C2128[4] ^ pad;
            D_801711D4->unk_60++;
        } else {
            D_801C2128[0] = D_801C2128[4];
        }
        func_8005018C(D_80179768 + 0x280, &w->bar[D_80179770]);
        D_801C1208 = D_801C005C;
        p = &D_80176938[0];
        func_800107CC(p);
        func_8004FEA0();
        func_800155B4();
        func_80033DA4();
        func_8005018C(D_80179768 + 0x280, &w->tile0[D_80179770]);
        func_8005018C(D_80179768 + 0x280, &w->tile1[D_80179770]);
        func_8005018C(D_80179768 + 0x280, &w->bg0[D_80179770]);
        func_8005018C(D_80179768 + 0x280, &w->bg1[D_80179770]);
        switch (D_801711D4->state[3]) {
        case 0:
            if (p->unk_76 >= 2) {
                D_801711D4->unk_62 = 90;
                D_801711D4->state[3] = 1;
                D_801C005C |= 1;
                D_80176938[0].flags |= 8;
            }
            break;
        case 1:
            draw_text(D_801C0068.region == 0 ? D_8007A4CC : D_8007A4F4);
            if (--D_801711D4->unk_62 == 0) {
                D_801C005C &= ~1;
                D_80176938[0].flags &= ~8;
            }
            if (p->unk_76 >= 4) {
                D_801711D4->unk_62 = 60;
                D_801711D4->state[3]++;
                D_801C005C |= 1;
                D_80176938[0].flags |= 8;
                func_800396E4();
                func_80039728(0, 0, 60);
            }
            break;
        case 2:
            if (--D_801711D4->unk_62 == 0) {
                D_801711D4->state[2] = 0;
                D_801711D4->unk_5E = 0;
                D_801711D4->unk_5C = 0;
                D_801711D4->state[1]++;
                func_80059000(0);
            }
            break;
        }
        break;
    }
}
