#include "game.h"

void func_800209C0(s32 arg0, s32 arg1);
void func_80020B34(void);
void func_80059000(s32 arg0);
typedef struct {
    SPRT logo[2];
    SPRT logo2[2];
    DR_TPAGE tpage[2];
    DR_TPAGE tpage2[2];
} LogoWork;
extern PlayerState D_80176EE0;
extern u8 *D_80179768;
extern u8 D_8012B580;
extern s32 D_801711D8;
s32 func_8001A374(PlayerState *p);
void func_8002EBA4(void);
void func_800396E4(void);
s32 func_80039728(u8, u8, s16);
void func_8003EDF4(s32);
s32 func_8003F4F4(void *dst, char *name);
void func_8003F8F0(u32 *, s32);
void func_8004AD28(s32, s32, char *, s32);
void func_8004F038(void);
void func_8004F724(s32 arg0);
void func_8004F808(void (*fn)(void));
void func_8005018C(u8 *ot, void *prim);
s32 func_80055F1C(void);
void func_8005881C(void *p, s32 abe);
void func_80058934(SPRT *p);
void func_80058A40(DR_TPAGE *p, s32 dfe, s32 dtd, s32 tpage);
void func_800403D0(s32 arg0);
s32 func_8004F8AC(void);
void func_8004FAE8(void);
void func_8004FA5C(s32 i);
void func_8004FB54(s32 i);
void func_800406E0(void);
void func_80040BBC(void *dst);
void func_800404B4(void);
extern char **D_8007A4B0[];
extern char **D_8007A4D8[];
void func_800581A4(char *str);
void func_80057DE4(s32 arg0);
typedef struct {
    u8 pad_00[0xE0];
    SPRT dir[2];
    SPRT btnA[2];
    SPRT btnB[2];
    SPRT btnC[2];
    SPRT frame[2];
    DR_TPAGE tpage[2];
    u8 dirCnt[3];
    u8 pad_1BB;
    u8 btnCnt[3];
} PadView;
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
extern u16 D_801C42C8[2];
void func_800100C4(void);
void func_800107CC(PlayerState *p);
void func_8001026C(PlayerState *p);
void func_800155B4(void);
void func_8001A0FC(void);
void func_8001A320(PlayerState *p);
void func_8001E7E4(void);
void func_80031558(void);
void func_8004EF04(void);
void func_8004FD6C(void);
void func_8004FEA0(void);
void func_8004FF24(void *, s32, s32, s32);
void func_80055EEC(void *dst, s32 c, s32 n);
s32 func_80057ABC(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
void func_80058984(TILE *p);
void func_80060D2C(s32 x, s32 y);
#define DEMO_FRAME()                                                    \
    if (!(D_801C1208 & 1) && D_80176938[0].unk_25 < 110) {              \
        pad = *w->demo & 0xFF9D;                                        \
        D_801C2128[0] = pad;                                            \
        D_801C2120[0] = pad & ~D_801C2128[4];                           \
        D_801C42C8[0] = D_801C2128[4] ^ pad;                            \
        w->demo++;                                                      \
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
#define setWH(p, _w, _h) \
    (p)->w = (_w), (p)->h = (_h)
#define setUV0(p, _u0, _v0) \
    (p)->u0 = (_u0), (p)->v0 = (_v0)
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
extern char **D_8007A4B4;
extern char **D_8007A4B8;
extern char **D_8007A4BC;
extern char **D_8007A4C0;
extern char **D_8007A4CC;
extern char **D_8007A4DC;
extern char **D_8007A4E0;
extern char **D_8007A4E4;
extern char **D_8007A4E8;
extern char **D_8007A4F4;
u16 func_80051DCC(s32 arg0);
u16 func_80051E10(s32 arg0);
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
} DemoWork_2;
typedef struct {
    u8 data[0x208];
} DemoData;
extern u8 D_801769F4[];
void func_80046524(s16 x, s16 y, u8 *str, u8 color);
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
} DemoWork_3;
void func_80044630(s32);
void func_80045294(void);
void func_800452C8(void);
s32 func_800453F8(void);
void func_8004626C(void);
typedef struct {
    char s[24];
} RomName;
typedef struct {
    RomName name;
    char nul;
} NameBuf;

s32 func_80033070(void);
void func_80033284(void);
void func_800334A4(void);
void func_80033630(void);
void func_800337DC(void);
s32 func_80034508(void);
s32 func_80036304(void);
void func_80037AAC(void);
void func_80038704(void);
s32 func_8003936C(void);
void func_80039548(void);

u16 D_80073DF8[] = { 0x4000, 0x4000, 0x4000, 0x4000, 0x4000, 0x4000, 0x4000, 0x4000, 8, 0x0010, 0x0080, 0xFFFF };

u16 D_80073E10[] = { 0x8000, 0x8000, 0x8000, 0x8000, 0x4000, 8, 0x0010, 0x0080, 0xFFFF, 0 };

u16 D_80073E24[] = {
    0x0080, 0x0010, 0x0080, 0x0010, 0x0080, 0x0010, 0x0080, 0x0010, 0x0080, 0x0010, 0x0080, 0x0010,
    0x0080, 0x0010, 0x0080, 0x0010, 0x0010, 0xFFFF,
};

u16 D_80073E48[] = { 0x4000, 0x1000, 0x1000, 0x4000, 8, 0x0010, 0x0080, 0xFFFF };

u16 D_80073E58[] = { 0x2000, 0x2000, 0x2000, 0x1000, 8, 0x0010, 0x0080, 0xFFFF };

u16 D_80073E68[] = { 0x0080, 0x0010, 8, 8, 0x0010, 0x0080, 0x0080, 8, 0x0010, 0xFFFF };

s32 D_80073E7C = 0;

u8 D_80073E80[3][6][2] = {
    { { 0xBE, 0 }, { 0x98, 0 }, { 0x72, 0 }, { 0x4C, 0 }, { 0x26, 0 }, { 0, 0 } },
    { { 0xBE, 0x20 }, { 0x98, 0x20 }, { 0x72, 0x20 }, { 0x4C, 0x20 }, { 0x26, 0x20 }, { 0, 0x20 } },
    { { 0xBE, 0x40 }, { 0x98, 0x40 }, { 0x72, 0x40 }, { 0x4C, 0x40 }, { 0x26, 0x40 }, { 0, 0x40 } },
};

s32 D_80073EA4[] = { 1620598974, 1615618162, 1610637350 };

u8 D_80073EB0[7][2] = {
    { 0x78, 0x80 },
    { 0x64, 0x80 },
    { 0x50, 0x80 },
    { 0x3C, 0x80 },
    { 0x28, 0x80 },
    { 0x14, 0x80 },
    { 0, 0x80 },
};

