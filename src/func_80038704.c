#include "game.h"

#define setRGB0(p, _r0, _g0, _b0) \
    (p)->r0 = (_r0), (p)->g0 = (_g0), (p)->b0 = (_b0)
#define setXY4(p, _x0, _y0, _x1, _y1, _x2, _y2, _x3, _y3) \
    (p)->x0 = (_x0), (p)->y0 = (_y0), \
    (p)->x1 = (_x1), (p)->y1 = (_y1), \
    (p)->x2 = (_x2), (p)->y2 = (_y2), \
    (p)->x3 = (_x3), (p)->y3 = (_y3)
#define setUV4(p, _u0, _v0, _u1, _v1, _u2, _v2, _u3, _v3) \
    (p)->u0 = (_u0), (p)->v0 = (_v0), \
    (p)->u1 = (_u1), (p)->v1 = (_v1), \
    (p)->u2 = (_u2), (p)->v2 = (_v2), \
    (p)->u3 = (_u3), (p)->v3 = (_v3)

typedef struct {
    TILE tile[2];
    TILE tile2[2];
    POLY_FT4 bg[2];
    POLY_FT4 bg2[2];
    SPRT dir[2];
    SPRT btnA[2];
    SPRT btnB[2];
    SPRT btnC[2];
    SPRT frame[2];
    DR_TPAGE tpage[2];
    u32 unk_1B8;
    u32 unk_1BC;
    u16 *replay;
} DemoWork;

typedef struct {
    u8 data[0x208];
} DemoData;

extern u8 *D_80179768;
extern char D_8006F5C0[];
extern char D_8006F5D0[];
extern char D_8006F6F8[];
extern char D_8006F738[];
extern char D_8006F718[];
extern char D_8006F728[];
extern char D_8006F744[];
extern DemoData D_80073F40;
extern u16 D_801C42C8[2];

void func_80031558(void);
void func_8004FD6C(void);
void func_8001A0FC(void);
void func_800100C4(void);
void func_8004EF04(void);
void func_800396E4(void);
s32 func_80039728(u8 type, u8 arg, s16 timer);
s32 func_80057ABC(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7, s32 a8, s32 a9);
void func_8003F8F0(u32 *addr, s32 id);
void func_8004FF24(void *buf, s16 a, s16 b, s16 c);
void func_80055EEC(void *dst, s32 val, s32 len);
void func_80058984(TILE *p);
void func_80058A40(DR_TPAGE *p, s32 dfe, s32 dtd, s32 tpage);
void func_80060D2C(s32 x, s32 y);
void func_8001E7E4(void);
void func_8001A320(PlayerState *p);
void func_800107CC(PlayerState *p);
void func_8004FEA0(void);
void func_800155B4(void);
void func_80033DA4(void);
void func_80046524(s16 x, s16 y, u8 *str, u8 color);
void func_8005018C(u8 *ot, void *prim);

