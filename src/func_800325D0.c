#include "game.h"

typedef struct {
    SPRT logo[2];
    SPRT logo2[2];
    DR_TPAGE tpage[2];
    DR_TPAGE tpage2[2];
} LogoWork;

extern PlayerState D_80176938[2];
extern PlayerState D_80176EE0;
extern CoinState D_80172378;
extern Process *D_801711D4;
extern SysConfig D_801C0068;
extern SceneState D_80172300;
extern u32 D_801C005C;
extern s32 D_801C1208;
extern u16 D_801C2120[2];
extern u16 D_801C2128[2];
extern s32 D_80172328[6][2];
extern u16 D_80179474;
extern s32 D_80179770;
extern u8 *D_80179768;
extern u8 D_8012B580;
extern s32 D_801711D8;
extern u16 D_80073DF8[];
extern u16 D_80073E10[];
extern u16 D_80073E24[];
extern u16 D_80073E48[];
extern u16 D_80073E58[];
extern u16 D_80073E68[];
extern char D_8006F504[];
extern char D_8006F514[];
extern char D_8006F520[];
extern char D_8006F52C[];
extern char D_8006F538[];
extern char D_8006F544[];
extern char D_8006F550[];

s32 func_8001A374(PlayerState *p);
void func_8002EBA4(void);
s32 func_80032464(s32 player);
s32 func_80033070(void);
void func_80039548(void);
void func_800396E4(void);
s32 func_80039728(u8 type, u8 arg, s16 timer);
void func_8003EDF4(s32 arg0);
s32 func_8003F4F4(void *dst, char *name);
void func_8003F8F0(u32 *addr, s32 id);
void func_8004AD28(s32 x, s32 y, char *str, s32 color);
void func_8004F038(void);
void func_8004F724(s32 arg0);
void func_8004F808(void (*fn)(void));
void func_8005018C(u8 *ot, void *prim);
s32 func_80055F1C(void);
void func_8005881C(void *p, s32 abe);
void func_80058934(SPRT *p);
void func_80058A40(DR_TPAGE *p, s32 dfe, s32 dtd, s32 tpage);
void func_80059000(s32 arg0);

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
            func_8003F4F4((void *)0x801C9000, D_8006F504);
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
                func_8004AD28(0xF0, 0xBC, D_8006F514, 2);
            }
            if (D_801C1208 & 0x10000) {
                func_8004AD28(0xF0, 0xC4, D_8006F520, 2);
            }
            if (D_801C1208 & 0x40000) {
                func_8004AD28(0xF0, 0xCC, D_8006F52C, 2);
            }
            if (D_801C1208 & 0x80000) {
                func_8004AD28(0xF0, 0xD4, D_8006F538, 2);
            }
            if (D_801C1208 & 0x100000) {
                func_8004AD28(0xF0, 0xDC, D_8006F544, 2);
            }
            if (D_801C1208 & 0x200000) {
                func_8004AD28(0xF0, 0xE4, D_8006F550, 2);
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