DemoHeader D_80073EC0 = {
    {
        5, 3, 5, 6, 8, 3, 2, 6, 7, 5, 4, 3, 8, 7, 2, 3, 2, 6, 7, 5, 4, 3, 8, 7, 2, 8, 5, 3, 7, 6, 2,
        8,
    },
};

DemoHeader D_80073EE0 = {
    {
        8, 5, 7, 5, 4, 3, 8, 7, 5, 3, 5, 6, 8, 3, 2, 6, 2, 8, 5, 3, 7, 6, 2, 8, 7, 5, 4, 3, 8, 7, 2,
        3,
    },
};

PieceSeq D_80073F00 = {
    {
        7, 2, 3, 5, 4, 3, 8, 7, 5, 3, 5, 6, 8, 3, 2, 6, 2, 8, 5, 3, 7, 6, 2, 8, 7, 5, 4, 3, 8, 7, 2,
        3,
    },
};

DemoHeader D_80073F20 = {
    {
        4, 5, 8, 6, 4, 3, 8, 7, 5, 3, 5, 6, 8, 3, 2, 6, 2, 8, 5, 3, 7, 6, 2, 8, 7, 5, 4, 3, 8, 7, 2,
        3,
    },
};

DemoData D_80073F40 = {
    {
        2, 8, 5, 5, 4, 3, 8, 7, 4, 7, 6, 6, 8, 6, 8, 6, 3, 2, 7, 3, 7, 6, 2, 8, 2, 4, 3, 3, 8, 7, 2,
        3, 3, 2, 7, 3, 7, 6, 2, 8, 4, 7, 6, 2, 8, 6, 8, 5, 6, 8, 5, 2, 4, 3, 8, 7, 7, 2, 3, 5, 4, 3,
        8, 7, 5, 3, 5, 6, 8, 3, 2, 6, 2, 8, 5, 3, 7, 6, 2, 8, 7, 5, 4, 3, 8, 7, 2, 3, 4, 5, 8, 6, 4,
        3, 8, 7, 5, 3, 5, 6, 8, 3, 2, 6, 2, 8, 5, 3, 7, 6, 2, 8, 7, 5, 4, 3, 8, 7, 2, 3, 2, 8, 5, 3,
        7, 6, 2, 8, 5, 3, 5, 6, 8, 3, 2, 6, 4, 5, 8, 6, 4, 3, 8, 7, 7, 5, 4, 3, 8, 7, 2, 3, 2, 8, 5,
        3, 7, 6, 2, 8, 5, 3, 5, 6, 8, 3, 2, 6, 7, 2, 3, 5, 4, 3, 8, 7, 6, 8, 5, 2, 4, 3, 8, 7, 4, 7,
        6, 2, 8, 5, 8, 6, 3, 2, 7, 3, 7, 6, 2, 8, 2, 4, 3, 5, 8, 7, 2, 3, 3, 2, 7, 3, 7, 6, 2, 8, 4,
        7, 6, 6, 8, 6, 8, 6, 6, 8, 5, 5, 4, 3, 8, 7, 4, 7, 6, 6, 8, 6, 8, 6, 6, 8, 5, 2, 4, 3, 8, 7,
        7, 2, 3, 5, 4, 3, 8, 7, 5, 3, 5, 6, 8, 3, 2, 6, 2, 8, 5, 3, 7, 6, 2, 8, 7, 5, 4, 3, 8, 7, 2,
        3, 4, 5, 8, 6, 4, 3, 8, 7, 5, 3, 5, 6, 8, 3, 2, 6, 2, 8, 5, 3, 7, 6, 2, 8, 7, 5, 4, 3, 8, 7,
        2, 3, 2, 8, 5, 3, 7, 6, 2, 8, 7, 5, 4, 3, 8, 7, 2, 3, 2, 8, 5, 3, 7, 6, 2, 8, 5, 3, 5, 6, 8,
        3, 2, 6, 4, 5, 8, 6, 4, 3, 8, 7, 7, 5, 4, 3, 8, 7, 2, 3, 2, 8, 5, 3, 7, 6, 2, 8, 5, 3, 5, 6,
        8, 3, 2, 6, 7, 2, 3, 5, 4, 3, 8, 7, 6, 8, 5, 2, 4, 3, 8, 7, 4, 7, 6, 6, 8, 6, 8, 6, 3, 2, 7,
        3, 7, 6, 2, 8, 2, 4, 3, 3, 8, 7, 2, 3, 3, 2, 7, 3, 7, 6, 2, 8, 4, 7, 6, 6, 8, 6, 8, 6, 6, 8,
        5, 5, 4, 3, 8, 7, 7, 5, 4, 3, 8, 7, 2, 3, 4, 5, 8, 6, 4, 3, 8, 7, 5, 3, 5, 6, 8, 3, 2, 6, 2,
        8, 5, 3, 7, 6, 2, 8, 7, 5, 4, 3, 8, 7, 2, 3, 2, 8, 5, 3, 7, 6, 2, 8, 7, 5, 4, 3, 8, 7, 2, 3,
        2, 8, 5, 3, 7, 6, 2, 8, 5, 3, 5, 6, 8, 3, 2, 6, 4, 5, 8, 6, 4, 3, 8, 7,
    },
};

s32 func_80032464(s32 player) {
    if ((D_801859F0 & 0x1F) == 0x11) {
        if (D_801711D4->state[0] >= 1 && D_801711D4->state[0] <= 4) {
            if ((D_801C2120[player] & 0x800) && !(D_801C1208 & 0x20)) {
                D_80172378.unk_18++;
                func_80020B34();
                return 1;
            }
        } else if ((D_801C2120[player] & 0x800) && !(D_801C1208 & 0x20)) {
            func_80059000(0);
            D_801711D4->state[0] = 1;
        }
    } else if (D_80172378.credits[player] != 0 && (D_801C2120[player] & 0x800) && !(D_801C1208 & 0x20)) {
        func_800209C0(player, D_801C0068.unk_0E[player]);
        func_80020B34();
        return 1;
    }
    return 0;
}

