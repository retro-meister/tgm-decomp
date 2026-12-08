#include "../build/match/func_80034508/game.h"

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
    TILE frame[2];
    TILE back[2];
    POLY_FT4 bgL[2];
    POLY_FT4 bgR[2];
    SPRT dir[2];
    SPRT btnA[2];
    SPRT btnB[2];
    SPRT btnC[2];
    SPRT pad[2];
    DR_TPAGE tpage[2];
    s32 dirCnt;
    s32 btnCnt;
    u16 *demo;
    u8 pad_1C4[4];
    TILE boxB[2];
    TILE boxA[2];
} DemoWork;

typedef struct {
    u8 data[32];
} DemoHeader;

extern DemoHeader D_80200000;
extern DemoHeader D_80073EC0;
extern DemoHeader D_80073EE0;
extern DemoHeader D_80073F20;
extern u8 *D_80179768;
extern u16 D_801C42C8[2];
extern char **D_8007A4B0[];
extern char **D_8007A4D8[];
extern char D_8006F5C0[];
extern char D_8006F5D0[];
extern char D_8006F5E0[];
extern char D_8006F5EC[];
extern char D_8006F5F8[];
extern char D_8006F604[];
extern char D_8006F610[];
extern char D_8006F61C[];

void func_800100C4(void);
void func_800107CC(PlayerState *p);
void func_8001026C(PlayerState *p);
void func_800155B4(void);
void func_8001A0FC(void);
void func_8001A320(PlayerState *p);
void func_8001E7E4(void);
void func_80031558(void);
void func_80033DA4(void);
void func_800396E4(void);
s32 func_80039728(u8 type, u8 arg, s16 timer);
void func_8003F8F0(u32 *addr, s32 id);
void func_8004AD28(s32 x, s32 y, char *str, s32 color);
void func_8004EF04(void);
void func_8004FD6C(void);
void func_8004FEA0(void);
void func_8004FF24(void *addr, s32 x, s32 y, s32 clut);
void func_8005018C(u8 *ot, void *prim);
void func_80055EEC(void *dst, s32 c, s32 n);
void func_80057ABC(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7, s32 a8, s32 a9);
void func_80057DE4(s32 arg0);
void func_800581A4(char *str);
void func_80058984(TILE *p);
void func_80058A40(DR_TPAGE *p, s32 dfe, s32 dtd, s32 tpage);
void func_80060D2C(s32 x, s32 y);

static inline void demo_text(s32 index) {
    char **lines;
    s32 i;

    if (D_801C0068.region == 0) {
        lines = D_8007A4B0[index];
    } else {
        lines = D_8007A4D8[index];
    }
    for (i = 0; lines[i] != NULL; i++) {
        if (D_801C0068.region == 0) {
            func_800581A4(lines[i]);
        } else {
            func_8004AD28(0x82, 0x78 + i * 10, lines[i], 8);
        }
    }
    if (D_801C0068.region == 0) {
        func_80057DE4(-1);
    }
}

#define DEMO_FRAME()                                                    \
    if (!(D_801C1208 & 1) && D_80176938[0].unk_25 < 110) {              \
        pad = *w->demo++ & 0xFF9D;                                      \
        D_801C2128[0] = pad;                                            \
        D_801C2120[0] = pad & ~D_801C2128[4];                           \
        D_801C42C8[0] = D_801C2128[4] ^ pad;                            \
        D_801711D4->unk_60++;                                           \
    } else {                                                            \
        D_801C2128[0] = D_801C2128[4];                                  \
    }                                                                   \
    p1 = &D_80176938[0];                                                \
    D_801C1208 = D_801C005C;                                            \
    func_800107CC(p1);                                                  \
    func_8004FEA0();                                                    \
    func_800155B4();                                                    \
    func_80033DA4();                                                    \
    func_8005018C(D_80179768 + 0x280, &w->back[D_80179770]);            \
    func_8005018C(D_80179768 + 0x280, &w->frame[D_80179770]);           \
    func_8005018C(D_80179768 + 0x280, &w->bgL[D_80179770]);             \
    func_8005018C(D_80179768 + 0x280, &w->bgR[D_80179770])

