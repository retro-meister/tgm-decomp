#include "game.h"

typedef struct {
    SPRT spr[14][2];
} PlayerHud;

typedef struct {
    PlayerHud hud[2];
    DR_TPAGE tpage[2];
} HudPrims;

extern HudPrims D_80172394;
extern u8 *D_80179768;
extern u16 D_80172248;
extern s32 D_80172804;
extern char D_8006E4AC[];

void func_80022E00(char *str, s32 y);
void func_8005018C(u8 *ot, void *prim);
void func_800265F8(s32 arg0, s32 arg1, s32 arg2);

void func_80021910(s32 arg0) {
    s32 t = D_80172248 & 0x7F;
    s32 flag = D_801C1204 & 8;
    HudPrims *h = &D_80172394;
    CoinState *cs;
    s32 mask;
    s32 i;
    s32 other;

    if (D_801C0068.unk_03 == 1) {
        if (D_801C0068.unk_06 == 0) {
            func_800265F8(arg0, 0, arg0);
            if (flag) {
                func_80022E00(D_8006E4AC, 0xE4);
            }
            cs = (CoinState *)h - 1;
            if (cs->credits[arg0] == 0) {
                if (cs->coins[arg0] == 0) {
                    if (t < 0x60) {
                        other = !arg0;
                        if (cs->credits[other] == 0 && cs->coins[other] == 0) {
                            if (arg0 == 0) {
                                for (i = 0; i < D_80172804; i++) {
                                    func_8005018C(D_80179768 + 0x70, &h->hud[arg0].spr[i][D_80179770]);
                                }
                            }
                        } else {
                            if (arg0 != 0) {
                                for (i = 0; i < D_80172804; i++) {
                                    h->hud[arg0].spr[i][D_80179770].x0 += 0x5C;
                                }
                            } else {
                                for (i = 0; i < D_80172804; i++) {
                                    h->hud[arg0].spr[i][D_80179770].x0 -= 0x5C;
                                }
                            }
                            for (i = 0; i < D_80172804; i++) {
                                func_8005018C(D_80179768 + 0x70, &h->hud[arg0].spr[i][D_80179770]);
                            }
                        }
                    }
                } else if (t < 0x60) {
                    if (arg0 != 0) {
                        for (i = 0; i < D_80172804; i++) {
                            h->hud[arg0].spr[i][D_80179770].x0 += 0x5C;
                        }
                    } else {
                        for (i = 0; i < D_80172804; i++) {
                            h->hud[arg0].spr[i][D_80179770].x0 -= 0x5C;
                        }
                    }
                    for (i = 0; i < D_80172804; i++) {
                        func_8005018C(D_80179768 + 0x70, &h->hud[arg0].spr[i][D_80179770]);
                    }
                }
            } else {
                if (arg0 != 0) {
                    for (i = 0; i < D_80172804; i++) {
                        h->hud[arg0].spr[i][D_80179770].x0 += 0x5C;
                    }
                } else {
                    for (i = 0; i < D_80172804; i++) {
                        h->hud[arg0].spr[i][D_80179770].x0 -= 0x5C;
                    }
                }
                for (i = 0; i < D_80172804; i++) {
                    func_8005018C(D_80179768 + 0x70, &h->hud[arg0].spr[i][D_80179770]);
                }
                if (t < 0x60) {
                    (h->hud[arg0].spr[2] + D_80179770)->u0 = 0;
                    (h->hud[arg0].spr[2] + D_80179770)->v0 = 0xAB;
                    (h->hud[arg0].spr[2] + D_80179770)->w = 0x25;
                    (h->hud[arg0].spr[2] + D_80179770)->x0 = 0x7E;
                    (h->hud[arg0].spr[2] + D_80179770)->h = 0xC;
                    (h->hud[arg0].spr[2] + D_80179770)->y0 = 0xA2;
                    (h->hud[arg0].spr[3] + D_80179770)->u0 = 0x2A;
                    (h->hud[arg0].spr[3] + D_80179770)->v0 = 0xAB;
                    (h->hud[arg0].spr[3] + D_80179770)->w = 0x63;
                    (h->hud[arg0].spr[3] + D_80179770)->x0 = 0x6E;
                    (h->hud[arg0].spr[3] + D_80179770)->h = 0xC;
                    (h->hud[arg0].spr[3] + D_80179770)->y0 = 0xB2;
                    if (arg0 != 0) {
                        (h->hud[arg0].spr[4] + D_80179770)->u0 = 0xC0;
                        (h->hud[arg0].spr[4] + D_80179770)->v0 = 0xB4;
                        (h->hud[arg0].spr[4] + D_80179770)->w = 0x14;
                        (h->hud[arg0].spr[4] + D_80179770)->h = 0xC;
                        (h->hud[arg0].spr[4] + D_80179770)->x0 = 0x10F;
                        (h->hud[arg0].spr[4] + D_80179770)->y0 = 0xA2;
                        h->hud[arg0].spr[2][D_80179770].x0 += 0x5C;
                        h->hud[arg0].spr[3][D_80179770].x0 += 0x5C;
                    } else {
                        (h->hud[arg0].spr[4] + D_80179770)->u0 = 0xC0;
                        (h->hud[arg0].spr[4] + D_80179770)->v0 = 0xA8;
                        (h->hud[arg0].spr[4] + D_80179770)->w = 0x12;
                        (h->hud[arg0].spr[4] + D_80179770)->h = 0xC;
                        (h->hud[arg0].spr[4] + D_80179770)->x0 = 0x59;
                        (h->hud[arg0].spr[4] + D_80179770)->y0 = 0xA2;
                        h->hud[arg0].spr[2][D_80179770].x0 -= 0x5C;
                        h->hud[arg0].spr[3][D_80179770].x0 -= 0x5C;
                    }
                    func_8005018C(D_80179768 + 0x70, &h->hud[arg0].spr[2][D_80179770]);
                    func_8005018C(D_80179768 + 0x70, &h->hud[arg0].spr[3][D_80179770]);
                    func_8005018C(D_80179768 + 0x70, &h->hud[arg0].spr[4][D_80179770]);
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
                    (h->hud[arg0].spr[0] + D_80179770)->u0 = 0;
                    (h->hud[arg0].spr[0] + D_80179770)->v0 = 0xC3;
                    (h->hud[arg0].spr[0] + D_80179770)->w = 0x5E;
                    (h->hud[arg0].spr[0] + D_80179770)->h = 0xC;
                    if (arg0 != 0) {
                        (h->hud[arg0].spr[0] + D_80179770)->x0 = 0xD5;
                        (h->hud[arg0].spr[0] + D_80179770)->y0 = 0x72;
                    } else {
                        (h->hud[arg0].spr[0] + D_80179770)->x0 = 9;
                        (h->hud[arg0].spr[0] + D_80179770)->y0 = 0x72;
                    }
                    func_8005018C(D_80179768 + 0x70, &h->hud[arg0].spr[0][D_80179770]);
                }
            } else {
                func_800265F8(arg0, 1, arg0);
                if (t < 0x60) {
                    cs = (CoinState *)h - 1;
                    if (cs->credits[arg0] != 0) {
                        (h->hud[arg0].spr[0] + D_80179770)->u0 = 0;
                        (h->hud[arg0].spr[0] + D_80179770)->v0 = 0xAB;
                        (h->hud[arg0].spr[0] + D_80179770)->w = 0x25;
                        (h->hud[arg0].spr[0] + D_80179770)->h = 0xC;
                        (h->hud[arg0].spr[1] + D_80179770)->u0 = 0x2A;
                        (h->hud[arg0].spr[1] + D_80179770)->v0 = 0xAB;
                        (h->hud[arg0].spr[1] + D_80179770)->w = 0x63;
                        (h->hud[arg0].spr[1] + D_80179770)->h = 0xC;
                        if (arg0 != 0) {
                            (h->hud[arg0].spr[2] + D_80179770)->u0 = 0xC0;
                            (h->hud[arg0].spr[2] + D_80179770)->v0 = 0xB4;
                            (h->hud[arg0].spr[2] + D_80179770)->w = 0x14;
                            (h->hud[arg0].spr[2] + D_80179770)->h = 0xC;
                            (h->hud[arg0].spr[0] + D_80179770)->x0 = 0xE8;
                            (h->hud[arg0].spr[0] + D_80179770)->y0 = 0x68;
                            (h->hud[arg0].spr[1] + D_80179770)->x0 = 0xD7;
                            (h->hud[arg0].spr[1] + D_80179770)->y0 = 0x7C;
                            (h->hud[arg0].spr[2] + D_80179770)->x0 = 0x117;
                            (h->hud[arg0].spr[2] + D_80179770)->y0 = 0x68;
                        } else {
                            (h->hud[arg0].spr[2] + D_80179770)->u0 = 0xC0;
                            (h->hud[arg0].spr[2] + D_80179770)->v0 = 0xA8;
                            (h->hud[arg0].spr[2] + D_80179770)->w = 0x12;
                            (h->hud[arg0].spr[2] + D_80179770)->h = 0xC;
                            (h->hud[arg0].spr[0] + D_80179770)->x0 = 0x18;
                            (h->hud[arg0].spr[0] + D_80179770)->y0 = 0x68;
                            (h->hud[arg0].spr[1] + D_80179770)->x0 = 7;
                            (h->hud[arg0].spr[1] + D_80179770)->y0 = 0x7C;
                            (h->hud[arg0].spr[2] + D_80179770)->x0 = 0x47;
                            (h->hud[arg0].spr[2] + D_80179770)->y0 = 0x68;
                        }
                        func_8005018C(D_80179768 + 0x70, &h->hud[arg0].spr[0][D_80179770]);
                        func_8005018C(D_80179768 + 0x70, &h->hud[arg0].spr[1][D_80179770]);
                        func_8005018C(D_80179768 + 0x70, &h->hud[arg0].spr[2][D_80179770]);
                    } else {
                        for (i = 0; i < D_80172804; i++) {
                            func_8005018C(D_80179768 + 0x70, &h->hud[arg0].spr[i][D_80179770]);
                        }
                    }
                }
            }
        }
    }
}