void func_800325D0(void) {
    LogoWork *w = (LogoWork *)0x801C9000;
    s32 i;
    s32 x;

    D_801C0068.unk_03 = 1;
    func_80059000(0);
    for (x = 7; x >= 0; x--) {
        D_801711D4->state[x] = 0;
    }
    D_8012B580 = 0;
    D_801C0068.unk_13 = 0;
    D_801C1208 = D_801C005C |= 0x800;
    if (D_801C0068.unk_08 != 0) {
        D_801711D4->state[1] = 5;
        D_801C0068.unk_08 = 0;
    }
    while (1) {
        D_80179474 = (u16)(D_80179474 + 1) + func_80055F1C();
        if (D_80172378.credits[D_801C0068.unk_0E[0]] != 0 || D_80172378.credits[D_801C0068.unk_0E[1]] != 0 ||
            D_80172378.coins[D_801C0068.unk_0E[0]] != 0 || D_80172378.coins[D_801C0068.unk_0E[1]] != 0) {
            if (D_8012B580 == 0) {
                D_8012B580 = 1;
                func_80059000(0);
                D_801711D4->state[0] = 1;
            }
        }
        if (D_801711D4->state[0] < 0x63) {
            if (func_80032464(0) != 0) {
                D_801C005C = (D_801C005C | 0x200) & ~0x1000;
                if (func_8001A374(&D_80176938[0]) != 0) {
                    D_801711D8++;
                }
                func_80059000(0);
                D_801711D4->state[0] = 0x63;
                func_800396E4();
            } else if (func_80032464(1) != 0) {
                D_801C005C |= 0x1400;
                if (func_8001A374(&D_80176EE0) != 0) {
                    D_801711D8++;
                }
                func_80059000(0);
                D_801711D4->state[0] = 0x63;
                func_800396E4();
            }
            D_80172300.unk_10 = 0;
        }
        switch (D_801711D4->state[0]) {
        case 0:
            func_80033070();
            break;
        case 1:
            D_801711D4->state[0] = 2;
            func_8003F4F4((void *)0x801C9000, "TIM/T_ROGO5.TIM");
            func_8003F8F0((u32 *)0x801C9000, 0);
            func_8003EDF4(0);
            func_80059000(0);
            break;
        case 2:
            D_801711D4->state[0] = 3;
            D_801C005C &= ~0x200;
            D_801C005C &= ~0x400;
            for (x = 0; x < 6; x++) {
                D_80172328[x][0] = D_80172328[x][1] = 0;
            }
            D_801C005C &= ~0x10000;
            D_801C005C &= ~0x40000;
            D_801C005C &= ~0x80000;
            D_801C005C &= ~0x100000;
            D_801C005C &= ~0x200000;
            D_801C005C &= ~0x800000;
            break;
        case 3:
            D_801711D4->state[0]++;
            func_80058934(&w->logo[0]);
            func_8005881C(&w->logo[0], 0);
            w->logo[0].clut = 0x7C14;
            w->logo[0].r0 = 0x80;
            w->logo[0].g0 = 0x80;
            w->logo[0].b0 = 0x80;
            w->logo[0].x0 = 0;
            w->logo[0].y0 = 0;
            w->logo[0].u0 = 0;
            w->logo[0].v0 = 0;
            w->logo[0].w = 0x100;
            w->logo[0].h = 0xF0;
            w->logo[1] = w->logo[0];
            func_80058934(&w->logo2[0]);
            func_8005881C(&w->logo2[0], 0);
            w->logo2[0].clut = 0x7C14;
            w->logo2[0].r0 = 0x80;
            w->logo2[0].g0 = 0x80;
            w->logo2[0].b0 = 0x80;
            w->logo2[0].x0 = 0x100;
            w->logo2[0].y0 = 0;
            w->logo2[0].u0 = 0;
            w->logo2[0].v0 = 0;
            w->logo2[0].w = 0x40;
            w->logo2[0].h = 0xF0;
            w->logo2[1] = w->logo2[0];
            func_80058A40(&w->tpage[0], 1, 0, 0xB5);
            w->tpage[1] = w->tpage[0];
            func_80058A40(&w->tpage2[0], 1, 0, 0xB7);
            w->tpage2[1] = w->tpage2[0];
            D_801C0068.unk_06 = 0;
            func_800396E4();
            func_80039728(1, 0, 30);
            func_80059000(1);
            break;
        case 4:
            func_8005018C(D_80179768 + 0x80, &w->logo[D_80179770]);
            func_8005018C(D_80179768 + 0x84, &w->logo2[D_80179770]);
            func_8005018C(D_80179768 + 0x80, &w->tpage[D_80179770]);
            func_8005018C(D_80179768 + 0x84, &w->tpage2[D_80179770]);
            func_80039548();
            D_801C1208 = D_801C005C;
            for (i = 0; i < 2; i++) {
                x = D_801C2120[i] & 0xF0FA;
                if (x != 0) {
                    if (x == D_80073DF8[D_80172328[0][i]]) {
                        D_80172328[0][i]++;
                    } else {
                        D_80172328[0][i] = 0;
                    }
                }
                if (D_80073DF8[D_80172328[0][i]] == 0xFFFF) {
                    D_801C005C |= 0x10000;
                }
            }
            for (i = 0; i < 2; i++) {
                x = D_801C2120[i] & 0xF0FA;
                if (x != 0) {
                    if (x == D_80073E10[D_80172328[1][i]]) {
                        D_80172328[1][i]++;
                    } else {
                        D_80172328[1][i] = 0;
                    }
                }
                if (D_80073E10[D_80172328[1][i]] == 0xFFFF) {
                    D_801C005C |= 0x40000;
                }
            }
            if (D_801C0068.region != 2) {
                for (i = 0; i < 2; i++) {
                    x = D_801C2120[i] & 0xF0FA;
                    if (x != 0) {
                        if (x == D_80073E24[D_80172328[2][i]]) {
                            D_80172328[2][i]++;
                        } else {
                            D_80172328[2][i] = 0;
                        }
                    }
                    if (D_80073E24[D_80172328[2][i]] == 0xFFFF) {
                        D_801C005C |= 0x80000;
                    }
                }
            }
            for (i = 0; i < 2; i++) {
                x = D_801C2120[i] & 0xF0FA;
                if (x != 0) {
                    if (x == D_80073E48[D_80172328[3][i]]) {
                        D_80172328[3][i]++;
                    } else {
                        D_80172328[3][i] = 0;
                    }
                }
                if (D_80073E48[D_80172328[3][i]] == 0xFFFF) {
                    D_801C005C |= 0x100000;
                }
            }
            for (i = 0; i < 2; i++) {
                x = D_801C2120[i] & 0xF0FA;
                if (x != 0) {
                    if (x == D_80073E58[D_80172328[4][i]]) {
                        D_80172328[4][i]++;
                    } else {
                        D_80172328[4][i] = 0;
                    }
                }
                if (D_80073E58[D_80172328[4][i]] == 0xFFFF) {
                    D_801C005C |= 0x200000;
                }
            }
            for (i = 0; i < 2; i++) {
                x = D_801C2120[i] & 0xF0FA;
                if (x != 0) {
                    if (x == D_80073E68[D_80172328[5][i]]) {
                        D_80172328[5][i]++;
                    } else {
                        D_80172328[5][i] = 0;
                    }
                }
                if (D_80073E68[D_80172328[5][i]] == 0xFFFF) {
                    D_801C005C |= 0x800000;
                }
            }
            if (D_801C1208 & 0x800000) {
                func_8004AD28(0xF0, 0xBC, "TLS  MODE", 2);
            }
            if (D_801C1208 & 0x10000) {
                func_8004AD28(0xF0, 0xC4, "20G  MODE", 2);
            }
            if (D_801C1208 & 0x40000) {
                func_8004AD28(0xF0, 0xCC, "BIG  MODE", 2);
            }
            if (D_801C1208 & 0x80000) {
                func_8004AD28(0xF0, 0xD4, "UKI  MODE", 2);
            }
            if (D_801C1208 & 0x100000) {
                func_8004AD28(0xF0, 0xDC, "REV  MODE", 2);
            }
            if (D_801C1208 & 0x200000) {
                func_8004AD28(0xF0, 0xE4, "MONO MODE", 2);
            }
            break;
        case 0x63:
            D_801C0068.unk_06 = 1;
            D_801711D4->state[0] = 0;
            func_8004F808(func_8004F038);
            break;
        }
        func_8004F724(1);
        switch (D_801C0068.region) {
        case 4:
        case 5:
            if (D_801C2128[0] & 0x80) {
                func_8002EBA4();
            }
            break;
        }
    }
}

