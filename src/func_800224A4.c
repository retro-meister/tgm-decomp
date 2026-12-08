#include "game.h"

typedef struct {
    SPRT spr[14][2];
} PlayerHud;

extern PlayerHud D_80172394[2];
extern u8 *D_80179768;
extern u16 D_80172248;
extern s32 D_80172804;
extern char D_8006E4AC[];

void func_80022E00(char *str, s32 y);
void func_8005018C(u8 *ot, void *prim);
void func_800265F8(s32 arg0, s32 arg1, s32 arg2);

void func_800224A4(s32 arg0) {
    s32 t = D_80172248 & 0x7F;
    s32 flag = (D_801C1204 >> 3) & 1;
    PlayerHud *hud = D_80172394;
    CoinState *cs;
    s32 mask;
    s32 i;

    if (D_801C0068.unk_03 == 1) {
        if (D_801C0068.unk_06 == 0) {
            func_800265F8(0, 0, arg0);
            if (flag) {
                func_80022E00(D_8006E4AC, 0xE4);
            }
            cs = (CoinState *)hud - 1;
            if (cs->credits[0] == 0) {
                if (cs->coins[0] == 0) {
                    if (t < 0x60 && arg0 == 0) {
                        for (i = 0; i < D_80172804; i++) {
                            func_8005018C(D_80179768 + 0x70, &hud->spr[i][D_80179770]);
                        }
                    }
                } else {
                    if (t < 0x60 && arg0 == 0) {
                        for (i = 0; i < D_80172804; i++) {
                            func_8005018C(D_80179768 + 0x70, &hud->spr[i][D_80179770]);
                        }
                    }
                }
            } else {
                if (arg0 == 0) {
                    for (i = 0; i < D_80172804; i++) {
                        func_8005018C(D_80179768 + 0x70, &hud->spr[i][D_80179770]);
                    }
                }
                if (t < 0x60 && arg0 == 0) {
                    (hud->spr[2] + D_80179770)->u0 = 0;
                    (hud->spr[2] + D_80179770)->v0 = 0xAB;
                    (hud->spr[2] + D_80179770)->w = 0x26;
                    (hud->spr[2] + D_80179770)->h = 0xC;
                    (hud->spr[2] + D_80179770)->x0 = 0x2B;
                    (hud->spr[2] + D_80179770)->y0 = 0xA8;
                    (hud->spr[3] + D_80179770)->u0 = 0xC0;
                    (hud->spr[3] + D_80179770)->v0 = 0xA8;
                    (hud->spr[3] + D_80179770)->w = 0x12;
                    (hud->spr[3] + D_80179770)->x0 = 0x5B;
                    (hud->spr[3] + D_80179770)->h = 0xC;
                    (hud->spr[3] + D_80179770)->y0 = 0xA8;
                    (hud->spr[4] + D_80179770)->u0 = 0xE8;
                    (hud->spr[4] + D_80179770)->v0 = 0xAB;
                    (hud->spr[4] + D_80179770)->w = 0x10;
                    (hud->spr[4] + D_80179770)->h = 0xC;
                    (hud->spr[4] + D_80179770)->x0 = 0x77;
                    (hud->spr[4] + D_80179770)->y0 = 0xAB;
                    (hud->spr[5] + D_80179770)->u0 = 0xC0;
                    (hud->spr[5] + D_80179770)->v0 = 0xB4;
                    (hud->spr[5] + D_80179770)->w = 0x14;
                    (hud->spr[5] + D_80179770)->x0 = 0x91;
                    (hud->spr[5] + D_80179770)->h = 0xC;
                    (hud->spr[5] + D_80179770)->y0 = 0xA8;
                    (hud->spr[6] + D_80179770)->u0 = 0x2A;
                    (hud->spr[6] + D_80179770)->v0 = 0xAB;
                    (hud->spr[6] + D_80179770)->w = 0x62;
                    (hud->spr[6] + D_80179770)->h = 0xC;
                    (hud->spr[6] + D_80179770)->x0 = 0xAD;
                    (hud->spr[6] + D_80179770)->y0 = 0xA8;
                    func_8005018C(D_80179768 + 0x70, &hud->spr[2][D_80179770]);
                    func_8005018C(D_80179768 + 0x70, &hud->spr[3][D_80179770]);
                    func_8005018C(D_80179768 + 0x70, &hud->spr[4][D_80179770]);
                    func_8005018C(D_80179768 + 0x70, &hud->spr[5][D_80179770]);
                    func_8005018C(D_80179768 + 0x70, &hud->spr[6][D_80179770]);
                }
            }
        }
    } else if (!flag) {
        mask = 0x200;
        if (arg0 != 0) {
            mask = 0x400;
        }
        if (!(D_801C1208 & mask)) {
            if (!(D_801C1208 & 0x800)) {
                if (t < 0x60) {
                    (hud[arg0].spr[0] + D_80179770)->u0 = 0;
                    (hud[arg0].spr[0] + D_80179770)->v0 = 0xC3;
                    (hud[arg0].spr[0] + D_80179770)->w = 0x5E;
                    (hud[arg0].spr[0] + D_80179770)->h = 0xC;
                    if (arg0 != 0) {
                        (hud[arg0].spr[0] + D_80179770)->x0 = 0xD5;
                        (hud[arg0].spr[0] + D_80179770)->y0 = 0x72;
                    } else {
                        (hud[arg0].spr[0] + D_80179770)->x0 = 9;
                        (hud[arg0].spr[0] + D_80179770)->y0 = 0x72;
                    }
                    func_8005018C(D_80179768 + 0x70, &hud[arg0].spr[0][D_80179770]);
                }
            } else {
                func_800265F8(0, 1, arg0);
                if (t < 0x60) {
                    cs = (CoinState *)hud - 1;
                    if (cs->credits[0] != 0) {
                        (hud[arg0].spr[0] + D_80179770)->u0 = 0;
                        (hud[arg0].spr[0] + D_80179770)->v0 = 0xAB;
                        (hud[arg0].spr[0] + D_80179770)->w = 0x26;
                        (hud[arg0].spr[0] + D_80179770)->h = 0xC;
                        (hud[arg0].spr[1] + D_80179770)->u0 = 0x2A;
                        (hud[arg0].spr[1] + D_80179770)->v0 = 0xAB;
                        (hud[arg0].spr[1] + D_80179770)->w = 0x62;
                        (hud[arg0].spr[1] + D_80179770)->h = 0xC;
                        if (arg0 != 0) {
                            (hud[arg0].spr[2] + D_80179770)->u0 = 0xC0;
                            (hud[arg0].spr[2] + D_80179770)->v0 = 0xB4;
                            (hud[arg0].spr[2] + D_80179770)->w = 0x14;
                            (hud[arg0].spr[2] + D_80179770)->h = 0xC;
                            (hud[arg0].spr[0] + D_80179770)->x0 = 0xE4;
                            (hud[arg0].spr[0] + D_80179770)->y0 = 0x68;
                            (hud[arg0].spr[1] + D_80179770)->x0 = 0xD3;
                            (hud[arg0].spr[1] + D_80179770)->y0 = 0x7C;
                            (hud[arg0].spr[2] + D_80179770)->x0 = 0x114;
                            (hud[arg0].spr[2] + D_80179770)->y0 = 0x68;
                        } else {
                            (hud[arg0].spr[2] + D_80179770)->u0 = 0xC0;
                            (hud[arg0].spr[2] + D_80179770)->v0 = 0xA8;
                            (hud[arg0].spr[2] + D_80179770)->w = 0x12;
                            (hud[arg0].spr[2] + D_80179770)->h = 0xC;
                            (hud[arg0].spr[0] + D_80179770)->x0 = 0x18;
                            (hud[arg0].spr[0] + D_80179770)->y0 = 0x68;
                            (hud[arg0].spr[1] + D_80179770)->x0 = 7;
                            (hud[arg0].spr[1] + D_80179770)->y0 = 0x7C;
                            (hud[arg0].spr[2] + D_80179770)->x0 = 0x48;
                            (hud[arg0].spr[2] + D_80179770)->y0 = 0x68;
                        }
                        func_8005018C(D_80179768 + 0x70, &hud[arg0].spr[0][D_80179770]);
                        func_8005018C(D_80179768 + 0x70, &hud[arg0].spr[1][D_80179770]);
                        func_8005018C(D_80179768 + 0x70, &hud[arg0].spr[2][D_80179770]);
                    } else {
                        for (i = 0; i < D_80172804; i++) {
                            func_8005018C(D_80179768 + 0x70, &hud[arg0].spr[i][D_80179770]);
                        }
                    }
                }
            }
        }
    }
}