void func_80038704(void) {
    DemoWork *w = (DemoWork *)0x801C9000;
    PlayerState *p = D_80176938;
    s32 i;
    s32 j;
    s32 clut;
    s32 col;
    s32 h;
    u16 key;

    switch (D_801711D4->state[2]) {
    case 0:
        D_801711D4->state[2] = 1;
        func_80031558();
        func_8004FD6C();
        func_8001A0FC();
        D_801711D4->unk_68 = D_80179474;
        D_80179474 = 0x1B60;
        func_800100C4();
        func_8004EF04();
        func_800396E4();
        func_80039728(1, 0, 30);
        func_80057ABC(0x70, 0x78, 0x100, 0xC8, 0x2C0, 0, 0x300, 0x100, 0, 0x200);
        func_8003F4F4((void *)0x801C9000, D_8006F5C0);
        func_8003F8F0((u32 *)0x801C9000, 0);
        func_8003F4F4((void *)0x801C9000, D_8006F5D0);
        func_8004FF24((void *)0x801C9000, 0x340, 0x100, 0x7C34);
        func_80055EEC((void *)0x80200000, 0, 0xA000);
        break;
    case 1:
        D_801711D4->state[2] = 2;
        D_801711D4->state[3] = 0;
        D_801711D4->unk_5C = 0;
        D_801711D4->unk_5E = 0;
        D_801711D4->unk_60 = 0;
        func_80059000(1);
        w->unk_1B8 = 0;
        w->unk_1BC = 0;
        D_801C2128[0] = 0;
        func_80058984(&w->tile2[0]);
        w->tile2[0].x0 = 0x9C;
        w->tile2[0].y0 = 0x23;
        w->tile2[0].w = 0x78;
        setRGB0(&w->tile2[0], 0, 0, 0);
        w->tile2[0].h = 0x4A;
        w->tile2[1] = w->tile2[0];
        func_80058984(&w->tile[0]);
        w->tile[0].r0 = 0xF0;
        w->tile[0].g0 = 0xF0;
        w->tile[0].b0 = 0xF0;
        w->tile[0].x0 = 0x9B;
        w->tile[0].y0 = 0x21;
        w->tile[0].w = 0x7A;
        w->tile[0].h = 0x4E;
        w->tile[1] = w->tile[0];
        func_800588D0(&w->bg[0]);
        func_8005881C(&w->bg[0], 0);
        w->bg[0].tpage = 0xBD;
        w->bg[0].clut = 0x7C34;
        setRGB0(&w->bg[0], 0x80, 0x80, 0x80);
        setXY4(&w->bg[0], 0, 0, 0x100, 0, 0, 0xEF, 0x100, 0xEF);
        setUV4(&w->bg[0], 0, 0, 0xFF, 0, 0, 0xEF, 0xFF, 0xEF);
        w->bg[1] = w->bg[0];
        func_800588D0(&w->bg2[0]);
        func_8005881C(&w->bg2[0], 0);
        w->bg2[0].tpage = 0xBF;
        w->bg2[0].clut = 0x7C34;
        setRGB0(&w->bg2[0], 0x80, 0x80, 0x80);
        setXY4(&w->bg2[0], 0x100, 0, 0x140, 0, 0x100, 0xEF, 0x140, 0xEF);
        setUV4(&w->bg2[0], 0, 0, 0x3F, 0, 0, 0xEF, 0x3F, 0xEF);
        w->bg2[1] = w->bg2[0];
        func_80058934(&w->frame[0]);
        func_8005881C(&w->frame[0], 0);
        clut = 0x7C54;
        col = 0x80;
        h = 0x10;
        w->frame[0].clut = clut;
        setRGB0(&w->frame[0], col, col, col);
        w->frame[0].x0 = 0xA8;
        w->frame[0].y0 = 0x2B;
        w->frame[0].u0 = 0;
        w->frame[0].v0 = 0x90;
        w->frame[0].w = 0x60;
        w->frame[0].h = h;
        w->frame[1] = w->frame[0];
        func_80058934(&w->dir[0]);
        func_8005881C(&w->dir[0], 0);
        w->dir[0].x0 = 0xA0;
        w->dir[0].y0 = 0x46;
        w->dir[0].clut = clut;
        setRGB0(&w->dir[0], col, col, col);
        w->dir[0].u0 = 0xBE;
        w->dir[0].v0 = col;
        w->dir[0].w = 0x26;
        w->dir[0].h = 0x20;
        w->dir[1] = w->dir[0];
        func_80058934(&w->btnA[0]);
        func_8005881C(&w->btnA[0], 0);
        w->btnA[0].x0 = 0xC8;
        w->btnA[0].y0 = 0x53;
        w->btnA[0].clut = clut;
        setRGB0(&w->btnA[0], col, col, col);
        w->btnA[0].u0 = 0x8C;
        w->btnA[0].v0 = col;
        w->btnA[0].w = 0x14;
        w->btnA[0].h = h;
        w->btnC[1] = w->btnC[0] = w->btnB[1] = w->btnB[0] = w->btnA[1] = w->btnA[0];
        w->btnB[0].x0 = 0xDC;
        w->btnB[0].y0 = 0x4F;
        w->btnB[1].x0 = 0xDC;
        w->btnB[1].y0 = 0x4F;
        w->btnC[0].x0 = 0xF0;
        w->btnC[0].y0 = 0x52;
        w->btnC[1].x0 = 0xF0;
        w->btnC[1].y0 = 0x52;
        func_80058A40(&w->tpage[0], 1, 0, 0xB8);
        w->tpage[1] = w->tpage[0];
        func_80060D2C(0xA0, 0x78);
        func_8001E7E4();
        p->unk_24 = 4;
        D_801C005C |= 0x4100;
        D_801C005C &= ~0x2000;
        D_801C005C &= ~0x20;
        D_801C005C &= ~1;
        p->flags &= ~0x10;
        p->flags &= ~8;
        p->flags |= 1;
        func_8001A320(p);
        p->unk_62 = 500;
        p->unk_9C |= 0x400;
        for (i = 0; i < 22; i++) {
            for (j = 0; j < 12; j++) {
                if (i == 0 || j == 0 || j == 11) {
                    p->field[i][j] = 1;
                } else {
                    p->field[i][j] = 0;
                }
            }
        }
        w->replay = (u16 *)0x80201000;
        while (func_8003F4F4((void *)0x80201000, D_8006F738) < 0) {
        }
        *(DemoData *)0x80200000 = D_80073F40;
        func_8003F4F4(D_80176938[0].field, D_8006F6F8);
        p->unk_9A = *(u8 *)0x80200000;
        func_800396E4();
        func_80039728(1, 0, 60);
    case 2:
        D_801C1208 = D_801C005C |= 1;
        func_800107CC(p);
        func_8004FEA0();
        func_800155B4();
        func_80033DA4();
        func_80046524(0x7C, 0x86, D_8006F744, 8);
        func_80046524(0x88, 0x9A, D_8006F718, 8);
        func_80046524(0x88, 0xA9, D_8006F728, 8);
        func_8005018C(D_80179768 + 0x280, &w->tile2[D_80179770]);
        func_8005018C(D_80179768 + 0x280, &w->tile[D_80179770]);
        func_8005018C(D_80179768 + 0x280, &w->bg[D_80179770]);
        func_8005018C(D_80179768 + 0x280, &w->bg2[D_80179770]);
        if (D_801711D4->unk_5C > 0x50) {
            D_801711D4->state[2]++;
            D_801C005C &= ~1;
            D_801C2128[0] |= 0x80;
            D_801711D4->unk_5C = 0;
        } else {
            D_801711D4->unk_5C++;
        }
        break;
    case 3:
        if (++D_801711D4->unk_5C == 0x116C) {
            p->flags |= 8;
            D_801711D4->state[2] = 0;
            D_801711D4->unk_5E = 0;
            D_801711D4->unk_5C = 0;
            D_801C005C |= 1;
            D_801711D4->state[1]++;
            func_80059000(0);
            break;
        }
        if (D_801711D4->unk_5C == 0x1130) {
            func_800396E4();
            func_80039728(0, 0, 60);
        }
        if (p->unk_25 >= 0x6E) {
            p->flags |= 8;
            D_801C005C |= 1;
            D_801711D4->state[2] = 0;
            D_801711D4->unk_5E = 0;
            D_801711D4->unk_5C = 0;
            D_801711D4->state[1]++;
            func_80059000(0);
            break;
        }
        if (!(D_801C1208 & 1)) {
            key = *w->replay;
            w->replay++;
            D_801C2128[0] = key;
            D_801C2120[0] = key & ~D_801C2128[4];
            D_801C42C8[0] = D_801C2128[4] ^ key;
            D_801711D4->unk_60++;
        } else {
            D_801C2128[0] = D_801C2128[4];
        }
        D_801C1208 = D_801C005C;
        func_800107CC(p);
        func_8004FEA0();
        func_800155B4();
        func_80033DA4();
        func_8005018C(D_80179768 + 0x280, &w->tile2[D_80179770]);
        func_8005018C(D_80179768 + 0x280, &w->tile[D_80179770]);
        func_8005018C(D_80179768 + 0x280, &w->bg[D_80179770]);
        func_8005018C(D_80179768 + 0x280, &w->bg2[D_80179770]);
        func_80046524(0x7C, 0x86, D_8006F744, 8);
        func_80046524(0x88, 0x9A, D_8006F718, 8);
        func_80046524(0x88, 0xA9, D_8006F728, 8);
        break;
    }
}