#define DEMO_TIMER()                                                    \
    if (--D_801711D4->unk_62 == 0) {                                    \
        D_801C005C &= ~1;                                               \
        D_80176938[0].flags &= ~8;                                      \
    }

#define DEMO_NEXT(t)                                                    \
    D_801711D4->unk_62 = (t);                                           \
    D_801711D4->state[3]++;                                             \
    D_801C005C |= 1;                                                    \
    D_80176938[0].flags |= 8

void func_80034508(void) {
    DemoWork *w = (DemoWork *)0x801C9000;
    PlayerState *p1;
    s32 i;
    s32 j;
    u16 pad;

    switch (D_801711D4->state[2]) {
    case 0:
        D_801711D4->state[2]++;
        func_80031558();
        D_801C005C &= ~0x10000;
        func_8004FD6C();
        func_8001A0FC();
        func_800100C4();
        func_8004EF04();
        func_800396E4();
        func_80039728(1, 0, 30);
        func_80057ABC(0x70, 0x78, 0x100, 0xC8, 0x2C0, 0, 0x300, 0x100, 0, 0x200);
        func_8003F4F4((void *)0x801C9000, D_8006F5C0);
        func_8003F8F0((u32 *)0x801C9000, 0);
        func_8003F4F4((void *)0x801C9000, D_8006F5D0);
        func_8004FF24((void *)0x801C9000, 0x340, 0x100, 0x7C34);
        func_80055EEC((void *)0x80200000, 0, 0x2000);
        for (;;) {
            if (func_8003F4F4((void *)0x80201000, D_8006F5E0) >= 0) {
                break;
            }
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
        func_80058984(&w->back[0]);
        w->back[0].x0 = 0x9C;
        w->back[0].y0 = 0x23;
        w->back[0].w = 0x78;
        setRGB0(&w->back[0], 0, 0, 0);
        w->back[0].h = 0x4A;
        w->back[1] = w->back[0];
        func_80058984(&w->frame[0]);
        w->frame[0].x0 = 0x9B;
        w->frame[0].y0 = 0x21;
        w->frame[0].w = 0x7A;
        setRGB0(&w->frame[0], 0xF0, 0xF0, 0xF0);
        w->frame[0].h = 0x4E;
        w->frame[1] = w->frame[0];
        func_80058984(&w->boxA[0]);
        w->boxA[0].x0 = 0x76;
        w->boxA[0].w = 0xC4;
        setRGB0(&w->boxA[0], 0, 0, 0);
        w->boxA[0].y0 = 0x74;
        w->boxA[0].h = 0x58;
        w->boxA[1] = w->boxA[0];
        func_80058984(&w->boxB[0]);
        w->boxB[0].y0 = 0x72;
        w->boxB[0].w = 0xC8;
        setRGB0(&w->boxB[0], 0xF0, 0xF0, 0xF0);
        w->boxB[0].x0 = 0x74;
        w->boxB[0].h = 0x5C;
        w->boxB[1] = w->boxB[0];
        func_800588D0(&w->bgL[0]);
        func_8005881C(&w->bgL[0], 0);
        w->bgL[0].tpage = 0xBD;
        w->bgL[0].clut = 0x7C34;
        setRGB0(&w->bgL[0], 0x80, 0x80, 0x80);
        setXY4(&w->bgL[0], 0, 0, 0x100, 0, 0, 0xEF, 0x100, 0xEF);
        setUV4(&w->bgL[0], 0, 0, 0xFF, 0, 0, 0xEF, 0xFF, 0xEF);
        w->bgL[1] = w->bgL[0];
        func_800588D0(&w->bgR[0]);
        func_8005881C(&w->bgR[0], 0);
        w->bgR[0].tpage = 0xBF;
        w->bgR[0].clut = 0x7C34;
        setRGB0(&w->bgR[0], 0x80, 0x80, 0x80);
        setXY4(&w->bgR[0], 0x100, 0, 0x140, 0, 0x100, 0xEF, 0x140, 0xEF);
        setUV4(&w->bgR[0], 0, 0, 0x3F, 0, 0, 0xEF, 0x3F, 0xEF);
        w->bgR[1] = w->bgR[0];
        func_80058934(&w->pad[0]);
        func_8005881C(&w->pad[0], 0);
        w->pad[0].x0 = 0xA8;
        w->pad[0].y0 = 0x2B;
        w->pad[0].v0 = 0x90;
        w->pad[0].clut = 0x7C54;
        setRGB0(&w->pad[0], 0x80, 0x80, 0x80);
        w->pad[0].u0 = 0;
        w->pad[0].w = 0x60;
        w->pad[0].h = 0x10;
        w->pad[1] = w->pad[0];
        func_80058934(&w->dir[0]);
        func_8005881C(&w->dir[0], 0);
        w->dir[0].x0 = 0xA0;
        w->dir[0].y0 = 0x46;
        w->dir[0].u0 = 0xBE;
        w->dir[0].w = 0x26;
        w->dir[0].clut = 0x7C54;
        setRGB0(&w->dir[0], 0x80, 0x80, 0x80);
        w->dir[0].v0 = 0x80;
        w->dir[0].h = 0x20;
        w->dir[1] = w->dir[0];
        func_80058934(&w->btnA[0]);
        func_8005881C(&w->btnA[0], 0);
        w->btnA[0].x0 = 0xC8;
        w->btnA[0].y0 = 0x53;
        w->btnA[0].u0 = 0x8C;
        w->btnA[0].w = 0x14;
        w->btnA[0].clut = 0x7C54;
        setRGB0(&w->btnA[0], 0x80, 0x80, 0x80);
        w->btnA[0].v0 = 0x80;
        w->btnA[0].h = 0x10;
        w->btnC[1] = w->btnC[0] = w->btnB[1] = w->btnB[0] = w->btnA[1] = w->btnA[0];
        w->btnB[0].x0 = w->btnB[1].x0 = 0xDC;
        w->btnB[0].y0 = w->btnB[1].y0 = 0x4F;
        w->btnC[0].x0 = w->btnC[1].x0 = 0xF0;
        w->btnC[0].y0 = w->btnC[1].y0 = 0x52;
        func_80058A40(&w->tpage[0], 1, 0, 0xB8);
        w->tpage[1] = w->tpage[0];
        func_80060D2C(0xA0, 0x78);
        func_8001E7E4();
        p1 = &D_80176938[0];
        D_801C005C |= 0x100;
        D_801C005C &= ~0x2000;
        D_801C005C &= ~0x20;
        D_801C005C &= ~1;
        D_801C005C |= 0x4000;
        p1->unk_24 = 4;
        p1->flags &= ~0x10;
        p1->flags |= 1;
        func_8001A320(p1);
        for (i = 0; i < 22; i++) {
            for (j = 0; j < 12; j++) {
                if (i == 0 || j == 0 || j == 11) {
                    p1->field[i][j] = 1;
                } else {
                    p1->field[i][j] = 0;
                }
            }
        }
        w->demo = (u16 *)0x80201000;
        D_80200000 = D_80073EC0;
        func_8003F4F4(p1->field, D_8006F5EC);
        p1->unk_9A = D_80200000.data[0];
    case 2:
        DEMO_FRAME();
        switch (D_801711D4->state[3]) {
        case 0:
            if (D_801C2128[0] & 0xA000) {
                DEMO_NEXT(90);
            }
            break;
        case 1:
            demo_text(0);
            DEMO_TIMER();
            if (D_801C2128[0] & 0x80) {
                DEMO_NEXT(90);
            }
            break;
        case 2:
            demo_text(1);
            DEMO_TIMER();
            if (D_801C2128[0] & 0x4000) {
                DEMO_NEXT(90);
            }
            break;
        case 3:
            demo_text(2);
            DEMO_TIMER();
            if (p1->unk_25 == 30) {
                DEMO_NEXT(90);
            }
            break;
        case 4:
            p1->unk_6C = 1;
            demo_text(3);
            if (D_801711D4->unk_62 == 0) {
                D_801711D4->state[3]++;
                D_801C005C &= ~1;
                D_80176938[0].flags &= ~8;
                p1->unk_6C = 0;
            } else {
                D_801711D4->unk_62--;
            }
            break;
        case 5:
            demo_text(4);
            if (p1->unk_25 == 0x71) {
                DEMO_NEXT(30);
            }
            break;
        case 6:
            demo_text(4);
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
        p1 = &D_80176938[0];
        D_801711D4->state[3] = 0;
        D_801711D4->state[2]++;
        for (i = 0; i < 22; i++) {
            for (j = 0; j < 12; j++) {
                if (i == 0 || j == 0 || j == 11) {
                    p1->field[i][j] = 1;
                } else {
                    p1->field[i][j] = 0;
                }
            }
        }
        func_8001026C(p1);
        p1->unk_24 = 4;
        p1->unk_25 = 0;
        p1->unk_26 = 0;
        p1->unk_27 = 0;
        p1->unk_62 = 70;
        D_801C005C &= ~1;
        p1->flags &= ~8;
        p1->flags |= 1;
        w->demo = (u16 *)0x80201000;
        for (;;) {
            if (func_8003F4F4((void *)0x80201000, D_8006F5F8) >= 0) {
                break;
            }
        }
        D_80200000 = D_80073EE0;
        func_8003F4F4(p1->field, D_8006F604);
        p1->unk_9A = D_80200000.data[0];
        func_800396E4();
        func_80039728(1, 0, 20);
        func_80059000(1);
        break;
    case 4:
        DEMO_FRAME();
        switch (D_801711D4->state[3]) {
        case 0:
            demo_text(5);
            if ((s16)p1->unk_9E >= 2) {
                DEMO_NEXT(90);
            }
            break;
        case 1:
            demo_text(6);
            DEMO_TIMER();
            if ((u16)p1->unk_76 >= 3) {
                DEMO_NEXT(20);
                func_800396E4();
                func_80039728(0, 0, 20);
            }
            break;
        case 2:
            if (--D_801711D4->unk_62 == 0) {
                D_801711D4->state[2]++;
                func_80059000(0);
            }
            break;
        }
        break;
    case 5:
        p1 = &D_80176938[0];
        D_801711D4->state[3] = 0;
        D_801711D4->state[2]++;
        for (i = 0; i < 22; i++) {
            for (j = 0; j < 12; j++) {
                if (i == 0 || j == 0 || j == 11) {
                    p1->field[i][j] = 1;
                } else {
                    p1->field[i][j] = 0;
                }
            }
        }
        func_8001026C(p1);
        p1->unk_24 = 4;
        p1->unk_25 = 0;
        p1->unk_26 = 0;
        p1->unk_27 = 0;
        D_801C005C &= ~1;
        p1->flags &= ~8;
        p1->flags |= 1;
        w->demo = (u16 *)0x80201000;
        for (;;) {
            if (func_8003F4F4((void *)0x80201000, D_8006F610) >= 0) {
                break;
            }
        }
        D_80200000 = D_80073F20;
        func_8003F4F4(p1->field, D_8006F61C);
        p1->unk_9A = D_80200000.data[0];
        p1->unk_62 = 140;
        func_800396E4();
        func_80039728(1, 0, 20);
        func_80059000(1);
        break;
    case 6:
        DEMO_FRAME();
        switch (D_801711D4->state[3]) {
        case 0:
            D_801711D4->state[3]++;
            break;
        case 1:
            D_801711D4->state[3] = 10;
            D_801711D4->unk_62 = 120;
            D_801C005C |= 1;
            D_80176938[0].flags |= 8;
            break;
        case 10:
            demo_text(8);
            DEMO_TIMER();
            if ((u16)p1->unk_76 >= 4) {
                D_801711D4->state[3]++;
            }
            break;
        case 11:
            demo_text(8);
            if (D_801C2128[0] & 0x8000) {
                DEMO_NEXT(90);
            }
            break;
        case 12:
            demo_text(9);
            DEMO_TIMER();
            if ((u16)p1->unk_76 >= 5) {
                DEMO_NEXT(60);
                func_800396E4();
                func_80039728(0, 0, 60);
            }
            break;
        case 13:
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