s32 func_80033070(void) {
    switch (D_801711D4->state[1]) {
    case 0:
        D_801C0068.unk_06 = 1;
        switch (D_801711D4->state[2]) {
        case 0:
            D_801711D4->state[2]++;
            func_800396E4();
            func_800403D0(-1);
            D_801C0068.unk_13 = (D_801C0068.unk_13 + 1) % 4;
            break;
        case 1:
            D_801711D4->state[2] = 0;
            D_801711D4->unk_5A = 0xF0;
            D_801711D4->state[1]++;
            func_80059000(1);
            break;
        }
        break;
    case 1:
        D_801C0068.unk_06 = 1;
        func_80033284();
        break;
    case 2:
        if (D_801C0068.region == 1) {
            D_801C0068.unk_06 = 1;
            func_800334A4();
        } else {
            D_801711D4->state[1]++;
        }
        break;
    case 3:
        func_800337DC();
        break;
    case 4:
        D_801C0068.unk_06 = 1;
        switch (D_801C0068.unk_13) {
        case 0:
            func_80038704();
            break;
        case 1:
            func_80034508();
            break;
        case 2:
            func_80037AAC();
            break;
        case 3:
            func_80036304();
            break;
        }
        break;
    case 5:
        D_801C0068.unk_06 = 1;
        func_8003936C();
        break;
    case 6:
        D_801711D4->state[1] = 0;
        break;
    }
}

void func_80033284(void) {
    switch (D_801711D4->state[2]) {
    case 0:
        D_80073E7C = 0;
        func_8004F8AC();
        func_8004FAE8();
        D_801711D4->state[2]++;
        break;
    case 1:
        D_801711D4->state[2]++;
        if (D_80073E7C == 2) {
            D_801711D4->unk_5C = 300;
        } else {
            D_801711D4->unk_5C = 240;
        }
        D_801711D4->unk_5E = 0;
        func_800396E4();
        func_80039728(1, 0, 60);
        func_80059000(1);
        break;
    case 2:
        if (D_80073E7C == 2 && D_801711D4->unk_5C == 270) {
            func_8003EDF4((s16)0x409);
        }
        if (--D_801711D4->unk_5C == 0) {
            D_801711D4->unk_5C = 60;
            D_801711D4->state[2]++;
            func_800396E4();
            func_80039728(0, 0, 60);
        }
        if (D_80073E7C < 2) {
            func_8004FA5C(D_80073E7C);
        } else {
            func_8004FB54(D_80073E7C);
        }
        break;
    case 3:
        if (--D_801711D4->unk_5C != 0) {
            if (D_80073E7C < 2) {
                func_8004FA5C(D_80073E7C);
            } else {
                func_8004FB54(D_80073E7C);
            }
        } else {
            D_80073E7C++;
            if (D_80073E7C < 3) {
                D_801711D4->state[2] = 1;
            } else {
                D_801711D4->state[2] = 0;
                D_801711D4->unk_5E = 0;
                D_801711D4->unk_5C = 0;
                D_801711D4->state[1]++;
                func_800396E4();
            }
            func_80059000(0);
        }
        break;
    }
}

void func_800334A4(void) {
    switch (D_801711D4->state[2]) {
    case 0:
        func_80033630();
        D_801711D4->unk_5C = 180;
        D_801711D4->unk_5E = 0;
        D_801711D4->state[2]++;
        func_800396E4();
        func_80039728(1, 0, 60);
        func_80059000(1);
    case 1:
        if (--D_801711D4->unk_5C == 0) {
            D_801711D4->unk_5C = 60;
            D_801711D4->state[2]++;
            func_800396E4();
        }
        func_800406E0();
        break;
    case 2:
        if (--D_801711D4->unk_5C == 0) {
            D_801711D4->unk_5C = 60;
            D_801711D4->state[2]++;
            func_800396E4();
            func_80039728(0, 0, 60);
        }
        func_800406E0();
        break;
    case 3:
        if (--D_801711D4->unk_5C != 0) {
            func_800406E0();
        } else {
            D_801711D4->state[2] = 0;
            D_801711D4->unk_5E = 0;
            D_801711D4->unk_5C = 0;
            D_801711D4->state[1]++;
            func_800396E4();
            func_80059000(0);
        }
        break;
    }
}

void func_80033630(void) {
    s32 i;

    for (i = 0; i < 10; i++) {
        if (func_8003F4F4((void *)0x801C9000, "TIM/FBI.TIM") >= 0) {
            break;
        }
    }
    func_80040BBC((void *)0x801C9000);
    func_800404B4();
}

void func_8003369C(void) {
    switch (D_801711D4->state[2]) {
    case 0:
        D_801711D4->state[2] = 1;
        D_801711D4->unk_5C = 360;
        D_801711D4->unk_5E = 0;
        func_80059000(1);
    case 1:
        if (--D_801711D4->unk_5C != 0) {
            if ((++D_801711D4->unk_5E & 0x3F) < 0x30) {
                func_8004AD28(0x50, 0x50, "ADVERTISE DEMO", 0);
            }
        } else {
            D_801711D4->unk_5C = 60;
            D_801711D4->state[2]++;
            func_800396E4();
            func_80039728(0, 0, 60);
        }
        break;
    case 2:
        if (--D_801711D4->unk_5C == 0) {
            D_801711D4->state[2] = 0;
            D_801711D4->unk_5E = 0;
            D_801711D4->unk_5C = 0;
            D_801711D4->state[1]++;
            func_800396E4();
            func_80059000(0);
        }
        break;
    }
}

void func_800337DC(void) {
    LogoWork *w = (LogoWork *)0x801C9000;

    switch (D_801711D4->state[2]) {
    case 0:
        D_801711D4->unk_5C = 360;
        D_801711D4->unk_5E = 0;
        D_801711D4->state[2]++;
        func_80059000(1);
        func_800396E4();
        func_80039728(1, 0, 30);
        D_801C0068.unk_06 = 0;
        func_8003F4F4((void *)0x801C9000, "TIM/T_ROGO5.TIM");
        func_8003F8F0((u32 *)0x801C9000, 0);
        func_8003F4F4((void *)0x801C9000, "TIM/T_ROGO6.TIM");
        func_8003F8F0((u32 *)0x801C9000, 0);
        func_80058934(&w->logo[0]);
        func_8005881C(&w->logo[0], 0);
        w->logo[0].clut = 0x7C14;
        w->logo[0].r0 = 0x80;
        w->logo[0].g0 = 0x80;
        w->logo[0].b0 = 0x80;
        w->logo[0].x0 = 0;
        w->logo[0].y0 = 0;
        w->logo[0].u0 = 0;
        w->logo[0].v0 = 0;
        w->logo[0].w = 0x100;
        w->logo[0].h = 0xF0;
        w->logo[1] = w->logo[0];
        func_80058934(&w->logo2[0]);
        func_8005881C(&w->logo2[0], 0);
        w->logo2[0].clut = 0x7C14;
        w->logo2[0].r0 = 0x80;
        w->logo2[0].g0 = 0x80;
        w->logo2[0].b0 = 0x80;
        w->logo2[0].x0 = 0x100;
        w->logo2[0].y0 = 0;
        w->logo2[0].u0 = 0;
        w->logo2[0].v0 = 0;
        w->logo2[0].w = 0x40;
        w->logo2[0].h = 0xF0;
        w->logo2[1] = w->logo2[0];
        func_80058A40(&w->tpage[0], 1, 0, 0xB5);
        w->tpage[1] = w->tpage[0];
        func_80058A40(&w->tpage2[0], 1, 0, 0xB7);
        w->tpage2[1] = w->tpage2[0];
    case 1:
        if (--D_801711D4->unk_5C == 0) {
            func_800396E4();
            func_80039728(0, 0, 30);
            D_801711D4->unk_5C = 30;
            D_801711D4->state[2]++;
            D_801C0068.unk_06 = 1;
        }
        func_80039548();
        func_8005018C(D_80179768 + 0x80, &w->logo[D_80179770]);
        func_8005018C(D_80179768 + 0x84, &w->logo2[D_80179770]);
        func_8005018C(D_80179768 + 0x80, &w->tpage[D_80179770]);
        func_8005018C(D_80179768 + 0x84, &w->tpage2[D_80179770]);
        break;
    case 2:
        if (--D_801711D4->unk_5C == 0) {
            D_801711D4->state[2]++;
            func_80059000(0);
            break;
        }
        func_80039548();
        func_8005018C(D_80179768 + 0x80, &w->logo[D_80179770]);
        func_8005018C(D_80179768 + 0x84, &w->logo2[D_80179770]);
        func_8005018C(D_80179768 + 0x80, &w->tpage[D_80179770]);
        func_8005018C(D_80179768 + 0x84, &w->tpage2[D_80179770]);
        break;
    case 3:
        D_801711D4->unk_5C = 360;
        D_801711D4->state[2]++;
        func_800396E4();
        func_80039728(1, 0, 30);
        func_80059000(1);
        func_80058A40(&w->tpage[0], 1, 0, 0xBD);
        w->tpage[1] = w->tpage[0];
        func_80058A40(&w->tpage2[0], 1, 0, 0xBF);
        w->tpage2[1] = w->tpage2[0];
        w->logo[0].clut = 0x7C34;
        w->logo[1].clut = 0x7C34;
        w->logo2[0].clut = 0x7C34;
        w->logo2[1].clut = 0x7C34;
        break;
    case 4:
        if (--D_801711D4->unk_5C == 0) {
            func_800396E4();
            func_80039728(0, 0, 30);
            D_801711D4->unk_5C = 30;
            D_801711D4->state[2]++;
        }
        func_8005018C(D_80179768 + 0x80, &w->logo[D_80179770]);
        func_8005018C(D_80179768 + 0x84, &w->logo2[D_80179770]);
        func_8005018C(D_80179768 + 0x80, &w->tpage[D_80179770]);
        func_8005018C(D_80179768 + 0x84, &w->tpage2[D_80179770]);
        break;
    case 5:
        if (--D_801711D4->unk_5C == 0) {
            D_801711D4->state[2]++;
        }
        func_8005018C(D_80179768 + 0x80, &w->logo[D_80179770]);
        func_8005018C(D_80179768 + 0x84, &w->logo2[D_80179770]);
        func_8005018C(D_80179768 + 0x80, &w->tpage[D_80179770]);
        func_8005018C(D_80179768 + 0x84, &w->tpage2[D_80179770]);
        break;
    case 6:
        D_801711D4->state[2] = 0;
        D_801711D4->unk_5E = 0;
        D_801711D4->unk_5C = 0;
        D_801711D4->state[1]++;
        func_80059000(0);
        break;
    }
}

void func_80033CC4(s32 index) {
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

void func_80033DA4(void) {
    PadView *p = (PadView *)0x801C9000;

    if (D_801C2128[0] & 0x4000) {
        p->dirCnt[2] = 0;
        p->dirCnt[1] = 0;
        (p->dir + D_80179770)->u0 = D_80073E80[0][p->dirCnt[0]][0];
        (p->dir + D_80179770)->v0 = D_80073E80[0][p->dirCnt[0]][1];
        if (p->dirCnt[0] < 5) {
            p->dirCnt[0]++;
        }
    } else if (D_801C2128[0] & 0x2000) {
        p->dirCnt[2] = 0;
        p->dirCnt[0] = 0;
        (p->dir + D_80179770)->u0 = D_80073E80[1][p->dirCnt[1]][0];
        (p->dir + D_80179770)->v0 = D_80073E80[1][p->dirCnt[1]][1];
        if (p->dirCnt[1] < 5) {
            p->dirCnt[1]++;
        }
    } else if (D_801C2128[0] & 0x8000) {
        p->dirCnt[1] = 0;
        p->dirCnt[0] = 0;
        (p->dir + D_80179770)->u0 = D_80073E80[2][p->dirCnt[2]][0];
        (p->dir + D_80179770)->v0 = D_80073E80[2][p->dirCnt[2]][1];
        if (p->dirCnt[2] < 5) {
            p->dirCnt[2]++;
        }
    } else {
        p->dirCnt[2] = 0;
        p->dirCnt[1] = 0;
        p->dirCnt[0] = 0;
        (p->dir + D_80179770)->u0 = 0xBE;
        (p->dir + D_80179770)->v0 = 0x80;
    }

    if (D_801C2128[0] & 0x80) {
        (p->btnA + D_80179770)->u0 = D_80073EB0[p->btnCnt[0]][0];
        (p->btnA + D_80179770)->v0 = D_80073EB0[p->btnCnt[0]][1];
        (p->btnA + D_80179770)->r0 = 0xFF;
        (p->btnA + D_80179770)->g0 = 0xFF;
        (p->btnA + D_80179770)->b0 = 0xFF;
        if (p->btnCnt[0] < 6) {
            p->btnCnt[0]++;
        }
    } else {
        p->btnCnt[0] = 0;
        (p->btnA + D_80179770)->u0 = 0x8C;
        (p->btnA + D_80179770)->v0 = 0x80;
        (p->btnA + D_80179770)->r0 = 0x80;
        (p->btnA + D_80179770)->g0 = 0x80;
        (p->btnA + D_80179770)->b0 = 0x80;
    }

    if (D_801C2128[0] & 0x10) {
        (p->btnB + D_80179770)->u0 = D_80073EB0[p->btnCnt[1]][0];
        (p->btnB + D_80179770)->v0 = D_80073EB0[p->btnCnt[1]][1];
        (p->btnB + D_80179770)->r0 = 0xFF;
        (p->btnB + D_80179770)->g0 = 0xFF;
        (p->btnB + D_80179770)->b0 = 0xFF;
        if (p->btnCnt[1] < 6) {
            p->btnCnt[1]++;
        }
    } else {
        p->btnCnt[1] = 0;
        (p->btnB + D_80179770)->u0 = 0x8C;
        (p->btnB + D_80179770)->v0 = 0x80;
        (p->btnB + D_80179770)->r0 = 0x80;
        (p->btnB + D_80179770)->g0 = 0x80;
        (p->btnB + D_80179770)->b0 = 0x80;
    }

    if (D_801C2128[0] & 0x8) {
        (p->btnC + D_80179770)->u0 = D_80073EB0[p->btnCnt[2]][0];
        (p->btnC + D_80179770)->v0 = D_80073EB0[p->btnCnt[2]][1];
        (p->btnC + D_80179770)->r0 = 0xFF;
        (p->btnC + D_80179770)->g0 = 0xFF;
        (p->btnC + D_80179770)->b0 = 0xFF;
        if (p->btnCnt[2] < 6) {
            p->btnCnt[2]++;
        }
    } else {
        p->btnCnt[2] = 0;
        (p->btnC + D_80179770)->u0 = 0x8C;
        (p->btnC + D_80179770)->v0 = 0x80;
        (p->btnC + D_80179770)->r0 = 0x80;
        (p->btnC + D_80179770)->g0 = 0x80;
        (p->btnC + D_80179770)->b0 = 0x80;
    }

    func_8005018C(D_80179768 + 0x80, &p->dir[D_80179770]);
    func_8005018C(D_80179768 + 0x80, &p->btnA[D_80179770]);
    func_8005018C(D_80179768 + 0x80, &p->btnB[D_80179770]);
    func_8005018C(D_80179768 + 0x80, &p->btnC[D_80179770]);
    func_8005018C(D_80179768 + 0x80, &p->frame[D_80179770]);
    func_8005018C(D_80179768 + 0x80, &p->tpage[D_80179770]);
}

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

s32 func_80034508(void) {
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
        func_8003F4F4((void *)0x801C9000, "TIM/SOUSA.TIM");
        func_8003F8F0((u32 *)0x801C9000, 0);
        func_8003F4F4((void *)0x801C9000, "TIM/T_ROGO8.TIM");
        func_8004FF24((void *)0x801C9000, 0x340, 0x100, 0x7C34);
        func_80055EEC((void *)0x80200000, 0, 0x2000);
        for (;;) {
            if (func_8003F4F4((void *)0x80201000, "PLYD00.HEX") >= 0) {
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
        p1 = &D_80176938[0];
        w->dirCnt = 0;
        w->btnCnt = 0;
        D_801C2128[0] = 0;
        p1->unk_9A = 2;
        func_80058984(&w->back[0]);
        w->back[0].x0 = 0x9C;
        w->back[0].y0 = 0x23;
        w->back[0].w = 0x78;
        setRGB0(&w->back[0], 0, 0, 0);
        w->back[0].h = 0x4A;
        w->back[1] = w->back[0];
        func_80058984(&w->frame[0]);
        setRGB0(&w->frame[0], 0xF0, 0xF0, 0xF0);
        w->frame[0].x0 = 0x9B;
        w->frame[0].y0 = 0x21;
        w->frame[0].w = 0x7A;
        w->frame[0].h = 0x4E;
        w->frame[1] = w->frame[0];
        func_80058984(&w->boxA[0]);
        setRGB0(&w->boxA[0], 0, 0, 0);
        w->boxA[0].x0 = 0x76;
        w->boxA[0].y0 = 0x74;
        w->boxA[0].w = 0xC4;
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
        w->pad[0].clut = 0x7C54;
        setRGB0(&w->pad[0], 0x80, 0x80, 0x80);
        w->pad[0].x0 = 0xA8;
        w->pad[0].y0 = 0x2B;
        w->pad[0].u0 = 0;
        w->pad[0].v0 = 0x90;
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
        w->btnA[0].clut = 0x7C54;
        setRGB0(&w->btnA[0], 0x80, 0x80, 0x80);
        w->btnA[0].x0 = 0xC8;
        w->btnA[0].y0 = 0x53;
        w->btnA[0].u0 = 0x8C;
        w->btnA[0].v0 = 0x80;
        w->btnA[0].w = 0x14;
        w->btnA[0].h = 0x10;
        w->btnC[1] = w->btnC[0] = w->btnB[1] = w->btnB[0] = w->btnA[1] = w->btnA[0];
        setXY0(&w->btnB[0], 0xDC, 0x4F);
        setXY0(&w->btnB[1], 0xDC, 0x4F);
        setXY0(&w->btnC[0], 0xF0, 0x52);
        setXY0(&w->btnC[1], 0xF0, 0x52);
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
        *(DemoHeader *)0x80200000 = D_80073EC0;
        func_8003F4F4(D_80176938[0].field, "MAP00.DAT");
        p1->unk_9A = ((DemoHeader *)0x80200000)->data[0];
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
            if (func_8003F4F4((void *)0x80201000, "PLYD01.HEX") >= 0) {
                break;
            }
        }
        *(DemoHeader *)0x80200000 = D_80073EE0;
        func_8003F4F4(D_80176938[0].field, "MAP01.DAT");
        p1->unk_9A = ((DemoHeader *)0x80200000)->data[0];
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
            if (func_8003F4F4((void *)0x80201000, "PLYD03.HEX") >= 0) {
                break;
            }
        }
        *(DemoHeader *)0x80200000 = D_80073F20;
        func_8003F4F4(D_80176938[0].field, "MAP02.DAT");
        p1->unk_9A = ((DemoHeader *)0x80200000)->data[0];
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
        func_8003F4F4((void *)0x801C9000, "TIM/SOUSA.TIM");
        func_8003F8F0((void *)0x801C9000, 0);
        func_8003F4F4((void *)0x801C9000, "TIM/T_ROGO8.TIM");
        func_8004FF24((void *)0x801C9000, 0x340, 0x100, 0x7C34);
        func_80055EEC((void *)0x80200000, 0, 0x2000);
        while (func_8003F4F4((void *)0x80201000, "PLYD00.HEX") < 0) {
        }
        break;
    case 1:
        D_801711D4->state[3] = 0;
        D_801711D4->unk_5C = 2000;
        D_801711D4->unk_5E = 0;
        D_801711D4->unk_60 = 0;
        D_801711D4->state[2]++;
        func_80059000(1);
        p = &D_80176938[0];
        w->dirCnt = 0;
        w->btnCnt = 0;
        D_801C2128[0] = 0;
        p->unk_9A = 2;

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
        *(PieceSeq *)0x80200000 = (*(PieceSeq *)&D_80073EC0);
        func_8003F4F4(&D_80176938[0].field, "MAP00.DAT");
        p->unk_9A = *(u8 *)0x80200000;
    case 2:
        if (D_801711D4->unk_5C == 0) {
            D_801711D4->unk_5C = 60;
            D_801711D4->state[2]++;
            func_800396E4();
            func_80039728(0, 0, 60);
        }
        if (!(D_801C1208 & 1) && D_80176938[0].unk_25 < 110) {
            u16 pad = *w->replayPtr & 0xFF9D;
            D_801C2128[0] = pad;
            D_801C2120[0] = pad & ~D_801C2128[4];
            D_801C42C8[0] = D_801C2128[4] ^ pad;
            w->replayPtr++;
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
            draw_text(D_801C0068.region == 0 ? (*(char ** *)&D_8007A4B0) : (*(char ** *)&D_8007A4D8));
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
        while (func_8003F4F4((void *)0x80201000, "PLYD02.HEX") < 0) {
        }
        *(PieceSeq *)0x80200000 = D_80073F00;
        p->unk_9A = ((PieceSeq *)0x80200000)->data[0];
        func_800396E4();
        func_80039728(1, 0, 20);
        func_80059000(1);
        break;
    case 4:
        if (!(D_801C1208 & 1) && D_80176938[0].unk_25 < 110) {
            u16 pad = *w->replayPtr & 0xFF9D;
            D_801C2128[0] = pad;
            D_801C2120[0] = pad & ~D_801C2128[4];
            D_801C42C8[0] = D_801C2128[4] ^ pad;
            w->replayPtr++;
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

void func_80037AAC(void) {
    DemoWork_2 *w = (DemoWork_2 *)0x801C9000;
    PlayerState *p = D_80176938;
    s32 i;
    s32 j;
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
        func_8003F4F4((void *)0x801C9000, "TIM/SOUSA.TIM");
        func_8003F8F0((u32 *)0x801C9000, 0);
        func_8003F4F4((void *)0x801C9000, "TIM/T_ROGO8.TIM");
        func_8004FF24((void *)0x801C9000, (s16)0x340, (s16)0x100, (s16)0x7C34);
        func_80055EEC((void *)0x80200000, 0, 0x2000);
        break;
    case 1:
        D_801711D4->state[2] = 2;
        D_801711D4->state[3] = 0;
        D_801711D4->unk_5C = 0;
        D_801711D4->unk_5E = 0;
        D_801711D4->unk_60 = 0;
        func_80059000(1);
        w->dirCnt = 0;
        w->btnCnt = 0;
        D_801C2128[0] = 0;
        func_80058984(&w->back[0]);
        setRGB0(&w->back[0], 0, 0, 0);
        w->back[0].x0 = 0x9C;
        w->back[0].y0 = 0x23;
        w->back[0].w = 0x78;
        w->back[0].h = 0x4A;
        w->back[1] = w->back[0];
        func_80058984(&w->frame[0]);
        setRGB0(&w->frame[0], 0xF0, 0xF0, 0xF0);
        w->frame[0].x0 = 0x9B;
        w->frame[0].y0 = 0x21;
        w->frame[0].w = 0x7A;
        w->frame[0].h = 0x4E;
        w->frame[1] = w->frame[0];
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
        w->pad[0].clut = 0x7C54;
        setRGB0(&w->pad[0], 0x80, 0x80, 0x80);
        w->pad[0].x0 = 0xA8;
        w->pad[0].y0 = 0x2B;
        w->pad[0].u0 = 0;
        w->pad[0].v0 = 0x90;
        w->pad[0].w = 0x60;
        w->pad[0].h = 0x10;
        w->pad[1] = w->pad[0];
        func_80058934(&w->dir[0]);
        func_8005881C(&w->dir[0], 0);
        w->dir[0].clut = 0x7C54;
        setRGB0(&w->dir[0], 0x80, 0x80, 0x80);
        w->dir[0].x0 = 0xA0;
        w->dir[0].y0 = 0x46;
        w->dir[0].u0 = 0xBE;
        w->dir[0].v0 = 0x80;
        w->dir[0].w = 0x26;
        w->dir[0].h = 0x20;
        w->dir[1] = w->dir[0];
        func_80058934(&w->btnA[0]);
        func_8005881C(&w->btnA[0], 0);
        w->btnA[0].clut = 0x7C54;
        setRGB0(&w->btnA[0], 0x80, 0x80, 0x80);
        w->btnA[0].x0 = 0xC8;
        w->btnA[0].y0 = 0x53;
        w->btnA[0].u0 = 0x8C;
        w->btnA[0].v0 = 0x80;
        w->btnA[0].w = 0x14;
        w->btnA[0].h = 0x10;
        w->btnA[1] = w->btnA[0];
        w->btnB[0] = w->btnA[1];
        w->btnB[1] = w->btnB[0];
        w->btnC[0] = w->btnB[1];
        w->btnC[1] = w->btnC[0];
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
        p = D_80176938;
        D_801C005C |= 0x4100;
        D_801C005C &= ~0x2000;
        D_801C005C &= ~0x20;
        D_801C005C &= ~1;
        p->unk_24 = 4;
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
        w->demo = (u16 *)0x80201000;
        while (func_8003F4F4((void *)0x80201000, "PLYDXX.HEX") < 0) {
        }
        *(DemoData *)0x80200000 = D_80073F40;
        func_8003F4F4(D_801769F4, "MAPXX.DAT");
        p->unk_9A = *(u8 *)0x80200000;
        func_800396E4();
        func_80039728(1, 0, 60);
    case 2:
        D_801C1208 = D_801C005C |= 1;
        func_800107CC(p);
        func_8004FEA0();
        func_800155B4();
        func_80033DA4();
        func_80046524(0x7C, 0x86, "S3 CLASS PLAYER   ", 8);
        func_80046524(0x88, 0x9A, "MAXIMUM SPEED", 8);
        func_80046524(0x88, 0xA9, "DEMONSTRATION", 8);
        func_8005018C(D_80179768 + 0x280, &w->back[D_80179770]);
        func_8005018C(D_80179768 + 0x280, &w->frame[D_80179770]);
        func_8005018C(D_80179768 + 0x280, &w->bgL[D_80179770]);
        func_8005018C(D_80179768 + 0x280, &w->bgR[D_80179770]);
        if (D_801711D4->unk_5C > 80) {
            D_801711D4->unk_5C = 0;
            D_801711D4->state[2]++;
            D_801C005C &= ~1;
        } else {
            D_801711D4->unk_5C++;
        }
        break;
    case 3:
        if (++D_801711D4->unk_5C == 5000) {
            p->flags |= 8;
            D_801C005C |= 1;
            D_801711D4->state[2] = 0;
            D_801711D4->unk_5E = 0;
            D_801711D4->unk_5C = 0;
            D_801711D4->state[1]++;
            func_80059000(0);
            break;
        }
        if (D_801711D4->unk_5C == 4940) {
            func_800396E4();
            func_80039728(0, 0, 60);
        }
        if (p->unk_25 >= 110) {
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
            key = *w->demo;
            w->demo++;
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
        func_8005018C(D_80179768 + 0x280, &w->back[D_80179770]);
        func_8005018C(D_80179768 + 0x280, &w->frame[D_80179770]);
        func_8005018C(D_80179768 + 0x280, &w->bgL[D_80179770]);
        func_8005018C(D_80179768 + 0x280, &w->bgR[D_80179770]);
        func_80046524(0x7C, 0x86, "S3 CLASS PLAYER   ", 8);
        func_80046524(0x88, 0x9A, "MAXIMUM SPEED", 8);
        func_80046524(0x88, 0xA9, "DEMONSTRATION", 8);
        break;
    }
}

void func_80038704(void) {
    DemoWork_3 *w = (DemoWork_3 *)0x801C9000;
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
        func_8003F4F4((void *)0x801C9000, "TIM/SOUSA.TIM");
        func_8003F8F0((u32 *)0x801C9000, 0);
        func_8003F4F4((void *)0x801C9000, "TIM/T_ROGO8.TIM");
        func_8004FF24((void *)0x801C9000, (s16)0x340, (s16)0x100, (s16)0x7C34);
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
        while (func_8003F4F4((void *)0x80201000, "PLYDXXX.HEX") < 0) {
        }
        *(DemoData *)0x80200000 = D_80073F40;
        func_8003F4F4(D_80176938[0].field, "MAPXX.DAT");
        p->unk_9A = *(u8 *)0x80200000;
        func_800396E4();
        func_80039728(1, 0, 60);
    case 2:
        D_801C1208 = D_801C005C |= 1;
        func_800107CC(p);
        func_8004FEA0();
        func_800155B4();
        func_80033DA4();
        func_80046524(0x7C, 0x86, "GM CLASS PLAYER   ", 8);
        func_80046524(0x88, 0x9A, "MAXIMUM SPEED", 8);
        func_80046524(0x88, 0xA9, "DEMONSTRATION", 8);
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
        func_80046524(0x7C, 0x86, "GM CLASS PLAYER   ", 8);
        func_80046524(0x88, 0x9A, "MAXIMUM SPEED", 8);
        func_80046524(0x88, 0xA9, "DEMONSTRATION", 8);
        break;
    }
}

s32 func_8003936C(void) {
    switch (D_801711D4->state[2]) {
    case 0:
        func_80044630(1);
        func_80044630(2);
        func_80045294();
        D_801711D4->unk_5C = 60;
        D_801711D4->unk_5E = 0;
        D_801711D4->state[2]++;
        func_800396E4();
        func_80039728(1, 0, 60);
        func_80059000(1);
    case 1:
        if (--D_801711D4->unk_5C == 0) {
            D_801711D4->unk_5C = 60;
            D_801711D4->state[2]++;
            func_800396E4();
        }
        func_800452C8();
        func_800406E0();
        break;
    case 2:
        if (func_800453F8() == 0) {
            D_801711D4->unk_5C = 300;
            D_801711D4->state[2]++;
        }
        break;
    case 3:
        if (--D_801711D4->unk_5C == 0) {
            D_801711D4->unk_5C = 60;
            D_801711D4->state[2]++;
            func_800396E4();
            func_80039728(0, 0, 60);
        }
        func_8004626C();
        break;
    case 4:
        if (--D_801711D4->unk_5C != 0) {
            func_8004626C();
        } else {
            D_801711D4->state[2] = 0;
            D_801711D4->unk_5E = 0;
            D_801711D4->unk_5C = 0;
            D_801711D4->state[1]++;
            func_800396E4();
            func_80059000(0);
        }
        break;
    }
}

void func_80039548(void) {
    NameBuf buf[2];
    s16 i;
    s16 n;

    if (*(u8 *)0x1FBFFFFE & 2) {
        for (i = 0; i < 2; i++) {
            (buf + i)->name = ((RomName *)0x1FBFFFC0)[i];
            buf[i].nul = 0;
            for (n = strlen(buf[i].name.s); n >= 0 && (u8)buf[i].name.s[n] <= ' '; n--) {
                buf[i].name.s[n] = 0;
            }
            func_8004AD28((s16)(160 - strlen(buf[i].name.s) * 4), (s16)(i * 12 + 0x90), buf[i].name.s, 9);
        }
    }
}
