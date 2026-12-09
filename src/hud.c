#include "game.h"
s32 D_80172804;
HudPrims D_80172394;

u16 func_80051E10(s32 arg0);
s32 func_80051DCC(s32 arg0);
void func_80058A40(DR_TPAGE *p, s32 dfe, s32 dtd, s32 tpage);
void func_8004F724(s32 arg0);
extern u32 D_80176968;
extern u32 D_80176F10;
extern u8 *D_80179768;
extern s32 D_80179770;
u16 D_80172248;
u8 D_8017036C;
void func_8005018C(u8 *ot, void *prim);
void func_8004AD28(s32 x, s32 y, char *str, s32 arg3);

void func_80020F30(void);
void func_80022D74(s32 arg0);
void func_80022E00(char *str, s32 y);
void func_800265F8(s32 arg0, s32 arg1, s32 arg2);

u8 D_80072228[][2] = {
    { 0, 0x9F },
    { 0x0A, 0x9F },
    { 0x14, 0x9F },
    { 0x1E, 0x9F },
    { 0x28, 0x9F },
    { 0x32, 0x9F },
    { 0x3C, 0x9F },
    { 0x46, 0x9F },
    { 0x50, 0x9F },
    { 0x5A, 0x9F },
    { 0x64, 0x9F },
    { 0x6E, 0x9F },
    { 0x78, 0x9F },
    { 0, 0 },
};

void func_80020DCC(void) {
    s32 i;
    s32 j;
    HudPrims *h = &D_80172394;

    for (i = 7; i >= 0; i--) {
        D_801711D4->state[i] = 0;
    }
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 14; j++) {
            SPRT *s = h->hud[i].spr[j];

            func_80058934(s);
            func_8005881C(s, 0);
            s->r0 = 0x80;
            s->g0 = 0x80;
            s->b0 = 0x80;
            h->hud[i].spr[j][0].clut = func_80051E10(0);
            h->hud[i].spr[j][1] = h->hud[i].spr[j][0];
        }
    }
    func_80058A40(&h->tpage[0], 1, 0, func_80051DCC(0));
    h->tpage[1] = h->tpage[0];
    while (1) {
        func_80020F30();
        func_8004F724(1);
    }
}

void func_80020F30(void) {
    HudPrims *p = &D_80172394;
    SysConfig *s = &D_801C0068;

    if (s->unk_06 == 0) {
        if (!(D_80176968 & 0x80000)) {
            if (s) {
                func_80022D74(0);
            } else {
                func_80022D74(0);
            }
        }
        if (!(D_80176F10 & 0x80000)) {
            func_80022D74(1);
        }
        func_8005018C(D_80179768 + 0x70, &p->tpage[D_80179770]);
    }
}

void func_80020FD0(s32 arg0) {
    s32 t = D_80172248 & 0x7F;
    s32 flag = D_801C1204 & 8;
    s32 mask;
    PlayerHud *hud = D_80172394.hud;

    if (D_801C0068.unk_03 == 1) {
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
            if (flag) {
                func_80022E00("", 0xE4);
            }
            if (arg0 == 0 && t < 0x60) {
                if (D_80172248 & 0x80) {
                    (hud[arg0].spr[0] + D_80179770)->u0 = 0;
                    (hud[arg0].spr[0] + D_80179770)->v0 = 0x90;
                    (hud[arg0].spr[0] + D_80179770)->w = 0x4C;
                    (hud[arg0].spr[0] + D_80179770)->h = 0xF;
                    (hud[arg0].spr[0] + D_80179770)->x0 = 0x7A;
                    (hud[arg0].spr[0] + D_80179770)->y0 = 0xA7;
                    func_8005018C(D_80179768 + 0x70, &hud[arg0].spr[0][D_80179770]);
                } else {
                    (hud[arg0].spr[2] + D_80179770)->u0 = 0;
                    (hud[arg0].spr[2] + D_80179770)->v0 = 0xAB;
                    (hud[arg0].spr[2] + D_80179770)->w = 0x26;
                    (hud[arg0].spr[2] + D_80179770)->h = 0xC;
                    (hud[arg0].spr[2] + D_80179770)->x0 = 0x2B;
                    (hud[arg0].spr[2] + D_80179770)->y0 = 0xA8;
                    (hud[arg0].spr[3] + D_80179770)->u0 = 0xC0;
                    (hud[arg0].spr[3] + D_80179770)->v0 = 0xA8;
                    (hud[arg0].spr[3] + D_80179770)->w = 0x12;
                    (hud[arg0].spr[3] + D_80179770)->x0 = 0x5B;
                    (hud[arg0].spr[3] + D_80179770)->h = 0xC;
                    (hud[arg0].spr[3] + D_80179770)->y0 = 0xA8;
                    (hud[arg0].spr[4] + D_80179770)->u0 = 0xE8;
                    (hud[arg0].spr[4] + D_80179770)->v0 = 0xAB;
                    (hud[arg0].spr[4] + D_80179770)->w = 0x10;
                    (hud[arg0].spr[4] + D_80179770)->h = 0xC;
                    (hud[arg0].spr[4] + D_80179770)->x0 = 0x77;
                    (hud[arg0].spr[4] + D_80179770)->y0 = 0xAB;
                    (hud[arg0].spr[5] + D_80179770)->u0 = 0xC0;
                    (hud[arg0].spr[5] + D_80179770)->v0 = 0xB4;
                    (hud[arg0].spr[5] + D_80179770)->w = 0x14;
                    (hud[arg0].spr[5] + D_80179770)->x0 = 0x91;
                    (hud[arg0].spr[5] + D_80179770)->h = 0xC;
                    (hud[arg0].spr[5] + D_80179770)->y0 = 0xA8;
                    (hud[arg0].spr[6] + D_80179770)->u0 = 0x2C;
                    (hud[arg0].spr[6] + D_80179770)->v0 = 0xAB;
                    (hud[arg0].spr[6] + D_80179770)->w = 0x62;
                    (hud[arg0].spr[6] + D_80179770)->h = 0xC;
                    (hud[arg0].spr[6] + D_80179770)->x0 = 0xAD;
                    (hud[arg0].spr[6] + D_80179770)->y0 = 0xA8;
                    func_8005018C(D_80179768 + 0x70, &hud[arg0].spr[2][D_80179770]);
                    func_8005018C(D_80179768 + 0x70, &hud[arg0].spr[3][D_80179770]);
                    func_8005018C(D_80179768 + 0x70, &hud[arg0].spr[4][D_80179770]);
                    func_8005018C(D_80179768 + 0x70, &hud[arg0].spr[5][D_80179770]);
                    func_8005018C(D_80179768 + 0x70, &hud[arg0].spr[6][D_80179770]);
                }
            }
        }
    } else if (!flag) {
        mask = 0x200;
        if (arg0 != 0) {
            mask = 0x400;
        }
        if (!(D_801C1208 & mask)) {
            if (!(D_801C1208 & 0x800) || D_8017036C != 0) {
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
            } else if (t < 0x60) {
                if (D_80172248 & 0x80) {
                    (hud[arg0].spr[0] + D_80179770)->u0 = 0;
                    (hud[arg0].spr[0] + D_80179770)->v0 = 0x90;
                    (hud[arg0].spr[0] + D_80179770)->w = 0x4C;
                    (hud[arg0].spr[0] + D_80179770)->h = 0xF;
                    if (arg0 != 0) {
                        (hud[arg0].spr[0] + D_80179770)->x0 = 0xDE;
                        (hud[arg0].spr[0] + D_80179770)->y0 = 0x72;
                    } else {
                        (hud[arg0].spr[0] + D_80179770)->x0 = 0x12;
                        (hud[arg0].spr[0] + D_80179770)->y0 = 0x72;
                    }
                    func_8005018C(D_80179768 + 0x70, &hud[arg0].spr[0][D_80179770]);
                } else {
                    (hud[arg0].spr[2] + D_80179770)->u0 = 0;
                    (hud[arg0].spr[2] + D_80179770)->v0 = 0xAB;
                    (hud[arg0].spr[2] + D_80179770)->w = 0x25;
                    (hud[arg0].spr[2] + D_80179770)->x0 = 0x7E;
                    (hud[arg0].spr[2] + D_80179770)->y0 = 0x6C;
                    (hud[arg0].spr[2] + D_80179770)->h = 0xC;
                    (hud[arg0].spr[3] + D_80179770)->u0 = 0x2A;
                    (hud[arg0].spr[3] + D_80179770)->v0 = 0xAB;
                    (hud[arg0].spr[3] + D_80179770)->w = 0x63;
                    (hud[arg0].spr[3] + D_80179770)->h = 0xC;
                    (hud[arg0].spr[3] + D_80179770)->x0 = 0x6E;
                    (hud[arg0].spr[3] + D_80179770)->y0 = 0x7C;
                    if (arg0 != 0) {
                        (hud[arg0].spr[4] + D_80179770)->u0 = 0xC0;
                        (hud[arg0].spr[4] + D_80179770)->v0 = 0xB4;
                        (hud[arg0].spr[4] + D_80179770)->w = 0x14;
                        (hud[arg0].spr[4] + D_80179770)->h = 0xC;
                        (hud[arg0].spr[2] + D_80179770)->x0 = 0xE8;
                        (hud[arg0].spr[2] + D_80179770)->y0 = 0x68;
                        (hud[arg0].spr[3] + D_80179770)->x0 = 0xD7;
                        (hud[arg0].spr[3] + D_80179770)->y0 = 0x7C;
                        (hud[arg0].spr[4] + D_80179770)->x0 = 0x117;
                        (hud[arg0].spr[4] + D_80179770)->y0 = 0x68;
                    } else {
                        (hud[arg0].spr[4] + D_80179770)->u0 = 0xC0;
                        (hud[arg0].spr[4] + D_80179770)->v0 = 0xA8;
                        (hud[arg0].spr[4] + D_80179770)->w = 0x12;
                        (hud[arg0].spr[4] + D_80179770)->h = 0xC;
                        (hud[arg0].spr[2] + D_80179770)->x0 = 0x18;
                        (hud[arg0].spr[2] + D_80179770)->y0 = 0x68;
                        (hud[arg0].spr[3] + D_80179770)->x0 = 7;
                        (hud[arg0].spr[3] + D_80179770)->y0 = 0x7C;
                        (hud[arg0].spr[4] + D_80179770)->x0 = 0x47;
                        (hud[arg0].spr[4] + D_80179770)->y0 = 0x68;
                    }
                    func_8005018C(D_80179768 + 0x70, &hud[arg0].spr[2][D_80179770]);
                    func_8005018C(D_80179768 + 0x70, &hud[arg0].spr[3][D_80179770]);
                    func_8005018C(D_80179768 + 0x70, &hud[arg0].spr[4][D_80179770]);
                }
            }
        }
    }
}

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
                func_80022E00("", 0xE4);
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

void func_800224A4(s32 arg0) {
    s32 t = D_80172248 & 0x7F;
    s32 flag = (D_801C1204 >> 3) & 1;
    PlayerHud *hud = D_80172394.hud;
    CoinState *cs;
    s32 mask;
    s32 i;

    if (D_801C0068.unk_03 == 1) {
        if (D_801C0068.unk_06 == 0) {
            func_800265F8(0, 0, arg0);
            if (flag) {
                func_80022E00("", 0xE4);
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

void func_80022D74(s32 arg0) {
    if ((D_801859F0 & 0x1F) == 0x11) {
        func_80020FD0(arg0);
        return;
    }
    switch ((D_801859F0 >> 8) & 3) {
    case 0:
    case 2:
        func_800224A4(arg0);
        break;
    case 1:
        func_80021910(arg0);
        break;
    }
}

void func_80022E00(char *str, s32 y) {
    s32 len = strlen(str);

    func_8004AD28(440 - (len >> 1) * 8 - (len % 2) * 4, y, str, 6);
}

void func_80022E70(s32 arg0, s32 arg1, s32 arg2) {
    HudPrims *h = &D_80172394;
    CoinState *cs;
    s32 n;
    s32 i;

    switch (D_801859F0 & 0x1F) {
    case 0:
    case 1:
        cs = (CoinState *)h - 1;
        if (cs->credits[arg0] == 0 && cs->coins[arg0] == 0) {
            D_80172804 = 1;
            if (arg1 != 0) {
                if (arg2 != 0) {
                    (h->hud[arg2].spr[0] + D_80179770)->x0 = 0xD9;
                    (h->hud[arg2].spr[0] + D_80179770)->y0 = 0x72;
                } else {
                    (h->hud[arg2].spr[0] + D_80179770)->x0 = 0xD;
                    (h->hud[arg2].spr[0] + D_80179770)->y0 = 0x72;
                }
            } else {
                (h->hud[arg2].spr[0] + D_80179770)->x0 = 0x75;
                (h->hud[arg2].spr[0] + D_80179770)->y0 = 0xA8;
            }
            (h->hud[arg2].spr[0] + D_80179770)->u0 = 0;
            (h->hud[arg2].spr[0] + D_80179770)->v0 = 0x84;
            (h->hud[arg2].spr[0] + D_80179770)->w = 0x57;
            (h->hud[arg2].spr[0] + D_80179770)->h = 0xC;
            break;
        }
        if (D_80172378.credits[arg0] == 1) {
            D_80172804 = 2;
            if (arg1 != 0) {
                if (arg2 != 0) {
                    (h->hud[arg2].spr[0] + D_80179770)->x0 = 0x74;
                    (h->hud[arg2].spr[0] + D_80179770)->y0 = 0xD6;
                    (h->hud[arg2].spr[1] + D_80179770)->x0 = 0xC3;
                    (h->hud[arg2].spr[1] + D_80179770)->y0 = 0xD6;
                } else {
                    (h->hud[arg2].spr[0] + D_80179770)->x0 = 0x74;
                    (h->hud[arg2].spr[0] + D_80179770)->y0 = 0xD6;
                    (h->hud[arg2].spr[1] + D_80179770)->x0 = 0xC3;
                    (h->hud[arg2].spr[1] + D_80179770)->y0 = 0xD6;
                }
            } else {
                (h->hud[arg2].spr[0] + D_80179770)->x0 = 0x74;
                (h->hud[arg2].spr[0] + D_80179770)->y0 = 0xD6;
                (h->hud[arg2].spr[1] + D_80179770)->x0 = 0xC3;
                (h->hud[arg2].spr[1] + D_80179770)->y0 = 0xD6;
            }
            (h->hud[arg2].spr[0] + D_80179770)->u0 = 0xC0;
            (h->hud[arg2].spr[0] + D_80179770)->v0 = 0x84;
            (h->hud[arg2].spr[0] + D_80179770)->w = 0x38;
            (h->hud[arg2].spr[0] + D_80179770)->h = 0xC;
            (h->hud[arg2].spr[1] + D_80179770)->u0 = D_80072228[D_80172378.credits[arg0]][0];
            (h->hud[arg2].spr[1] + D_80179770)->v0 = D_80072228[D_80172378.credits[arg0]][1];
            (h->hud[arg2].spr[1] + D_80179770)->w = 0xA;
            (h->hud[arg2].spr[1] + D_80179770)->h = 0xC;
        } else {
            D_80172804 = 2;
            if (arg1 != 0) {
                if (arg2 != 0) {
                    (h->hud[arg2].spr[0] + D_80179770)->x0 = 0x74;
                    (h->hud[arg2].spr[0] + D_80179770)->y0 = 0xD6;
                    (h->hud[arg2].spr[1] + D_80179770)->x0 = 0xC3;
                    (h->hud[arg2].spr[1] + D_80179770)->y0 = 0xD6;
                } else {
                    (h->hud[arg2].spr[0] + D_80179770)->x0 = 0x74;
                    (h->hud[arg2].spr[0] + D_80179770)->y0 = 0xD6;
                    (h->hud[arg2].spr[1] + D_80179770)->x0 = 0xC3;
                    (h->hud[arg2].spr[1] + D_80179770)->y0 = 0xD6;
                }
            } else {
                (h->hud[arg2].spr[0] + D_80179770)->x0 = 0x74;
                (h->hud[arg2].spr[0] + D_80179770)->y0 = 0xD6;
                (h->hud[arg2].spr[1] + D_80179770)->x0 = 0xC3;
                (h->hud[arg2].spr[1] + D_80179770)->y0 = 0xD6;
            }
            (h->hud[arg2].spr[0] + D_80179770)->u0 = 0x64;
            (h->hud[arg2].spr[0] + D_80179770)->v0 = 0x84;
            (h->hud[arg2].spr[0] + D_80179770)->w = 0x41;
            (h->hud[arg2].spr[0] + D_80179770)->h = 0xC;
            (h->hud[arg2].spr[1] + D_80179770)->u0 = D_80072228[D_80172378.credits[arg0]][0];
            (h->hud[arg2].spr[1] + D_80179770)->v0 = D_80072228[D_80172378.credits[arg0]][1];
            (h->hud[arg2].spr[1] + D_80179770)->w = 0xA;
            (h->hud[arg2].spr[1] + D_80179770)->h = 0xC;
        }
        break;
    case 2:
        if (arg1 != 0) {
            cs = (CoinState *)h - 1;
            n = cs->coins[arg0] & 1;
            if (cs->coins[arg0] == 0) {
                D_80172804 = 3;
                if (arg2 != 0) {
                    (h->hud[arg2].spr[0] + D_80179770)->x0 = 0xEC;
                    (h->hud[arg2].spr[0] + D_80179770)->y0 = 0x63;
                    (h->hud[arg2].spr[1] + D_80179770)->x0 = 0xFF;
                    (h->hud[arg2].spr[1] + D_80179770)->y0 = 0x72;
                    (h->hud[arg2].spr[2] + D_80179770)->x0 = 0xED;
                    (h->hud[arg2].spr[2] + D_80179770)->y0 = 0x82;
                } else {
                    (h->hud[arg2].spr[0] + D_80179770)->x0 = 0x20;
                    (h->hud[arg2].spr[0] + D_80179770)->y0 = 0x64;
                    (h->hud[arg2].spr[1] + D_80179770)->x0 = 0x33;
                    (h->hud[arg2].spr[1] + D_80179770)->y0 = 0x73;
                    (h->hud[arg2].spr[2] + D_80179770)->x0 = 0x21;
                    (h->hud[arg2].spr[2] + D_80179770)->y0 = 0x83;
                }
                (h->hud[arg2].spr[0] + D_80179770)->u0 = 0;
                (h->hud[arg2].spr[0] + D_80179770)->v0 = 0x84;
                (h->hud[arg2].spr[0] + D_80179770)->w = 0x30;
                (h->hud[arg2].spr[0] + D_80179770)->h = 0xC;
                (h->hud[arg2].spr[1] + D_80179770)->u0 = D_80072228[2][0];
                (h->hud[arg2].spr[1] + D_80179770)->v0 = D_80072228[2][1];
                (h->hud[arg2].spr[1] + D_80179770)->w = 0xA;
                (h->hud[arg2].spr[1] + D_80179770)->h = 0xC;
                (h->hud[arg2].spr[2] + D_80179770)->u0 = 0xC0;
                (h->hud[arg2].spr[2] + D_80179770)->v0 = 0x90;
                (h->hud[arg2].spr[2] + D_80179770)->w = 0x2F;
                (h->hud[arg2].spr[2] + D_80179770)->h = 0xC;
                break;
            }
            n = 2 - n;
            if (n == 0) {
                D_80172804 = 3;
                if (arg2 != 0) {
                    (h->hud[arg2].spr[0] + D_80179770)->x0 = 0xEC;
                    (h->hud[arg2].spr[0] + D_80179770)->y0 = 0x63;
                    (h->hud[arg2].spr[1] + D_80179770)->x0 = 0xFF;
                    (h->hud[arg2].spr[1] + D_80179770)->y0 = 0x72;
                    (h->hud[arg2].spr[2] + D_80179770)->x0 = 0xED;
                    (h->hud[arg2].spr[2] + D_80179770)->y0 = 0x82;
                } else {
                    (h->hud[arg2].spr[0] + D_80179770)->x0 = 0x20;
                    (h->hud[arg2].spr[0] + D_80179770)->y0 = 0x63;
                    (h->hud[arg2].spr[1] + D_80179770)->x0 = 0x33;
                    (h->hud[arg2].spr[1] + D_80179770)->y0 = 0x72;
                    (h->hud[arg2].spr[2] + D_80179770)->x0 = 0x21;
                    (h->hud[arg2].spr[2] + D_80179770)->y0 = 0x82;
                }
                (h->hud[arg2].spr[0] + D_80179770)->u0 = 0;
                (h->hud[arg2].spr[0] + D_80179770)->v0 = 0x84;
                (h->hud[arg2].spr[0] + D_80179770)->w = 0x30;
                (h->hud[arg2].spr[0] + D_80179770)->h = 0xC;
                (h->hud[arg2].spr[1] + D_80179770)->u0 = D_80072228[2][0];
                (h->hud[arg2].spr[1] + D_80179770)->v0 = D_80072228[2][1];
                (h->hud[arg2].spr[1] + D_80179770)->w = 0xA;
                (h->hud[arg2].spr[1] + D_80179770)->h = 0xC;
                (h->hud[arg2].spr[2] + D_80179770)->u0 = 0xC0;
                (h->hud[arg2].spr[2] + D_80179770)->v0 = 0x90;
                (h->hud[arg2].spr[2] + D_80179770)->w = 0x2F;
                (h->hud[arg2].spr[2] + D_80179770)->h = 0xC;
            } else if (n == 1) {
                D_80172804 = 4;
                if (arg2 != 0) {
                    (h->hud[arg2].spr[0] + D_80179770)->x0 = 0xEC;
                    (h->hud[arg2].spr[0] + D_80179770)->y0 = 0x63;
                    (h->hud[arg2].spr[1] + D_80179770)->x0 = 0xFF;
                    (h->hud[arg2].spr[1] + D_80179770)->y0 = 0x72;
                    (h->hud[arg2].spr[2] + D_80179770)->x0 = 0xD8;
                    (h->hud[arg2].spr[2] + D_80179770)->y0 = 0x82;
                    (h->hud[arg2].spr[3] + D_80179770)->x0 = 0x10B;
                    (h->hud[arg2].spr[3] + D_80179770)->y0 = 0x82;
                } else {
                    (h->hud[arg2].spr[0] + D_80179770)->x0 = 0x20;
                    (h->hud[arg2].spr[0] + D_80179770)->y0 = 0x63;
                    (h->hud[arg2].spr[1] + D_80179770)->x0 = 0x33;
                    (h->hud[arg2].spr[1] + D_80179770)->y0 = 0x72;
                    (h->hud[arg2].spr[2] + D_80179770)->x0 = 0xC;
                    (h->hud[arg2].spr[2] + D_80179770)->y0 = 0x82;
                    (h->hud[arg2].spr[3] + D_80179770)->x0 = 0x3F;
                    (h->hud[arg2].spr[3] + D_80179770)->y0 = 0x82;
                }
                (h->hud[arg2].spr[0] + D_80179770)->u0 = 0;
                (h->hud[arg2].spr[0] + D_80179770)->v0 = 0x84;
                (h->hud[arg2].spr[0] + D_80179770)->w = 0x30;
                (h->hud[arg2].spr[0] + D_80179770)->h = 0xC;
                (h->hud[arg2].spr[1] + D_80179770)->u0 = D_80072228[1][0];
                (h->hud[arg2].spr[1] + D_80179770)->v0 = D_80072228[1][1];
                (h->hud[arg2].spr[1] + D_80179770)->w = 0xA;
                (h->hud[arg2].spr[1] + D_80179770)->h = 0xC;
                (h->hud[arg2].spr[2] + D_80179770)->u0 = 0x64;
                (h->hud[arg2].spr[2] + D_80179770)->v0 = 0x90;
                (h->hud[arg2].spr[2] + D_80179770)->w = 0x29;
                (h->hud[arg2].spr[2] + D_80179770)->h = 0xC;
                (h->hud[arg2].spr[3] + D_80179770)->u0 = 0xC0;
                (h->hud[arg2].spr[3] + D_80179770)->v0 = 0x9C;
                (h->hud[arg2].spr[3] + D_80179770)->w = 0x26;
                (h->hud[arg2].spr[3] + D_80179770)->h = 0xC;
            } else {
                D_80172804 = 4;
                if (arg2 != 0) {
                    (h->hud[arg2].spr[0] + D_80179770)->x0 = 0xEC;
                    (h->hud[arg2].spr[0] + D_80179770)->y0 = 0x63;
                    (h->hud[arg2].spr[1] + D_80179770)->x0 = 0xFF;
                    (h->hud[arg2].spr[1] + D_80179770)->y0 = 0x72;
                    (h->hud[arg2].spr[2] + D_80179770)->x0 = 0xD6;
                    (h->hud[arg2].spr[2] + D_80179770)->y0 = 0x82;
                    (h->hud[arg2].spr[3] + D_80179770)->x0 = 0x109;
                    (h->hud[arg2].spr[3] + D_80179770)->y0 = 0x82;
                } else {
                    (h->hud[arg2].spr[0] + D_80179770)->x0 = 0x20;
                    (h->hud[arg2].spr[0] + D_80179770)->y0 = 0x63;
                    (h->hud[arg2].spr[1] + D_80179770)->x0 = 0x33;
                    (h->hud[arg2].spr[1] + D_80179770)->y0 = 0x72;
                    (h->hud[arg2].spr[2] + D_80179770)->x0 = 8;
                    (h->hud[arg2].spr[2] + D_80179770)->y0 = 0x82;
                    (h->hud[arg2].spr[3] + D_80179770)->x0 = 0x3B;
                    (h->hud[arg2].spr[3] + D_80179770)->y0 = 0x82;
                }
                (h->hud[arg2].spr[0] + D_80179770)->u0 = 0;
                (h->hud[arg2].spr[0] + D_80179770)->v0 = 0x84;
                (h->hud[arg2].spr[0] + D_80179770)->w = 0x30;
                (h->hud[arg2].spr[0] + D_80179770)->h = 0xC;
                (h->hud[arg2].spr[1] + D_80179770)->u0 = D_80072228[n][0];
                (h->hud[arg2].spr[1] + D_80179770)->v0 = D_80072228[n][1];
                (h->hud[arg2].spr[1] + D_80179770)->w = 0xA;
                (h->hud[arg2].spr[1] + D_80179770)->h = 0xC;
                (h->hud[arg2].spr[2] + D_80179770)->u0 = 0x64;
                (h->hud[arg2].spr[2] + D_80179770)->v0 = 0x90;
                (h->hud[arg2].spr[2] + D_80179770)->w = 0x29;
                (h->hud[arg2].spr[2] + D_80179770)->h = 0xC;
                (h->hud[arg2].spr[3] + D_80179770)->u0 = 0xC0;
                (h->hud[arg2].spr[3] + D_80179770)->v0 = 0x90;
                (h->hud[arg2].spr[3] + D_80179770)->w = 0x2F;
                (h->hud[arg2].spr[3] + D_80179770)->h = 0xC;
            }
            break;
        }
        cs = (CoinState *)h - 1;
        n = cs->coins[arg0] & 1;
        if (cs->credits[arg0] == 0 && cs->coins[arg0] == 0) {
            D_80172804 = 3;
            (h->hud[arg2].spr[0] + D_80179770)->x0 = 0x67;
            (h->hud[arg2].spr[0] + D_80179770)->y0 = 0xA8;
            (h->hud[arg2].spr[1] + D_80179770)->x0 = 0x9D;
            (h->hud[arg2].spr[1] + D_80179770)->y0 = 0xA8;
            (h->hud[arg2].spr[2] + D_80179770)->x0 = 0xAF;
            (h->hud[arg2].spr[2] + D_80179770)->y0 = 0xA8;
            (h->hud[arg2].spr[0] + D_80179770)->u0 = 0;
            (h->hud[arg2].spr[0] + D_80179770)->v0 = 0x84;
            (h->hud[arg2].spr[0] + D_80179770)->w = 0x30;
            (h->hud[arg2].spr[0] + D_80179770)->h = 0xC;
            (h->hud[arg2].spr[1] + D_80179770)->u0 = D_80072228[2][0];
            (h->hud[arg2].spr[1] + D_80179770)->v0 = D_80072228[2][1];
            (h->hud[arg2].spr[1] + D_80179770)->w = 0xA;
            (h->hud[arg2].spr[1] + D_80179770)->h = 0xC;
            (h->hud[arg2].spr[2] + D_80179770)->u0 = 0xC0;
            (h->hud[arg2].spr[2] + D_80179770)->v0 = 0x90;
            (h->hud[arg2].spr[2] + D_80179770)->w = 0x2F;
            (h->hud[arg2].spr[2] + D_80179770)->h = 0xC;
            break;
        }
        if (D_80172378.credits[arg0] < 2) {
            D_80172804 = 7;
            (h->hud[arg2].spr[7] + D_80179770)->x0 = 0x5C;
            (h->hud[arg2].spr[7] + D_80179770)->y0 = 0xD6;
            (h->hud[arg2].spr[8] + D_80179770)->x0 = 0xA5;
            (h->hud[arg2].spr[8] + D_80179770)->y0 = 0xD6;
            (h->hud[arg2].spr[9] + D_80179770)->x0 = 0xB4;
            (h->hud[arg2].spr[9] + D_80179770)->y0 = 0xD6;
            (h->hud[arg2].spr[10] + D_80179770)->x0 = 0xC0;
            (h->hud[arg2].spr[10] + D_80179770)->y0 = 0xD6;
            (h->hud[arg2].spr[11] + D_80179770)->x0 = 0xCC;
            (h->hud[arg2].spr[11] + D_80179770)->y0 = 0xD6;
            (h->hud[arg2].spr[12] + D_80179770)->x0 = 0xD8;
            (h->hud[arg2].spr[12] + D_80179770)->y0 = 0xD6;
            (h->hud[arg2].spr[13] + D_80179770)->x0 = 0xE4;
            (h->hud[arg2].spr[13] + D_80179770)->y0 = 0xD6;
            (h->hud[arg2].spr[7] + D_80179770)->u0 = 0xC0;
            (h->hud[arg2].spr[7] + D_80179770)->v0 = 0x84;
            (h->hud[arg2].spr[7] + D_80179770)->w = 0x38;
            (h->hud[arg2].spr[7] + D_80179770)->h = 0xC;
            (h->hud[arg2].spr[8] + D_80179770)->u0 = D_80072228[D_80172378.credits[arg0]][0];
            (h->hud[arg2].spr[8] + D_80179770)->v0 = D_80072228[D_80172378.credits[arg0]][1];
            (h->hud[arg2].spr[8] + D_80179770)->w = 0xA;
            (h->hud[arg2].spr[8] + D_80179770)->h = 0xC;
            (h->hud[arg2].spr[9] + D_80179770)->u0 = D_80072228[11][0];
            (h->hud[arg2].spr[9] + D_80179770)->v0 = D_80072228[11][1];
            (h->hud[arg2].spr[9] + D_80179770)->w = 0xA;
            (h->hud[arg2].spr[9] + D_80179770)->h = 0xC;
            (h->hud[arg2].spr[10] + D_80179770)->u0 = D_80072228[D_80172378.coins[arg0] & 1][0];
            (h->hud[arg2].spr[10] + D_80179770)->v0 = D_80072228[D_80172378.coins[arg0] & 1][1];
            (h->hud[arg2].spr[10] + D_80179770)->w = 0xA;
            (h->hud[arg2].spr[10] + D_80179770)->h = 0xC;
            (h->hud[arg2].spr[11] + D_80179770)->u0 = D_80072228[10][0];
            (h->hud[arg2].spr[11] + D_80179770)->v0 = D_80072228[10][1];
            (h->hud[arg2].spr[11] + D_80179770)->w = 0xA;
            (h->hud[arg2].spr[11] + D_80179770)->h = 0xC;
            (h->hud[arg2].spr[12] + D_80179770)->u0 = D_80072228[2][0];
            (h->hud[arg2].spr[12] + D_80179770)->v0 = D_80072228[2][1];
            (h->hud[arg2].spr[12] + D_80179770)->w = 0xA;
            (h->hud[arg2].spr[12] + D_80179770)->h = 0xC;
            (h->hud[arg2].spr[13] + D_80179770)->u0 = D_80072228[12][0];
            (h->hud[arg2].spr[13] + D_80179770)->v0 = D_80072228[12][1];
            (h->hud[arg2].spr[13] + D_80179770)->w = 0xA;
            (h->hud[arg2].spr[13] + D_80179770)->h = 0xC;
        } else if (D_80172378.credits[arg0] == 9) {
            D_80172804 = 2;
            (h->hud[arg2].spr[7] + D_80179770)->x0 = 0x5C;
            (h->hud[arg2].spr[7] + D_80179770)->y0 = 0xD6;
            (h->hud[arg2].spr[8] + D_80179770)->x0 = 0xA5;
            (h->hud[arg2].spr[8] + D_80179770)->y0 = 0xD6;
            (h->hud[arg2].spr[7] + D_80179770)->u0 = 0x64;
            (h->hud[arg2].spr[7] + D_80179770)->v0 = 0x84;
            (h->hud[arg2].spr[7] + D_80179770)->w = 0x41;
            (h->hud[arg2].spr[7] + D_80179770)->h = 0xC;
            (h->hud[arg2].spr[8] + D_80179770)->u0 = D_80072228[D_80172378.credits[arg0]][0];
            (h->hud[arg2].spr[8] + D_80179770)->v0 = D_80072228[D_80172378.credits[arg0]][1];
            (h->hud[arg2].spr[8] + D_80179770)->w = 0xA;
            (h->hud[arg2].spr[8] + D_80179770)->h = 0xC;
        } else {
            D_80172804 = 7;
            (h->hud[arg2].spr[7] + D_80179770)->x0 = 0x5C;
            (h->hud[arg2].spr[7] + D_80179770)->y0 = 0xD6;
            (h->hud[arg2].spr[8] + D_80179770)->x0 = 0xA5;
            (h->hud[arg2].spr[8] + D_80179770)->y0 = 0xD6;
            (h->hud[arg2].spr[9] + D_80179770)->x0 = 0xB4;
            (h->hud[arg2].spr[9] + D_80179770)->y0 = 0xD6;
            (h->hud[arg2].spr[10] + D_80179770)->x0 = 0xC0;
            (h->hud[arg2].spr[10] + D_80179770)->y0 = 0xD6;
            (h->hud[arg2].spr[11] + D_80179770)->x0 = 0xCC;
            (h->hud[arg2].spr[11] + D_80179770)->y0 = 0xD6;
            (h->hud[arg2].spr[12] + D_80179770)->x0 = 0xD8;
            (h->hud[arg2].spr[12] + D_80179770)->y0 = 0xD6;
            (h->hud[arg2].spr[13] + D_80179770)->x0 = 0xE4;
            (h->hud[arg2].spr[13] + D_80179770)->y0 = 0xD6;
            (h->hud[arg2].spr[7] + D_80179770)->u0 = 0x64;
            (h->hud[arg2].spr[7] + D_80179770)->v0 = 0x84;
            (h->hud[arg2].spr[7] + D_80179770)->w = 0x41;
            (h->hud[arg2].spr[7] + D_80179770)->h = 0xC;
            (h->hud[arg2].spr[8] + D_80179770)->u0 = D_80072228[D_80172378.credits[arg0]][0];
            (h->hud[arg2].spr[8] + D_80179770)->v0 = D_80072228[D_80172378.credits[arg0]][1];
            (h->hud[arg2].spr[8] + D_80179770)->w = 0xA;
            (h->hud[arg2].spr[8] + D_80179770)->h = 0xC;
            (h->hud[arg2].spr[9] + D_80179770)->u0 = D_80072228[11][0];
            (h->hud[arg2].spr[9] + D_80179770)->v0 = D_80072228[11][1];
            (h->hud[arg2].spr[9] + D_80179770)->w = 0xA;
            (h->hud[arg2].spr[9] + D_80179770)->h = 0xC;
            (h->hud[arg2].spr[10] + D_80179770)->u0 = D_80072228[D_80172378.coins[arg0] & 1][0];
            (h->hud[arg2].spr[10] + D_80179770)->v0 = D_80072228[D_80172378.coins[arg0] & 1][1];
            (h->hud[arg2].spr[10] + D_80179770)->w = 0xA;
            (h->hud[arg2].spr[10] + D_80179770)->h = 0xC;
            (h->hud[arg2].spr[11] + D_80179770)->u0 = D_80072228[10][0];
            (h->hud[arg2].spr[11] + D_80179770)->v0 = D_80072228[10][1];
            (h->hud[arg2].spr[11] + D_80179770)->w = 0xA;
            (h->hud[arg2].spr[11] + D_80179770)->h = 0xC;
            (h->hud[arg2].spr[12] + D_80179770)->u0 = D_80072228[2][0];
            (h->hud[arg2].spr[12] + D_80179770)->v0 = D_80072228[2][1];
            (h->hud[arg2].spr[12] + D_80179770)->w = 0xA;
            (h->hud[arg2].spr[12] + D_80179770)->h = 0xC;
            (h->hud[arg2].spr[13] + D_80179770)->u0 = D_80072228[12][0];
            (h->hud[arg2].spr[13] + D_80179770)->v0 = D_80072228[12][1];
            (h->hud[arg2].spr[13] + D_80179770)->w = 0xA;
            (h->hud[arg2].spr[13] + D_80179770)->h = 0xC;
        }
        switch ((D_801859F0 >> 8) & 3) {
        case 0:
        case 2:
            if (arg2 == 0) {
                for (i = 0; i < D_80172804; i++) {
                    func_8005018C(D_80179768 + 0x70, &h->hud[arg0].spr[i + 7][D_80179770]);
                }
            }
            break;
        case 1:
            for (i = 0; i < D_80172804; i++) {
                if (arg0 != 0) {
                    h->hud[arg0].spr[i + 7][D_80179770].x0 += 0x50;
                } else {
                    h->hud[arg0].spr[i + 7][D_80179770].x0 -= 0x54;
                }
                func_8005018C(D_80179768 + 0x70, &h->hud[arg0].spr[i + 7][D_80179770]);
            }
            break;
        }
        if (D_80172378.credits[arg0] != 0) {
            D_80172804 = 0;
            break;
        }
        n = 2 - n;
        if (n == 0) {
            D_80172804 = 3;
            if (((D_801859F0 >> 8) & 3) == 1) {
                (h->hud[arg2].spr[0] + D_80179770)->x0 = 0x88;
                (h->hud[arg2].spr[0] + D_80179770)->y0 = 0xA8;
                (h->hud[arg2].spr[1] + D_80179770)->x0 = 0x9B;
                (h->hud[arg2].spr[1] + D_80179770)->y0 = 0xA8;
                (h->hud[arg2].spr[2] + D_80179770)->x0 = 0x89;
                (h->hud[arg2].spr[2] + D_80179770)->y0 = 0xA8;
            } else {
                (h->hud[arg2].spr[0] + D_80179770)->x0 = 0x67;
                (h->hud[arg2].spr[0] + D_80179770)->y0 = 0xA8;
                (h->hud[arg2].spr[1] + D_80179770)->x0 = 0x9D;
                (h->hud[arg2].spr[1] + D_80179770)->y0 = 0xA8;
                (h->hud[arg2].spr[2] + D_80179770)->x0 = 0xAF;
                (h->hud[arg2].spr[2] + D_80179770)->y0 = 0xA8;
            }
            (h->hud[arg2].spr[0] + D_80179770)->u0 = 0;
            (h->hud[arg2].spr[0] + D_80179770)->v0 = 0x84;
            (h->hud[arg2].spr[0] + D_80179770)->w = 0x30;
            (h->hud[arg2].spr[0] + D_80179770)->h = 0xC;
            (h->hud[arg2].spr[1] + D_80179770)->u0 = D_80072228[2][0];
            (h->hud[arg2].spr[1] + D_80179770)->v0 = D_80072228[2][1];
            (h->hud[arg2].spr[1] + D_80179770)->w = 0xA;
            (h->hud[arg2].spr[1] + D_80179770)->h = 0xC;
            (h->hud[arg2].spr[2] + D_80179770)->u0 = 0xC0;
            (h->hud[arg2].spr[2] + D_80179770)->v0 = 0x90;
            (h->hud[arg2].spr[2] + D_80179770)->w = 0x2F;
            (h->hud[arg2].spr[2] + D_80179770)->h = 0xC;
        }
        if (n == 1) {
            D_80172804 = 4;
            if (((D_801859F0 >> 8) & 3) == 1) {
                (h->hud[arg2].spr[0] + D_80179770)->x0 = 0x88;
                (h->hud[arg2].spr[0] + D_80179770)->y0 = 0x99;
                (h->hud[arg2].spr[1] + D_80179770)->x0 = 0x9B;
                (h->hud[arg2].spr[1] + D_80179770)->y0 = 0xA8;
                (h->hud[arg2].spr[2] + D_80179770)->x0 = 0x74;
                (h->hud[arg2].spr[2] + D_80179770)->y0 = 0xB7;
                (h->hud[arg2].spr[3] + D_80179770)->x0 = 0xA7;
                (h->hud[arg2].spr[3] + D_80179770)->y0 = 0xB7;
            } else {
                (h->hud[arg2].spr[0] + D_80179770)->x0 = 0x50;
                (h->hud[arg2].spr[0] + D_80179770)->y0 = 0xA8;
                (h->hud[arg2].spr[1] + D_80179770)->x0 = 0x8A;
                (h->hud[arg2].spr[1] + D_80179770)->y0 = 0xA8;
                (h->hud[arg2].spr[2] + D_80179770)->x0 = 0x9E;
                (h->hud[arg2].spr[2] + D_80179770)->y0 = 0xA8;
                (h->hud[arg2].spr[3] + D_80179770)->x0 = 0xCF;
                (h->hud[arg2].spr[3] + D_80179770)->y0 = 0xA8;
            }
            (h->hud[arg2].spr[0] + D_80179770)->u0 = 0;
            (h->hud[arg2].spr[0] + D_80179770)->v0 = 0x84;
            (h->hud[arg2].spr[0] + D_80179770)->w = 0x30;
            (h->hud[arg2].spr[0] + D_80179770)->h = 0xC;
            (h->hud[arg2].spr[1] + D_80179770)->u0 = D_80072228[1][0];
            (h->hud[arg2].spr[1] + D_80179770)->v0 = D_80072228[1][1];
            (h->hud[arg2].spr[1] + D_80179770)->w = 0xA;
            (h->hud[arg2].spr[1] + D_80179770)->h = 0xC;
            (h->hud[arg2].spr[2] + D_80179770)->u0 = 0x64;
            (h->hud[arg2].spr[2] + D_80179770)->v0 = 0x90;
            (h->hud[arg2].spr[2] + D_80179770)->w = 0x29;
            (h->hud[arg2].spr[2] + D_80179770)->h = 0xC;
            (h->hud[arg2].spr[3] + D_80179770)->u0 = 0xC0;
            (h->hud[arg2].spr[3] + D_80179770)->v0 = 0x9C;
            (h->hud[arg2].spr[3] + D_80179770)->w = 0x26;
            (h->hud[arg2].spr[3] + D_80179770)->h = 0xC;
        } else {
            D_80172804 = 4;
            if (((D_801859F0 >> 8) & 3) == 1) {
                (h->hud[arg2].spr[0] + D_80179770)->x0 = 0x88;
                (h->hud[arg2].spr[0] + D_80179770)->y0 = 0x99;
                (h->hud[arg2].spr[1] + D_80179770)->x0 = 0x9B;
                (h->hud[arg2].spr[1] + D_80179770)->y0 = 0xA8;
                (h->hud[arg2].spr[2] + D_80179770)->x0 = 0x70;
                (h->hud[arg2].spr[2] + D_80179770)->y0 = 0xB7;
                (h->hud[arg2].spr[3] + D_80179770)->x0 = 0xA3;
                (h->hud[arg2].spr[3] + D_80179770)->y0 = 0xB7;
            } else {
                (h->hud[arg2].spr[0] + D_80179770)->x0 = 0x50;
                (h->hud[arg2].spr[0] + D_80179770)->y0 = 0xA8;
                (h->hud[arg2].spr[1] + D_80179770)->x0 = 0x8A;
                (h->hud[arg2].spr[1] + D_80179770)->y0 = 0xA8;
                (h->hud[arg2].spr[2] + D_80179770)->x0 = 0x9E;
                (h->hud[arg2].spr[2] + D_80179770)->y0 = 0xA8;
                (h->hud[arg2].spr[3] + D_80179770)->x0 = 0xCF;
                (h->hud[arg2].spr[3] + D_80179770)->y0 = 0xA8;
            }
            (h->hud[arg2].spr[0] + D_80179770)->u0 = 0;
            (h->hud[arg2].spr[0] + D_80179770)->v0 = 0x84;
            (h->hud[arg2].spr[0] + D_80179770)->w = 0x30;
            (h->hud[arg2].spr[0] + D_80179770)->h = 0xC;
            (h->hud[arg2].spr[1] + D_80179770)->u0 = D_80072228[n][0];
            (h->hud[arg2].spr[1] + D_80179770)->v0 = D_80072228[n][1];
            (h->hud[arg2].spr[1] + D_80179770)->w = 0xA;
            (h->hud[arg2].spr[1] + D_80179770)->h = 0xC;
            (h->hud[arg2].spr[2] + D_80179770)->u0 = 0x64;
            (h->hud[arg2].spr[2] + D_80179770)->v0 = 0x90;
            (h->hud[arg2].spr[2] + D_80179770)->w = 0x29;
            (h->hud[arg2].spr[2] + D_80179770)->h = 0xC;
            (h->hud[arg2].spr[3] + D_80179770)->u0 = 0xC0;
            (h->hud[arg2].spr[3] + D_80179770)->v0 = 0x90;
            (h->hud[arg2].spr[3] + D_80179770)->w = 0x2F;
            (h->hud[arg2].spr[3] + D_80179770)->h = 0xC;
        }
        break;
    }
}

void func_80024A30(s32 arg0, s32 arg1, s32 arg2) {
    HudPrims *h = &D_80172394;
    CoinState *cs;
    s32 n;
    s32 i;

    switch (D_801859F0 & 0x1F) {
    case 0:
    case 1:
    case 2:
        cs = (CoinState *)h - 1;
        if (cs->credits[arg0] == 0 && cs->coins[arg0] == 0) {
            D_80172804 = 1;
            if (arg1 != 0) {
                if (arg2 != 0) {
                    (h->hud[arg2].spr[0] + D_80179770)->x0 = 0xD9;
                    (h->hud[arg2].spr[0] + D_80179770)->y0 = 0x72;
                } else {
                    (h->hud[arg2].spr[0] + D_80179770)->x0 = 0xD;
                    (h->hud[arg2].spr[0] + D_80179770)->y0 = 0x72;
                }
            } else {
                (h->hud[arg2].spr[0] + D_80179770)->x0 = 0x75;
                (h->hud[arg2].spr[0] + D_80179770)->y0 = 0xA8;
            }
            (h->hud[arg2].spr[0] + D_80179770)->u0 = 0;
            (h->hud[arg2].spr[0] + D_80179770)->v0 = 0x84;
            (h->hud[arg2].spr[0] + D_80179770)->w = 0x57;
            (h->hud[arg2].spr[0] + D_80179770)->h = 0xC;
            break;
        }
        if (D_80172378.credits[arg0] == 1) {
            D_80172804 = 2;
            if (arg1 != 0) {
                if (arg2 != 0) {
                    (h->hud[arg2].spr[0] + D_80179770)->x0 = 0x74;
                    (h->hud[arg2].spr[0] + D_80179770)->y0 = 0xD6;
                    (h->hud[arg2].spr[1] + D_80179770)->x0 = 0xC3;
                    (h->hud[arg2].spr[1] + D_80179770)->y0 = 0xD6;
                } else {
                    (h->hud[arg2].spr[0] + D_80179770)->x0 = 0x74;
                    (h->hud[arg2].spr[0] + D_80179770)->y0 = 0xD6;
                    (h->hud[arg2].spr[1] + D_80179770)->x0 = 0xC3;
                    (h->hud[arg2].spr[1] + D_80179770)->y0 = 0xD6;
                }
            } else {
                (h->hud[arg2].spr[0] + D_80179770)->x0 = 0x74;
                (h->hud[arg2].spr[0] + D_80179770)->y0 = 0xD6;
                (h->hud[arg2].spr[1] + D_80179770)->x0 = 0xC3;
                (h->hud[arg2].spr[1] + D_80179770)->y0 = 0xD6;
            }
            (h->hud[arg2].spr[0] + D_80179770)->u0 = 0xC0;
            (h->hud[arg2].spr[0] + D_80179770)->v0 = 0x84;
            (h->hud[arg2].spr[0] + D_80179770)->w = 0x38;
            (h->hud[arg2].spr[0] + D_80179770)->h = 0xC;
            (h->hud[arg2].spr[1] + D_80179770)->u0 = D_80072228[D_80172378.credits[arg0]][0];
            (h->hud[arg2].spr[1] + D_80179770)->v0 = D_80072228[D_80172378.credits[arg0]][1];
            (h->hud[arg2].spr[1] + D_80179770)->w = 0xA;
            (h->hud[arg2].spr[1] + D_80179770)->h = 0xC;
        } else {
            D_80172804 = 2;
            if (arg1 != 0) {
                if (arg2 != 0) {
                    (h->hud[arg2].spr[0] + D_80179770)->x0 = 0x74;
                    (h->hud[arg2].spr[0] + D_80179770)->y0 = 0xD6;
                    (h->hud[arg2].spr[1] + D_80179770)->x0 = 0xC3;
                    (h->hud[arg2].spr[1] + D_80179770)->y0 = 0xD6;
                } else {
                    (h->hud[arg2].spr[0] + D_80179770)->x0 = 0x74;
                    (h->hud[arg2].spr[0] + D_80179770)->y0 = 0xD6;
                    (h->hud[arg2].spr[1] + D_80179770)->x0 = 0xC3;
                    (h->hud[arg2].spr[1] + D_80179770)->y0 = 0xD6;
                }
            } else {
                (h->hud[arg2].spr[0] + D_80179770)->x0 = 0x74;
                (h->hud[arg2].spr[0] + D_80179770)->y0 = 0xD6;
                (h->hud[arg2].spr[1] + D_80179770)->x0 = 0xC3;
                (h->hud[arg2].spr[1] + D_80179770)->y0 = 0xD6;
            }
            (h->hud[arg2].spr[0] + D_80179770)->u0 = 0x64;
            (h->hud[arg2].spr[0] + D_80179770)->v0 = 0x84;
            (h->hud[arg2].spr[0] + D_80179770)->w = 0x41;
            (h->hud[arg2].spr[0] + D_80179770)->h = 0xC;
            (h->hud[arg2].spr[1] + D_80179770)->u0 = D_80072228[D_80172378.credits[arg0]][0];
            (h->hud[arg2].spr[1] + D_80179770)->v0 = D_80072228[D_80172378.credits[arg0]][1];
            (h->hud[arg2].spr[1] + D_80179770)->w = 0xA;
            (h->hud[arg2].spr[1] + D_80179770)->h = 0xC;
        }
        break;
    case 3:
        if (arg1 != 0) {
            cs = (CoinState *)h - 1;
            n = cs->coins[arg0] & 1;
            if (cs->coins[arg0] == 0) {
                D_80172804 = 3;
                if (arg2 != 0) {
                    (h->hud[arg2].spr[0] + D_80179770)->x0 = 0xEC;
                    (h->hud[arg2].spr[0] + D_80179770)->y0 = 0x63;
                    (h->hud[arg2].spr[1] + D_80179770)->x0 = 0xFF;
                    (h->hud[arg2].spr[1] + D_80179770)->y0 = 0x72;
                    (h->hud[arg2].spr[2] + D_80179770)->x0 = 0xED;
                    (h->hud[arg2].spr[2] + D_80179770)->y0 = 0x82;
                } else {
                    (h->hud[arg2].spr[0] + D_80179770)->x0 = 0x20;
                    (h->hud[arg2].spr[0] + D_80179770)->y0 = 0x63;
                    (h->hud[arg2].spr[1] + D_80179770)->x0 = 0x33;
                    (h->hud[arg2].spr[1] + D_80179770)->y0 = 0x72;
                    (h->hud[arg2].spr[2] + D_80179770)->x0 = 0x21;
                    (h->hud[arg2].spr[2] + D_80179770)->y0 = 0x82;
                }
                (h->hud[arg2].spr[0] + D_80179770)->u0 = 0;
                (h->hud[arg2].spr[0] + D_80179770)->v0 = 0x84;
                (h->hud[arg2].spr[0] + D_80179770)->w = 0x30;
                (h->hud[arg2].spr[0] + D_80179770)->h = 0xC;
                (h->hud[arg2].spr[1] + D_80179770)->u0 = D_80072228[2][0];
                (h->hud[arg2].spr[1] + D_80179770)->v0 = D_80072228[2][1];
                (h->hud[arg2].spr[1] + D_80179770)->w = 0xA;
                (h->hud[arg2].spr[1] + D_80179770)->h = 0xC;
                (h->hud[arg2].spr[2] + D_80179770)->u0 = 0xC0;
                (h->hud[arg2].spr[2] + D_80179770)->v0 = 0x90;
                (h->hud[arg2].spr[2] + D_80179770)->w = 0x2F;
                (h->hud[arg2].spr[2] + D_80179770)->h = 0xC;
                break;
            }
            n = 2 - n;
            if (n == 0) {
                D_80172804 = 3;
                if (arg2 != 0) {
                    (h->hud[arg2].spr[0] + D_80179770)->x0 = 0xEC;
                    (h->hud[arg2].spr[0] + D_80179770)->y0 = 0x63;
                    (h->hud[arg2].spr[1] + D_80179770)->x0 = 0xFF;
                    (h->hud[arg2].spr[1] + D_80179770)->y0 = 0x72;
                    (h->hud[arg2].spr[2] + D_80179770)->x0 = 0xED;
                    (h->hud[arg2].spr[2] + D_80179770)->y0 = 0x82;
                } else {
                    (h->hud[arg2].spr[0] + D_80179770)->x0 = 0x20;
                    (h->hud[arg2].spr[0] + D_80179770)->y0 = 0x63;
                    (h->hud[arg2].spr[1] + D_80179770)->x0 = 0x33;
                    (h->hud[arg2].spr[1] + D_80179770)->y0 = 0x72;
                    (h->hud[arg2].spr[2] + D_80179770)->x0 = 0x21;
                    (h->hud[arg2].spr[2] + D_80179770)->y0 = 0x82;
                }
                (h->hud[arg2].spr[0] + D_80179770)->u0 = 0;
                (h->hud[arg2].spr[0] + D_80179770)->v0 = 0x84;
                (h->hud[arg2].spr[0] + D_80179770)->w = 0x30;
                (h->hud[arg2].spr[0] + D_80179770)->h = 0xC;
                (h->hud[arg2].spr[1] + D_80179770)->u0 = D_80072228[2][0];
                (h->hud[arg2].spr[1] + D_80179770)->v0 = D_80072228[2][1];
                (h->hud[arg2].spr[1] + D_80179770)->w = 0xA;
                (h->hud[arg2].spr[1] + D_80179770)->h = 0xC;
                (h->hud[arg2].spr[2] + D_80179770)->u0 = 0xC0;
                (h->hud[arg2].spr[2] + D_80179770)->v0 = 0x90;
                (h->hud[arg2].spr[2] + D_80179770)->w = 0x2F;
                (h->hud[arg2].spr[2] + D_80179770)->h = 0xC;
            } else if (n == 1) {
                D_80172804 = 4;
                if (arg2 != 0) {
                    (h->hud[arg2].spr[0] + D_80179770)->x0 = 0xEC;
                    (h->hud[arg2].spr[0] + D_80179770)->y0 = 0x63;
                    (h->hud[arg2].spr[1] + D_80179770)->x0 = 0xFF;
                    (h->hud[arg2].spr[1] + D_80179770)->y0 = 0x72;
                    (h->hud[arg2].spr[2] + D_80179770)->x0 = 0xD8;
                    (h->hud[arg2].spr[2] + D_80179770)->y0 = 0x82;
                    (h->hud[arg2].spr[3] + D_80179770)->x0 = 0x10B;
                    (h->hud[arg2].spr[3] + D_80179770)->y0 = 0x82;
                } else {
                    (h->hud[arg2].spr[0] + D_80179770)->x0 = 0x20;
                    (h->hud[arg2].spr[0] + D_80179770)->y0 = 0x63;
                    (h->hud[arg2].spr[1] + D_80179770)->x0 = 0x33;
                    (h->hud[arg2].spr[1] + D_80179770)->y0 = 0x72;
                    (h->hud[arg2].spr[2] + D_80179770)->x0 = 0xC;
                    (h->hud[arg2].spr[2] + D_80179770)->y0 = 0x82;
                    (h->hud[arg2].spr[3] + D_80179770)->x0 = 0x3F;
                    (h->hud[arg2].spr[3] + D_80179770)->y0 = 0x82;
                }
                (h->hud[arg2].spr[0] + D_80179770)->u0 = 0;
                (h->hud[arg2].spr[0] + D_80179770)->v0 = 0x84;
                (h->hud[arg2].spr[0] + D_80179770)->w = 0x30;
                (h->hud[arg2].spr[0] + D_80179770)->h = 0xC;
                (h->hud[arg2].spr[1] + D_80179770)->u0 = D_80072228[1][0];
                (h->hud[arg2].spr[1] + D_80179770)->v0 = D_80072228[1][1];
                (h->hud[arg2].spr[1] + D_80179770)->w = 0xA;
                (h->hud[arg2].spr[1] + D_80179770)->h = 0xC;
                (h->hud[arg2].spr[2] + D_80179770)->u0 = 0x64;
                (h->hud[arg2].spr[2] + D_80179770)->v0 = 0x90;
                (h->hud[arg2].spr[2] + D_80179770)->w = 0x29;
                (h->hud[arg2].spr[2] + D_80179770)->h = 0xC;
                (h->hud[arg2].spr[3] + D_80179770)->u0 = 0xC0;
                (h->hud[arg2].spr[3] + D_80179770)->v0 = 0x9C;
                (h->hud[arg2].spr[3] + D_80179770)->w = 0x26;
                (h->hud[arg2].spr[3] + D_80179770)->h = 0xC;
            } else {
                D_80172804 = 4;
                if (arg2 != 0) {
                    (h->hud[arg2].spr[0] + D_80179770)->x0 = 0xEC;
                    (h->hud[arg2].spr[0] + D_80179770)->y0 = 0x63;
                    (h->hud[arg2].spr[1] + D_80179770)->x0 = 0xFF;
                    (h->hud[arg2].spr[1] + D_80179770)->y0 = 0x72;
                    (h->hud[arg2].spr[2] + D_80179770)->x0 = 0xD6;
                    (h->hud[arg2].spr[2] + D_80179770)->y0 = 0x82;
                    (h->hud[arg2].spr[3] + D_80179770)->x0 = 0x109;
                    (h->hud[arg2].spr[3] + D_80179770)->y0 = 0x82;
                } else {
                    (h->hud[arg2].spr[0] + D_80179770)->x0 = 0x20;
                    (h->hud[arg2].spr[0] + D_80179770)->y0 = 0x63;
                    (h->hud[arg2].spr[1] + D_80179770)->x0 = 0x33;
                    (h->hud[arg2].spr[1] + D_80179770)->y0 = 0x72;
                    (h->hud[arg2].spr[2] + D_80179770)->x0 = 8;
                    (h->hud[arg2].spr[2] + D_80179770)->y0 = 0x82;
                    (h->hud[arg2].spr[3] + D_80179770)->x0 = 0x3B;
                    (h->hud[arg2].spr[3] + D_80179770)->y0 = 0x82;
                }
                (h->hud[arg2].spr[0] + D_80179770)->u0 = 0;
                (h->hud[arg2].spr[0] + D_80179770)->v0 = 0x84;
                (h->hud[arg2].spr[0] + D_80179770)->w = 0x30;
                (h->hud[arg2].spr[0] + D_80179770)->h = 0xC;
                (h->hud[arg2].spr[1] + D_80179770)->u0 = D_80072228[n][0];
                (h->hud[arg2].spr[1] + D_80179770)->v0 = D_80072228[n][1];
                (h->hud[arg2].spr[1] + D_80179770)->w = 0xA;
                (h->hud[arg2].spr[1] + D_80179770)->h = 0xC;
                (h->hud[arg2].spr[2] + D_80179770)->u0 = 0x64;
                (h->hud[arg2].spr[2] + D_80179770)->v0 = 0x90;
                (h->hud[arg2].spr[2] + D_80179770)->w = 0x29;
                (h->hud[arg2].spr[2] + D_80179770)->h = 0xC;
                (h->hud[arg2].spr[3] + D_80179770)->u0 = 0xC0;
                (h->hud[arg2].spr[3] + D_80179770)->v0 = 0x90;
                (h->hud[arg2].spr[3] + D_80179770)->w = 0x2F;
                (h->hud[arg2].spr[3] + D_80179770)->h = 0xC;
            }
            break;
        }
        cs = (CoinState *)h - 1;
        n = cs->coins[arg0] & 1;
        if (cs->credits[arg0] == 0 && cs->coins[arg0] == 0) {
            D_80172804 = 3;
            (h->hud[arg2].spr[0] + D_80179770)->x0 = 0x67;
            (h->hud[arg2].spr[0] + D_80179770)->y0 = 0xA8;
            (h->hud[arg2].spr[1] + D_80179770)->x0 = 0x9D;
            (h->hud[arg2].spr[1] + D_80179770)->y0 = 0xA8;
            (h->hud[arg2].spr[2] + D_80179770)->x0 = 0xAF;
            (h->hud[arg2].spr[2] + D_80179770)->y0 = 0xA8;
            (h->hud[arg2].spr[0] + D_80179770)->u0 = 0;
            (h->hud[arg2].spr[0] + D_80179770)->v0 = 0x84;
            (h->hud[arg2].spr[0] + D_80179770)->w = 0x30;
            (h->hud[arg2].spr[0] + D_80179770)->h = 0xC;
            (h->hud[arg2].spr[1] + D_80179770)->u0 = D_80072228[2][0];
            (h->hud[arg2].spr[1] + D_80179770)->v0 = D_80072228[2][1];
            (h->hud[arg2].spr[1] + D_80179770)->w = 0xA;
            (h->hud[arg2].spr[1] + D_80179770)->h = 0xC;
            (h->hud[arg2].spr[2] + D_80179770)->u0 = 0xC0;
            (h->hud[arg2].spr[2] + D_80179770)->v0 = 0x90;
            (h->hud[arg2].spr[2] + D_80179770)->w = 0x2F;
            (h->hud[arg2].spr[2] + D_80179770)->h = 0xC;
            break;
        }
        if (D_80172378.credits[arg0] < 2) {
            D_80172804 = 7;
            (h->hud[arg2].spr[7] + D_80179770)->x0 = 0x5C;
            (h->hud[arg2].spr[7] + D_80179770)->y0 = 0xD6;
            (h->hud[arg2].spr[8] + D_80179770)->x0 = 0xA5;
            (h->hud[arg2].spr[8] + D_80179770)->y0 = 0xD6;
            (h->hud[arg2].spr[9] + D_80179770)->x0 = 0xB4;
            (h->hud[arg2].spr[9] + D_80179770)->y0 = 0xD6;
            (h->hud[arg2].spr[10] + D_80179770)->x0 = 0xC0;
            (h->hud[arg2].spr[10] + D_80179770)->y0 = 0xD6;
            (h->hud[arg2].spr[11] + D_80179770)->x0 = 0xCC;
            (h->hud[arg2].spr[11] + D_80179770)->y0 = 0xD6;
            (h->hud[arg2].spr[12] + D_80179770)->x0 = 0xD8;
            (h->hud[arg2].spr[12] + D_80179770)->y0 = 0xD6;
            (h->hud[arg2].spr[13] + D_80179770)->x0 = 0xE4;
            (h->hud[arg2].spr[13] + D_80179770)->y0 = 0xD6;
            (h->hud[arg2].spr[7] + D_80179770)->u0 = 0xC0;
            (h->hud[arg2].spr[7] + D_80179770)->v0 = 0x84;
            (h->hud[arg2].spr[7] + D_80179770)->w = 0x38;
            (h->hud[arg2].spr[7] + D_80179770)->h = 0xC;
            (h->hud[arg2].spr[8] + D_80179770)->u0 = D_80072228[D_80172378.credits[arg0]][0];
            (h->hud[arg2].spr[8] + D_80179770)->v0 = D_80072228[D_80172378.credits[arg0]][1];
            (h->hud[arg2].spr[8] + D_80179770)->w = 0xA;
            (h->hud[arg2].spr[8] + D_80179770)->h = 0xC;
            (h->hud[arg2].spr[9] + D_80179770)->u0 = D_80072228[11][0];
            (h->hud[arg2].spr[9] + D_80179770)->v0 = D_80072228[11][1];
            (h->hud[arg2].spr[9] + D_80179770)->w = 0xA;
            (h->hud[arg2].spr[9] + D_80179770)->h = 0xC;
            (h->hud[arg2].spr[10] + D_80179770)->u0 = D_80072228[D_80172378.coins[arg0] & 1][0];
            (h->hud[arg2].spr[10] + D_80179770)->v0 = D_80072228[D_80172378.coins[arg0] & 1][1];
            (h->hud[arg2].spr[10] + D_80179770)->w = 0xA;
            (h->hud[arg2].spr[10] + D_80179770)->h = 0xC;
            (h->hud[arg2].spr[11] + D_80179770)->u0 = D_80072228[10][0];
            (h->hud[arg2].spr[11] + D_80179770)->v0 = D_80072228[10][1];
            (h->hud[arg2].spr[11] + D_80179770)->w = 0xA;
            (h->hud[arg2].spr[11] + D_80179770)->h = 0xC;
            (h->hud[arg2].spr[12] + D_80179770)->u0 = D_80072228[2][0];
            (h->hud[arg2].spr[12] + D_80179770)->v0 = D_80072228[2][1];
            (h->hud[arg2].spr[12] + D_80179770)->w = 0xA;
            (h->hud[arg2].spr[12] + D_80179770)->h = 0xC;
            (h->hud[arg2].spr[13] + D_80179770)->u0 = D_80072228[12][0];
            (h->hud[arg2].spr[13] + D_80179770)->v0 = D_80072228[12][1];
            (h->hud[arg2].spr[13] + D_80179770)->w = 0xA;
            (h->hud[arg2].spr[13] + D_80179770)->h = 0xC;
        } else if (D_80172378.credits[arg0] == 9) {
            D_80172804 = 2;
            (h->hud[arg2].spr[7] + D_80179770)->x0 = 0x5C;
            (h->hud[arg2].spr[7] + D_80179770)->y0 = 0xD6;
            (h->hud[arg2].spr[8] + D_80179770)->x0 = 0xA5;
            (h->hud[arg2].spr[8] + D_80179770)->y0 = 0xD6;
            (h->hud[arg2].spr[7] + D_80179770)->u0 = 0x64;
            (h->hud[arg2].spr[7] + D_80179770)->v0 = 0x84;
            (h->hud[arg2].spr[7] + D_80179770)->w = 0x41;
            (h->hud[arg2].spr[7] + D_80179770)->h = 0xC;
            (h->hud[arg2].spr[8] + D_80179770)->u0 = D_80072228[D_80172378.credits[arg0]][0];
            (h->hud[arg2].spr[8] + D_80179770)->v0 = D_80072228[D_80172378.credits[arg0]][1];
            (h->hud[arg2].spr[8] + D_80179770)->w = 0xA;
            (h->hud[arg2].spr[8] + D_80179770)->h = 0xC;
        } else {
            D_80172804 = 7;
            (h->hud[arg2].spr[7] + D_80179770)->x0 = 0x5C;
            (h->hud[arg2].spr[7] + D_80179770)->y0 = 0xD6;
            (h->hud[arg2].spr[8] + D_80179770)->x0 = 0xA5;
            (h->hud[arg2].spr[8] + D_80179770)->y0 = 0xD6;
            (h->hud[arg2].spr[9] + D_80179770)->x0 = 0xB4;
            (h->hud[arg2].spr[9] + D_80179770)->y0 = 0xD6;
            (h->hud[arg2].spr[10] + D_80179770)->x0 = 0xC0;
            (h->hud[arg2].spr[10] + D_80179770)->y0 = 0xD6;
            (h->hud[arg2].spr[11] + D_80179770)->x0 = 0xCC;
            (h->hud[arg2].spr[11] + D_80179770)->y0 = 0xD6;
            (h->hud[arg2].spr[12] + D_80179770)->x0 = 0xD8;
            (h->hud[arg2].spr[12] + D_80179770)->y0 = 0xD6;
            (h->hud[arg2].spr[13] + D_80179770)->x0 = 0xE4;
            (h->hud[arg2].spr[13] + D_80179770)->y0 = 0xD6;
            (h->hud[arg2].spr[7] + D_80179770)->u0 = 0x64;
            (h->hud[arg2].spr[7] + D_80179770)->v0 = 0x84;
            (h->hud[arg2].spr[7] + D_80179770)->w = 0x41;
            (h->hud[arg2].spr[7] + D_80179770)->h = 0xC;
            (h->hud[arg2].spr[8] + D_80179770)->u0 = D_80072228[D_80172378.credits[arg0]][0];
            (h->hud[arg2].spr[8] + D_80179770)->v0 = D_80072228[D_80172378.credits[arg0]][1];
            (h->hud[arg2].spr[8] + D_80179770)->w = 0xA;
            (h->hud[arg2].spr[8] + D_80179770)->h = 0xC;
            (h->hud[arg2].spr[9] + D_80179770)->u0 = D_80072228[11][0];
            (h->hud[arg2].spr[9] + D_80179770)->v0 = D_80072228[11][1];
            (h->hud[arg2].spr[9] + D_80179770)->w = 0xA;
            (h->hud[arg2].spr[9] + D_80179770)->h = 0xC;
            (h->hud[arg2].spr[10] + D_80179770)->u0 = D_80072228[D_80172378.coins[arg0] & 1][0];
            (h->hud[arg2].spr[10] + D_80179770)->v0 = D_80072228[D_80172378.coins[arg0] & 1][1];
            (h->hud[arg2].spr[10] + D_80179770)->w = 0xA;
            (h->hud[arg2].spr[10] + D_80179770)->h = 0xC;
            (h->hud[arg2].spr[11] + D_80179770)->u0 = D_80072228[10][0];
            (h->hud[arg2].spr[11] + D_80179770)->v0 = D_80072228[10][1];
            (h->hud[arg2].spr[11] + D_80179770)->w = 0xA;
            (h->hud[arg2].spr[11] + D_80179770)->h = 0xC;
            (h->hud[arg2].spr[12] + D_80179770)->u0 = D_80072228[2][0];
            (h->hud[arg2].spr[12] + D_80179770)->v0 = D_80072228[2][1];
            (h->hud[arg2].spr[12] + D_80179770)->w = 0xA;
            (h->hud[arg2].spr[12] + D_80179770)->h = 0xC;
            (h->hud[arg2].spr[13] + D_80179770)->u0 = D_80072228[12][0];
            (h->hud[arg2].spr[13] + D_80179770)->v0 = D_80072228[12][1];
            (h->hud[arg2].spr[13] + D_80179770)->w = 0xA;
            (h->hud[arg2].spr[13] + D_80179770)->h = 0xC;
        }
        switch ((D_801859F0 >> 8) & 3) {
        case 0:
        case 2:
            if (arg2 == 0) {
                for (i = 0; i < D_80172804; i++) {
                    func_8005018C(D_80179768 + 0x70, &h->hud[arg0].spr[i + 7][D_80179770]);
                }
            }
            break;
        case 1:
            for (i = 0; i < D_80172804; i++) {
                if (arg0 != 0) {
                    h->hud[arg0].spr[i + 7][D_80179770].x0 += 0x50;
                } else {
                    h->hud[arg0].spr[i + 7][D_80179770].x0 -= 0x54;
                }
                func_8005018C(D_80179768 + 0x70, &h->hud[arg0].spr[i + 7][D_80179770]);
            }
            break;
        }
        if (D_80172378.credits[arg0] != 0) {
            D_80172804 = 0;
            break;
        }
        n = 2 - n;
        if (n == 0) {
            D_80172804 = 3;
            if (((D_801859F0 >> 8) & 3) == 1) {
                (h->hud[arg2].spr[0] + D_80179770)->x0 = 0x88;
                (h->hud[arg2].spr[0] + D_80179770)->y0 = 0x99;
                (h->hud[arg2].spr[1] + D_80179770)->x0 = 0x9B;
                (h->hud[arg2].spr[1] + D_80179770)->y0 = 0xA8;
                (h->hud[arg2].spr[2] + D_80179770)->x0 = 0x89;
                (h->hud[arg2].spr[2] + D_80179770)->y0 = 0xB7;
            } else {
                (h->hud[arg2].spr[0] + D_80179770)->x0 = 0x67;
                (h->hud[arg2].spr[0] + D_80179770)->y0 = 0xA8;
                (h->hud[arg2].spr[1] + D_80179770)->x0 = 0x9D;
                (h->hud[arg2].spr[1] + D_80179770)->y0 = 0xA8;
                (h->hud[arg2].spr[2] + D_80179770)->x0 = 0xAF;
                (h->hud[arg2].spr[2] + D_80179770)->y0 = 0xA8;
            }
            (h->hud[arg2].spr[0] + D_80179770)->u0 = 0;
            (h->hud[arg2].spr[0] + D_80179770)->v0 = 0x84;
            (h->hud[arg2].spr[0] + D_80179770)->w = 0x30;
            (h->hud[arg2].spr[0] + D_80179770)->h = 0xC;
            (h->hud[arg2].spr[1] + D_80179770)->u0 = D_80072228[2][0];
            (h->hud[arg2].spr[1] + D_80179770)->v0 = D_80072228[2][1];
            (h->hud[arg2].spr[1] + D_80179770)->w = 0xA;
            (h->hud[arg2].spr[1] + D_80179770)->h = 0xC;
            (h->hud[arg2].spr[2] + D_80179770)->u0 = 0xC0;
            (h->hud[arg2].spr[2] + D_80179770)->v0 = 0x90;
            (h->hud[arg2].spr[2] + D_80179770)->w = 0x2F;
            (h->hud[arg2].spr[2] + D_80179770)->h = 0xC;
        }
        if (n == 1) {
            D_80172804 = 4;
            if (((D_801859F0 >> 8) & 3) == 1) {
                (h->hud[arg2].spr[0] + D_80179770)->x0 = 0x88;
                (h->hud[arg2].spr[0] + D_80179770)->y0 = 0x99;
                (h->hud[arg2].spr[1] + D_80179770)->x0 = 0x9B;
                (h->hud[arg2].spr[1] + D_80179770)->y0 = 0xA8;
                (h->hud[arg2].spr[2] + D_80179770)->x0 = 0x74;
                (h->hud[arg2].spr[2] + D_80179770)->y0 = 0xB7;
                (h->hud[arg2].spr[3] + D_80179770)->x0 = 0xA7;
                (h->hud[arg2].spr[3] + D_80179770)->y0 = 0xB7;
            } else {
                (h->hud[arg2].spr[0] + D_80179770)->x0 = 0x50;
                (h->hud[arg2].spr[0] + D_80179770)->y0 = 0xA8;
                (h->hud[arg2].spr[1] + D_80179770)->x0 = 0x8A;
                (h->hud[arg2].spr[1] + D_80179770)->y0 = 0xA8;
                (h->hud[arg2].spr[2] + D_80179770)->x0 = 0x9E;
                (h->hud[arg2].spr[2] + D_80179770)->y0 = 0xA8;
                (h->hud[arg2].spr[3] + D_80179770)->x0 = 0xCF;
                (h->hud[arg2].spr[3] + D_80179770)->y0 = 0xA8;
            }
            (h->hud[arg2].spr[0] + D_80179770)->u0 = 0;
            (h->hud[arg2].spr[0] + D_80179770)->v0 = 0x84;
            (h->hud[arg2].spr[0] + D_80179770)->w = 0x30;
            (h->hud[arg2].spr[0] + D_80179770)->h = 0xC;
            (h->hud[arg2].spr[1] + D_80179770)->u0 = D_80072228[1][0];
            (h->hud[arg2].spr[1] + D_80179770)->v0 = D_80072228[1][1];
            (h->hud[arg2].spr[1] + D_80179770)->w = 0xA;
            (h->hud[arg2].spr[1] + D_80179770)->h = 0xC;
            (h->hud[arg2].spr[2] + D_80179770)->u0 = 0x64;
            (h->hud[arg2].spr[2] + D_80179770)->v0 = 0x90;
            (h->hud[arg2].spr[2] + D_80179770)->w = 0x29;
            (h->hud[arg2].spr[2] + D_80179770)->h = 0xC;
            (h->hud[arg2].spr[3] + D_80179770)->u0 = 0xC0;
            (h->hud[arg2].spr[3] + D_80179770)->v0 = 0x9C;
            (h->hud[arg2].spr[3] + D_80179770)->w = 0x26;
            (h->hud[arg2].spr[3] + D_80179770)->h = 0xC;
        } else {
            D_80172804 = 4;
            if (((D_801859F0 >> 8) & 3) == 1) {
                (h->hud[arg2].spr[0] + D_80179770)->x0 = 0x88;
                (h->hud[arg2].spr[0] + D_80179770)->y0 = 0x99;
                (h->hud[arg2].spr[1] + D_80179770)->x0 = 0x9B;
                (h->hud[arg2].spr[1] + D_80179770)->y0 = 0xA8;
                (h->hud[arg2].spr[2] + D_80179770)->x0 = 0x70;
                (h->hud[arg2].spr[2] + D_80179770)->y0 = 0xB7;
                (h->hud[arg2].spr[3] + D_80179770)->x0 = 0xA3;
                (h->hud[arg2].spr[3] + D_80179770)->y0 = 0xB7;
            } else {
                (h->hud[arg2].spr[0] + D_80179770)->x0 = 0x50;
                (h->hud[arg2].spr[0] + D_80179770)->y0 = 0xA8;
                (h->hud[arg2].spr[1] + D_80179770)->x0 = 0x8A;
                (h->hud[arg2].spr[1] + D_80179770)->y0 = 0xA8;
                (h->hud[arg2].spr[2] + D_80179770)->x0 = 0x9E;
                (h->hud[arg2].spr[2] + D_80179770)->y0 = 0xA8;
                (h->hud[arg2].spr[3] + D_80179770)->x0 = 0xCF;
                (h->hud[arg2].spr[3] + D_80179770)->y0 = 0xA8;
            }
            (h->hud[arg2].spr[0] + D_80179770)->u0 = 0;
            (h->hud[arg2].spr[0] + D_80179770)->v0 = 0x84;
            (h->hud[arg2].spr[0] + D_80179770)->w = 0x30;
            (h->hud[arg2].spr[0] + D_80179770)->h = 0xC;
            (h->hud[arg2].spr[1] + D_80179770)->u0 = D_80072228[n][0];
            (h->hud[arg2].spr[1] + D_80179770)->v0 = D_80072228[n][1];
            (h->hud[arg2].spr[1] + D_80179770)->w = 0xA;
            (h->hud[arg2].spr[1] + D_80179770)->h = 0xC;
            (h->hud[arg2].spr[2] + D_80179770)->u0 = 0x64;
            (h->hud[arg2].spr[2] + D_80179770)->v0 = 0x90;
            (h->hud[arg2].spr[2] + D_80179770)->w = 0x29;
            (h->hud[arg2].spr[2] + D_80179770)->h = 0xC;
            (h->hud[arg2].spr[3] + D_80179770)->u0 = 0xC0;
            (h->hud[arg2].spr[3] + D_80179770)->v0 = 0x90;
            (h->hud[arg2].spr[3] + D_80179770)->w = 0x2F;
            (h->hud[arg2].spr[3] + D_80179770)->h = 0xC;
        }
        break;
    }
}

void func_800265F8(s32 arg0, s32 arg1, s32 arg2) {
    HudPrims *h = &D_80172394;
    s32 n;
    s32 i;

    switch (D_801C0068.region) {
    case 4:
        func_80022E70(arg0, arg1, arg2);
        return;
    case 5:
        func_80024A30(arg0, arg1, arg2);
        return;
    }

    switch (D_801859F0 & 0x1F) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
        if (D_80172378.credits[arg0] == 0 && D_80172378.coins[arg0] == 0) {
            D_80172804 = 1;
            if (arg1 != 0) {
                if (arg2 != 0) {
                    (h->hud[arg2].spr[0] + D_80179770)->x0 = 0xD9;
                    (h->hud[arg2].spr[0] + D_80179770)->y0 = 0x72;
                } else {
                    (h->hud[arg2].spr[0] + D_80179770)->x0 = 0xD;
                    (h->hud[arg2].spr[0] + D_80179770)->y0 = 0x72;
                }
            } else {
                (h->hud[arg2].spr[0] + D_80179770)->x0 = 0x75;
                (h->hud[arg2].spr[0] + D_80179770)->y0 = 0xA8;
            }
            (h->hud[arg2].spr[0] + D_80179770)->u0 = 0;
            (h->hud[arg2].spr[0] + D_80179770)->v0 = 0x84;
            (h->hud[arg2].spr[0] + D_80179770)->w = 0x57;
            (h->hud[arg2].spr[0] + D_80179770)->h = 0xC;
            break;
        }
        if (D_80172378.credits[arg0] == 1) {
            D_80172804 = 2;
            if (arg1 != 0) {
                if (arg2 != 0) {
                    (h->hud[arg2].spr[0] + D_80179770)->x0 = 0x74;
                    (h->hud[arg2].spr[0] + D_80179770)->y0 = 0xD6;
                    (h->hud[arg2].spr[1] + D_80179770)->x0 = 0xC3;
                    (h->hud[arg2].spr[1] + D_80179770)->y0 = 0xD6;
                } else {
                    (h->hud[arg2].spr[0] + D_80179770)->x0 = 0x74;
                    (h->hud[arg2].spr[0] + D_80179770)->y0 = 0xD6;
                    (h->hud[arg2].spr[1] + D_80179770)->x0 = 0xC3;
                    (h->hud[arg2].spr[1] + D_80179770)->y0 = 0xD6;
                }
            } else {
                (h->hud[arg2].spr[0] + D_80179770)->x0 = 0x74;
                (h->hud[arg2].spr[0] + D_80179770)->y0 = 0xD6;
                (h->hud[arg2].spr[1] + D_80179770)->x0 = 0xC3;
                (h->hud[arg2].spr[1] + D_80179770)->y0 = 0xD6;
            }
            (h->hud[arg2].spr[0] + D_80179770)->u0 = 0xC0;
            (h->hud[arg2].spr[0] + D_80179770)->v0 = 0x84;
            (h->hud[arg2].spr[0] + D_80179770)->w = 0x38;
            (h->hud[arg2].spr[0] + D_80179770)->h = 0xC;
            (h->hud[arg2].spr[1] + D_80179770)->u0 = D_80072228[D_80172378.credits[arg0]][0];
            (h->hud[arg2].spr[1] + D_80179770)->v0 = D_80072228[D_80172378.credits[arg0]][1];
            (h->hud[arg2].spr[1] + D_80179770)->w = 0xA;
            (h->hud[arg2].spr[1] + D_80179770)->h = 0xC;
        } else {
            D_80172804 = 2;
            if (arg1 != 0) {
                if (arg2 != 0) {
                    (h->hud[arg2].spr[0] + D_80179770)->x0 = 0x74;
                    (h->hud[arg2].spr[0] + D_80179770)->y0 = 0xD6;
                    (h->hud[arg2].spr[1] + D_80179770)->x0 = 0xC3;
                    (h->hud[arg2].spr[1] + D_80179770)->y0 = 0xD6;
                } else {
                    (h->hud[arg2].spr[0] + D_80179770)->x0 = 0x74;
                    (h->hud[arg2].spr[0] + D_80179770)->y0 = 0xD6;
                    (h->hud[arg2].spr[1] + D_80179770)->x0 = 0xC3;
                    (h->hud[arg2].spr[1] + D_80179770)->y0 = 0xD6;
                }
            } else {
                (h->hud[arg2].spr[0] + D_80179770)->x0 = 0x74;
                (h->hud[arg2].spr[0] + D_80179770)->y0 = 0xD6;
                (h->hud[arg2].spr[1] + D_80179770)->x0 = 0xC3;
                (h->hud[arg2].spr[1] + D_80179770)->y0 = 0xD6;
            }
            (h->hud[arg2].spr[0] + D_80179770)->u0 = 0x64;
            (h->hud[arg2].spr[0] + D_80179770)->v0 = 0x84;
            (h->hud[arg2].spr[0] + D_80179770)->w = 0x41;
            (h->hud[arg2].spr[0] + D_80179770)->h = 0xC;
            (h->hud[arg2].spr[1] + D_80179770)->u0 = D_80072228[D_80172378.credits[arg0]][0];
            (h->hud[arg2].spr[1] + D_80179770)->v0 = D_80072228[D_80172378.credits[arg0]][1];
            (h->hud[arg2].spr[1] + D_80179770)->w = 0xA;
            (h->hud[arg2].spr[1] + D_80179770)->h = 0xC;
        }
        break;
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
    case 16:
        if (arg1 != 0) {
                n = D_80172378.coins[arg0] % ((D_801859F0 & 0x1F) - 7);
            if (D_80172378.coins[arg0] == 0) {
                D_80172804 = 3;
                if (arg2 != 0) {
                    (h->hud[arg2].spr[0] + D_80179770)->x0 = 0xEC;
                    (h->hud[arg2].spr[0] + D_80179770)->y0 = 0x63;
                    (h->hud[arg2].spr[1] + D_80179770)->x0 = 0xFF;
                    (h->hud[arg2].spr[1] + D_80179770)->y0 = 0x72;
                    (h->hud[arg2].spr[2] + D_80179770)->x0 = 0xED;
                    (h->hud[arg2].spr[2] + D_80179770)->y0 = 0x82;
                } else {
                    (h->hud[arg2].spr[0] + D_80179770)->x0 = 0x20;
                    (h->hud[arg2].spr[0] + D_80179770)->y0 = 0x63;
                    (h->hud[arg2].spr[1] + D_80179770)->x0 = 0x33;
                    (h->hud[arg2].spr[1] + D_80179770)->y0 = 0x72;
                    (h->hud[arg2].spr[2] + D_80179770)->x0 = 0x21;
                    (h->hud[arg2].spr[2] + D_80179770)->y0 = 0x82;
                }
                (h->hud[arg2].spr[0] + D_80179770)->u0 = 0;
                (h->hud[arg2].spr[0] + D_80179770)->v0 = 0x84;
                (h->hud[arg2].spr[0] + D_80179770)->w = 0x30;
                (h->hud[arg2].spr[0] + D_80179770)->h = 0xC;
                (h->hud[arg2].spr[1] + D_80179770)->u0 = D_80072228[(D_801859F0 & 0x1F) - 7][0];
                (h->hud[arg2].spr[1] + D_80179770)->v0 = D_80072228[(D_801859F0 & 0x1F) - 7][1];
                (h->hud[arg2].spr[1] + D_80179770)->w = 0xA;
                (h->hud[arg2].spr[1] + D_80179770)->h = 0xC;
                (h->hud[arg2].spr[2] + D_80179770)->u0 = 0xC0;
                (h->hud[arg2].spr[2] + D_80179770)->v0 = 0x90;
                (h->hud[arg2].spr[2] + D_80179770)->w = 0x2E;
                (h->hud[arg2].spr[2] + D_80179770)->h = 0xC;
                break;
            }
            n = ((D_801859F0 & 0x1F) - 7) - n;
            if (n == 0) {
                D_80172804 = 3;
                if (arg2 != 0) {
                    (h->hud[arg2].spr[0] + D_80179770)->x0 = 0xEC;
                    (h->hud[arg2].spr[0] + D_80179770)->y0 = 0x63;
                    (h->hud[arg2].spr[1] + D_80179770)->x0 = 0xFF;
                    (h->hud[arg2].spr[1] + D_80179770)->y0 = 0x72;
                    (h->hud[arg2].spr[2] + D_80179770)->x0 = 0xED;
                    (h->hud[arg2].spr[2] + D_80179770)->y0 = 0x82;
                } else {
                    (h->hud[arg2].spr[0] + D_80179770)->x0 = 0x20;
                    (h->hud[arg2].spr[0] + D_80179770)->y0 = 0x63;
                    (h->hud[arg2].spr[1] + D_80179770)->x0 = 0x33;
                    (h->hud[arg2].spr[1] + D_80179770)->y0 = 0x72;
                    (h->hud[arg2].spr[2] + D_80179770)->x0 = 0x21;
                    (h->hud[arg2].spr[2] + D_80179770)->y0 = 0x82;
                }
                (h->hud[arg2].spr[0] + D_80179770)->u0 = 0;
                (h->hud[arg2].spr[0] + D_80179770)->v0 = 0x84;
                (h->hud[arg2].spr[0] + D_80179770)->w = 0x30;
                (h->hud[arg2].spr[0] + D_80179770)->h = 0xC;
                (h->hud[arg2].spr[1] + D_80179770)->u0 = D_80072228[(D_801859F0 & 0x1F) - 7][0];
                (h->hud[arg2].spr[1] + D_80179770)->v0 = D_80072228[(D_801859F0 & 0x1F) - 7][1];
                (h->hud[arg2].spr[1] + D_80179770)->w = 0xA;
                (h->hud[arg2].spr[1] + D_80179770)->h = 0xC;
                (h->hud[arg2].spr[2] + D_80179770)->u0 = 0xC0;
                (h->hud[arg2].spr[2] + D_80179770)->v0 = 0x90;
                (h->hud[arg2].spr[2] + D_80179770)->w = 0x2E;
                (h->hud[arg2].spr[2] + D_80179770)->h = 0xC;
            } else if (n == 1) {
                D_80172804 = 4;
                if (arg2 != 0) {
                    (h->hud[arg2].spr[0] + D_80179770)->x0 = 0xEC;
                    (h->hud[arg2].spr[0] + D_80179770)->y0 = 0x63;
                    (h->hud[arg2].spr[1] + D_80179770)->x0 = 0xFF;
                    (h->hud[arg2].spr[1] + D_80179770)->y0 = 0x72;
                    (h->hud[arg2].spr[2] + D_80179770)->x0 = 0xD8;
                    (h->hud[arg2].spr[2] + D_80179770)->y0 = 0x82;
                    (h->hud[arg2].spr[3] + D_80179770)->x0 = 0x10B;
                    (h->hud[arg2].spr[3] + D_80179770)->y0 = 0x82;
                } else {
                    (h->hud[arg2].spr[0] + D_80179770)->x0 = 0x20;
                    (h->hud[arg2].spr[0] + D_80179770)->y0 = 0x63;
                    (h->hud[arg2].spr[1] + D_80179770)->x0 = 0x33;
                    (h->hud[arg2].spr[1] + D_80179770)->y0 = 0x72;
                    (h->hud[arg2].spr[2] + D_80179770)->x0 = 0xC;
                    (h->hud[arg2].spr[2] + D_80179770)->y0 = 0x82;
                    (h->hud[arg2].spr[3] + D_80179770)->x0 = 0x3F;
                    (h->hud[arg2].spr[3] + D_80179770)->y0 = 0x82;
                }
                (h->hud[arg2].spr[0] + D_80179770)->u0 = 0;
                (h->hud[arg2].spr[0] + D_80179770)->v0 = 0x84;
                (h->hud[arg2].spr[0] + D_80179770)->w = 0x30;
                (h->hud[arg2].spr[0] + D_80179770)->h = 0xC;
                (h->hud[arg2].spr[1] + D_80179770)->u0 = D_80072228[1][0];
                (h->hud[arg2].spr[1] + D_80179770)->v0 = D_80072228[1][1];
                (h->hud[arg2].spr[1] + D_80179770)->w = 0xA;
                (h->hud[arg2].spr[1] + D_80179770)->h = 0xC;
                (h->hud[arg2].spr[2] + D_80179770)->u0 = 0x64;
                (h->hud[arg2].spr[2] + D_80179770)->v0 = 0x90;
                (h->hud[arg2].spr[2] + D_80179770)->w = 0x29;
                (h->hud[arg2].spr[2] + D_80179770)->h = 0xC;
                (h->hud[arg2].spr[3] + D_80179770)->u0 = 0xC0;
                (h->hud[arg2].spr[3] + D_80179770)->v0 = 0x9C;
                (h->hud[arg2].spr[3] + D_80179770)->w = 0x26;
                (h->hud[arg2].spr[3] + D_80179770)->h = 0xC;
            } else {
                D_80172804 = 4;
                if (arg2 != 0) {
                    (h->hud[arg2].spr[0] + D_80179770)->x0 = 0xEC;
                    (h->hud[arg2].spr[0] + D_80179770)->y0 = 0x63;
                    (h->hud[arg2].spr[1] + D_80179770)->x0 = 0xFF;
                    (h->hud[arg2].spr[1] + D_80179770)->y0 = 0x72;
                    (h->hud[arg2].spr[2] + D_80179770)->x0 = 0xD6;
                    (h->hud[arg2].spr[2] + D_80179770)->y0 = 0x82;
                    (h->hud[arg2].spr[3] + D_80179770)->x0 = 0x109;
                    (h->hud[arg2].spr[3] + D_80179770)->y0 = 0x82;
                } else {
                    (h->hud[arg2].spr[0] + D_80179770)->x0 = 0x20;
                    (h->hud[arg2].spr[0] + D_80179770)->y0 = 0x63;
                    (h->hud[arg2].spr[1] + D_80179770)->x0 = 0x33;
                    (h->hud[arg2].spr[1] + D_80179770)->y0 = 0x72;
                    (h->hud[arg2].spr[2] + D_80179770)->x0 = 8;
                    (h->hud[arg2].spr[2] + D_80179770)->y0 = 0x82;
                    (h->hud[arg2].spr[3] + D_80179770)->x0 = 0x3B;
                    (h->hud[arg2].spr[3] + D_80179770)->y0 = 0x82;
                }
                (h->hud[arg2].spr[0] + D_80179770)->u0 = 0;
                (h->hud[arg2].spr[0] + D_80179770)->v0 = 0x84;
                (h->hud[arg2].spr[0] + D_80179770)->w = 0x30;
                (h->hud[arg2].spr[0] + D_80179770)->h = 0xC;
                (h->hud[arg2].spr[1] + D_80179770)->u0 = D_80072228[n][0];
                (h->hud[arg2].spr[1] + D_80179770)->v0 = D_80072228[n][1];
                (h->hud[arg2].spr[1] + D_80179770)->w = 0xA;
                (h->hud[arg2].spr[1] + D_80179770)->h = 0xC;
                (h->hud[arg2].spr[2] + D_80179770)->u0 = 0x64;
                (h->hud[arg2].spr[2] + D_80179770)->v0 = 0x90;
                (h->hud[arg2].spr[2] + D_80179770)->w = 0x29;
                (h->hud[arg2].spr[2] + D_80179770)->h = 0xC;
                (h->hud[arg2].spr[3] + D_80179770)->u0 = 0xC0;
                (h->hud[arg2].spr[3] + D_80179770)->v0 = 0x90;
                (h->hud[arg2].spr[3] + D_80179770)->w = 0x2F;
                (h->hud[arg2].spr[3] + D_80179770)->h = 0xC;
            }
            break;
        }
        n = D_80172378.coins[arg0] % ((D_801859F0 & 0x1F) - 7);
        if (D_80172378.credits[arg0] == 0 && D_80172378.coins[arg0] == 0) {
            D_80172804 = 3;
            (h->hud[arg2].spr[0] + D_80179770)->x0 = 0x67;
            (h->hud[arg2].spr[0] + D_80179770)->y0 = 0xA8;
            (h->hud[arg2].spr[1] + D_80179770)->x0 = 0x9D;
            (h->hud[arg2].spr[1] + D_80179770)->y0 = 0xA8;
            (h->hud[arg2].spr[2] + D_80179770)->x0 = 0xAF;
            (h->hud[arg2].spr[2] + D_80179770)->y0 = 0xA8;
            (h->hud[arg2].spr[0] + D_80179770)->u0 = 0;
            (h->hud[arg2].spr[0] + D_80179770)->v0 = 0x84;
            (h->hud[arg2].spr[0] + D_80179770)->w = 0x30;
            (h->hud[arg2].spr[0] + D_80179770)->h = 0xC;
            (h->hud[arg2].spr[1] + D_80179770)->u0 = D_80072228[(D_801859F0 & 0x1F) - 7][0];
            (h->hud[arg2].spr[1] + D_80179770)->v0 = D_80072228[(D_801859F0 & 0x1F) - 7][1];
            (h->hud[arg2].spr[1] + D_80179770)->w = 0xA;
            (h->hud[arg2].spr[1] + D_80179770)->h = 0xC;
            (h->hud[arg2].spr[2] + D_80179770)->u0 = 0xC0;
            (h->hud[arg2].spr[2] + D_80179770)->v0 = 0x90;
            (h->hud[arg2].spr[2] + D_80179770)->w = 0x2E;
            (h->hud[arg2].spr[2] + D_80179770)->h = 0xC;
            break;
        }
        if (D_80172378.credits[arg0] < 2) {
            D_80172804 = 7;
            (h->hud[arg2].spr[7] + D_80179770)->x0 = 0x5C;
            (h->hud[arg2].spr[7] + D_80179770)->y0 = 0xD6;
            (h->hud[arg2].spr[8] + D_80179770)->x0 = 0xA5;
            (h->hud[arg2].spr[8] + D_80179770)->y0 = 0xD6;
            (h->hud[arg2].spr[9] + D_80179770)->x0 = 0xB4;
            (h->hud[arg2].spr[9] + D_80179770)->y0 = 0xD6;
            (h->hud[arg2].spr[10] + D_80179770)->x0 = 0xC0;
            (h->hud[arg2].spr[10] + D_80179770)->y0 = 0xD6;
            (h->hud[arg2].spr[11] + D_80179770)->x0 = 0xCC;
            (h->hud[arg2].spr[11] + D_80179770)->y0 = 0xD6;
            (h->hud[arg2].spr[12] + D_80179770)->x0 = 0xD8;
            (h->hud[arg2].spr[12] + D_80179770)->y0 = 0xD6;
            (h->hud[arg2].spr[13] + D_80179770)->x0 = 0xE4;
            (h->hud[arg2].spr[13] + D_80179770)->y0 = 0xD6;
            (h->hud[arg2].spr[7] + D_80179770)->u0 = 0xC0;
            (h->hud[arg2].spr[7] + D_80179770)->v0 = 0x84;
            (h->hud[arg2].spr[7] + D_80179770)->w = 0x38;
            (h->hud[arg2].spr[7] + D_80179770)->h = 0xC;
            (h->hud[arg2].spr[8] + D_80179770)->u0 = D_80072228[D_80172378.credits[arg0]][0];
            (h->hud[arg2].spr[8] + D_80179770)->v0 = D_80072228[D_80172378.credits[arg0]][1];
            (h->hud[arg2].spr[8] + D_80179770)->w = 0xA;
            (h->hud[arg2].spr[8] + D_80179770)->h = 0xC;
            (h->hud[arg2].spr[9] + D_80179770)->u0 = D_80072228[11][0];
            (h->hud[arg2].spr[9] + D_80179770)->v0 = D_80072228[11][1];
            (h->hud[arg2].spr[9] + D_80179770)->w = 0xA;
            (h->hud[arg2].spr[9] + D_80179770)->h = 0xC;
            (h->hud[arg2].spr[10] + D_80179770)->u0 = D_80072228[D_80172378.coins[arg0] % ((D_801859F0 & 0x1F) - 7)][0];
            (h->hud[arg2].spr[10] + D_80179770)->v0 = D_80072228[D_80172378.coins[arg0] % ((D_801859F0 & 0x1F) - 7)][1];
            (h->hud[arg2].spr[10] + D_80179770)->w = 0xA;
            (h->hud[arg2].spr[10] + D_80179770)->h = 0xC;
            (h->hud[arg2].spr[11] + D_80179770)->u0 = D_80072228[10][0];
            (h->hud[arg2].spr[11] + D_80179770)->v0 = D_80072228[10][1];
            (h->hud[arg2].spr[11] + D_80179770)->w = 0xA;
            (h->hud[arg2].spr[11] + D_80179770)->h = 0xC;
            (h->hud[arg2].spr[12] + D_80179770)->u0 = D_80072228[(D_801859F0 & 0x1F) - 7][0];
            (h->hud[arg2].spr[12] + D_80179770)->v0 = D_80072228[(D_801859F0 & 0x1F) - 7][1];
            (h->hud[arg2].spr[12] + D_80179770)->w = 0xA;
            (h->hud[arg2].spr[12] + D_80179770)->h = 0xC;
            (h->hud[arg2].spr[13] + D_80179770)->u0 = D_80072228[12][0];
            (h->hud[arg2].spr[13] + D_80179770)->v0 = D_80072228[12][1];
            (h->hud[arg2].spr[13] + D_80179770)->w = 0xA;
            (h->hud[arg2].spr[13] + D_80179770)->h = 0xC;
        } else if (D_80172378.credits[arg0] == 9) {
            D_80172804 = 2;
            (h->hud[arg2].spr[7] + D_80179770)->x0 = 0x5C;
            (h->hud[arg2].spr[7] + D_80179770)->y0 = 0xD6;
            (h->hud[arg2].spr[8] + D_80179770)->x0 = 0xA5;
            (h->hud[arg2].spr[8] + D_80179770)->y0 = 0xD6;
            (h->hud[arg2].spr[7] + D_80179770)->u0 = 0x64;
            (h->hud[arg2].spr[7] + D_80179770)->v0 = 0x84;
            (h->hud[arg2].spr[7] + D_80179770)->w = 0x41;
            (h->hud[arg2].spr[7] + D_80179770)->h = 0xC;
            (h->hud[arg2].spr[8] + D_80179770)->u0 = D_80072228[D_80172378.credits[arg0]][0];
            (h->hud[arg2].spr[8] + D_80179770)->v0 = D_80072228[D_80172378.credits[arg0]][1];
            (h->hud[arg2].spr[8] + D_80179770)->w = 0xA;
            (h->hud[arg2].spr[8] + D_80179770)->h = 0xC;
        } else {
            D_80172804 = 7;
            (h->hud[arg2].spr[7] + D_80179770)->x0 = 0x5C;
            (h->hud[arg2].spr[7] + D_80179770)->y0 = 0xD6;
            (h->hud[arg2].spr[8] + D_80179770)->x0 = 0xA5;
            (h->hud[arg2].spr[8] + D_80179770)->y0 = 0xD6;
            (h->hud[arg2].spr[9] + D_80179770)->x0 = 0xB4;
            (h->hud[arg2].spr[9] + D_80179770)->y0 = 0xD6;
            (h->hud[arg2].spr[10] + D_80179770)->x0 = 0xC0;
            (h->hud[arg2].spr[10] + D_80179770)->y0 = 0xD6;
            (h->hud[arg2].spr[11] + D_80179770)->x0 = 0xCC;
            (h->hud[arg2].spr[11] + D_80179770)->y0 = 0xD6;
            (h->hud[arg2].spr[12] + D_80179770)->x0 = 0xD8;
            (h->hud[arg2].spr[12] + D_80179770)->y0 = 0xD6;
            (h->hud[arg2].spr[13] + D_80179770)->x0 = 0xE4;
            (h->hud[arg2].spr[13] + D_80179770)->y0 = 0xD6;
            (h->hud[arg2].spr[7] + D_80179770)->u0 = 0x64;
            (h->hud[arg2].spr[7] + D_80179770)->v0 = 0x84;
            (h->hud[arg2].spr[7] + D_80179770)->w = 0x41;
            (h->hud[arg2].spr[7] + D_80179770)->h = 0xC;
            (h->hud[arg2].spr[8] + D_80179770)->u0 = D_80072228[D_80172378.credits[arg0]][0];
            (h->hud[arg2].spr[8] + D_80179770)->v0 = D_80072228[D_80172378.credits[arg0]][1];
            (h->hud[arg2].spr[8] + D_80179770)->w = 0xA;
            (h->hud[arg2].spr[8] + D_80179770)->h = 0xC;
            (h->hud[arg2].spr[9] + D_80179770)->u0 = D_80072228[11][0];
            (h->hud[arg2].spr[9] + D_80179770)->v0 = D_80072228[11][1];
            (h->hud[arg2].spr[9] + D_80179770)->w = 0xA;
            (h->hud[arg2].spr[9] + D_80179770)->h = 0xC;
            (h->hud[arg2].spr[10] + D_80179770)->u0 = D_80072228[D_80172378.coins[arg0] % ((D_801859F0 & 0x1F) - 7)][0];
            (h->hud[arg2].spr[10] + D_80179770)->v0 = D_80072228[D_80172378.coins[arg0] % ((D_801859F0 & 0x1F) - 7)][1];
            (h->hud[arg2].spr[10] + D_80179770)->w = 0xA;
            (h->hud[arg2].spr[10] + D_80179770)->h = 0xC;
            (h->hud[arg2].spr[11] + D_80179770)->u0 = D_80072228[10][0];
            (h->hud[arg2].spr[11] + D_80179770)->v0 = D_80072228[10][1];
            (h->hud[arg2].spr[11] + D_80179770)->w = 0xA;
            (h->hud[arg2].spr[11] + D_80179770)->h = 0xC;
            (h->hud[arg2].spr[12] + D_80179770)->u0 = D_80072228[(D_801859F0 & 0x1F) - 7][0];
            (h->hud[arg2].spr[12] + D_80179770)->v0 = D_80072228[(D_801859F0 & 0x1F) - 7][1];
            (h->hud[arg2].spr[12] + D_80179770)->w = 0xA;
            (h->hud[arg2].spr[12] + D_80179770)->h = 0xC;
            (h->hud[arg2].spr[13] + D_80179770)->u0 = D_80072228[12][0];
            (h->hud[arg2].spr[13] + D_80179770)->v0 = D_80072228[12][1];
            (h->hud[arg2].spr[13] + D_80179770)->w = 0xA;
            (h->hud[arg2].spr[13] + D_80179770)->h = 0xC;
        }
        switch ((D_801859F0 >> 8) & 3) {
        case 0:
        case 2:
            if (arg2 == 0) {
                for (i = 0; i < D_80172804; i++) {
                    func_8005018C(D_80179768 + 0x70, &h->hud[arg0].spr[i + 7][D_80179770]);
                }
            }
            break;
        case 1:
            for (i = 0; i < D_80172804; i++) {
                if (arg0 != 0) {
                    h->hud[arg0].spr[i + 7][D_80179770].x0 += 0x50;
                } else {
                    h->hud[arg0].spr[i + 7][D_80179770].x0 -= 0x54;
                }
                func_8005018C(D_80179768 + 0x70, &h->hud[arg0].spr[i + 7][D_80179770]);
            }
            break;
        }
        if (D_80172378.credits[arg0] != 0) {
            D_80172804 = 0;
            break;
        }
        n = ((D_801859F0 & 0x1F) - 7) - n;
        if (n == 0) {
            D_80172804 = 3;
            if (((D_801859F0 >> 8) & 3) == 1) {
                (h->hud[arg2].spr[0] + D_80179770)->x0 = 0x88;
                (h->hud[arg2].spr[0] + D_80179770)->y0 = 0xA8;
                (h->hud[arg2].spr[1] + D_80179770)->x0 = 0x9B;
                (h->hud[arg2].spr[1] + D_80179770)->y0 = 0xA8;
                (h->hud[arg2].spr[2] + D_80179770)->x0 = 0x89;
                (h->hud[arg2].spr[2] + D_80179770)->y0 = 0xA8;
            } else {
                (h->hud[arg2].spr[0] + D_80179770)->x0 = 0x67;
                (h->hud[arg2].spr[0] + D_80179770)->y0 = 0xA8;
                (h->hud[arg2].spr[1] + D_80179770)->x0 = 0x9D;
                (h->hud[arg2].spr[1] + D_80179770)->y0 = 0xA8;
                (h->hud[arg2].spr[2] + D_80179770)->x0 = 0xAF;
                (h->hud[arg2].spr[2] + D_80179770)->y0 = 0xA8;
            }
            (h->hud[arg2].spr[0] + D_80179770)->u0 = 0;
            (h->hud[arg2].spr[0] + D_80179770)->v0 = 0x84;
            (h->hud[arg2].spr[0] + D_80179770)->w = 0x30;
            (h->hud[arg2].spr[0] + D_80179770)->h = 0xC;
            (h->hud[arg2].spr[1] + D_80179770)->u0 = D_80072228[(D_801859F0 & 0x1F) - 7][0];
            (h->hud[arg2].spr[1] + D_80179770)->v0 = D_80072228[(D_801859F0 & 0x1F) - 7][1];
            (h->hud[arg2].spr[1] + D_80179770)->w = 0xA;
            (h->hud[arg2].spr[1] + D_80179770)->h = 0xC;
            (h->hud[arg2].spr[2] + D_80179770)->u0 = 0xC0;
            (h->hud[arg2].spr[2] + D_80179770)->v0 = 0x90;
            (h->hud[arg2].spr[2] + D_80179770)->w = 0x2E;
            (h->hud[arg2].spr[2] + D_80179770)->h = 0xC;
        }
        if (n == 1) {
            D_80172804 = 4;
            if (((D_801859F0 >> 8) & 3) == 1) {
                (h->hud[arg2].spr[0] + D_80179770)->x0 = 0x88;
                (h->hud[arg2].spr[0] + D_80179770)->y0 = 0x99;
                (h->hud[arg2].spr[1] + D_80179770)->x0 = 0x9B;
                (h->hud[arg2].spr[1] + D_80179770)->y0 = 0xA8;
                (h->hud[arg2].spr[2] + D_80179770)->x0 = 0x74;
                (h->hud[arg2].spr[2] + D_80179770)->y0 = 0xB7;
                (h->hud[arg2].spr[3] + D_80179770)->x0 = 0xA7;
                (h->hud[arg2].spr[3] + D_80179770)->y0 = 0xB7;
            } else {
                (h->hud[arg2].spr[0] + D_80179770)->x0 = 0x50;
                (h->hud[arg2].spr[0] + D_80179770)->y0 = 0xA8;
                (h->hud[arg2].spr[1] + D_80179770)->x0 = 0x8A;
                (h->hud[arg2].spr[1] + D_80179770)->y0 = 0xA8;
                (h->hud[arg2].spr[2] + D_80179770)->x0 = 0x9E;
                (h->hud[arg2].spr[2] + D_80179770)->y0 = 0xA8;
                (h->hud[arg2].spr[3] + D_80179770)->x0 = 0xCF;
                (h->hud[arg2].spr[3] + D_80179770)->y0 = 0xA8;
            }
            (h->hud[arg2].spr[0] + D_80179770)->u0 = 0;
            (h->hud[arg2].spr[0] + D_80179770)->v0 = 0x84;
            (h->hud[arg2].spr[0] + D_80179770)->w = 0x30;
            (h->hud[arg2].spr[0] + D_80179770)->h = 0xC;
            (h->hud[arg2].spr[1] + D_80179770)->u0 = D_80072228[1][0];
            (h->hud[arg2].spr[1] + D_80179770)->v0 = D_80072228[1][1];
            (h->hud[arg2].spr[1] + D_80179770)->w = 0xA;
            (h->hud[arg2].spr[1] + D_80179770)->h = 0xC;
            (h->hud[arg2].spr[2] + D_80179770)->u0 = 0x64;
            (h->hud[arg2].spr[2] + D_80179770)->v0 = 0x90;
            (h->hud[arg2].spr[2] + D_80179770)->w = 0x29;
            (h->hud[arg2].spr[2] + D_80179770)->h = 0xC;
            (h->hud[arg2].spr[3] + D_80179770)->u0 = 0xC0;
            (h->hud[arg2].spr[3] + D_80179770)->v0 = 0x9C;
            (h->hud[arg2].spr[3] + D_80179770)->w = 0x25;
            (h->hud[arg2].spr[3] + D_80179770)->h = 0xC;
        } else {
            D_80172804 = 4;
            if (((D_801859F0 >> 8) & 3) == 1) {
                (h->hud[arg2].spr[0] + D_80179770)->x0 = 0x88;
                (h->hud[arg2].spr[0] + D_80179770)->y0 = 0x99;
                (h->hud[arg2].spr[1] + D_80179770)->x0 = 0x9B;
                (h->hud[arg2].spr[1] + D_80179770)->y0 = 0xA8;
                (h->hud[arg2].spr[2] + D_80179770)->x0 = 0x70;
                (h->hud[arg2].spr[2] + D_80179770)->y0 = 0xB7;
                (h->hud[arg2].spr[3] + D_80179770)->x0 = 0xA3;
                (h->hud[arg2].spr[3] + D_80179770)->y0 = 0xB7;
            } else {
                (h->hud[arg2].spr[0] + D_80179770)->x0 = 0x50;
                (h->hud[arg2].spr[0] + D_80179770)->y0 = 0xA8;
                (h->hud[arg2].spr[1] + D_80179770)->x0 = 0x8A;
                (h->hud[arg2].spr[1] + D_80179770)->y0 = 0xA8;
                (h->hud[arg2].spr[2] + D_80179770)->x0 = 0x9E;
                (h->hud[arg2].spr[2] + D_80179770)->y0 = 0xA8;
                (h->hud[arg2].spr[3] + D_80179770)->x0 = 0xCF;
                (h->hud[arg2].spr[3] + D_80179770)->y0 = 0xA8;
            }
            (h->hud[arg2].spr[0] + D_80179770)->u0 = 0;
            (h->hud[arg2].spr[0] + D_80179770)->v0 = 0x84;
            (h->hud[arg2].spr[0] + D_80179770)->w = 0x30;
            (h->hud[arg2].spr[0] + D_80179770)->h = 0xC;
            (h->hud[arg2].spr[1] + D_80179770)->u0 = D_80072228[n][0];
            (h->hud[arg2].spr[1] + D_80179770)->v0 = D_80072228[n][1];
            (h->hud[arg2].spr[1] + D_80179770)->w = 0xA;
            (h->hud[arg2].spr[1] + D_80179770)->h = 0xC;
            (h->hud[arg2].spr[2] + D_80179770)->u0 = 0x64;
            (h->hud[arg2].spr[2] + D_80179770)->v0 = 0x90;
            (h->hud[arg2].spr[2] + D_80179770)->w = 0x29;
            (h->hud[arg2].spr[2] + D_80179770)->h = 0xC;
            (h->hud[arg2].spr[3] + D_80179770)->u0 = 0xC0;
            (h->hud[arg2].spr[3] + D_80179770)->v0 = 0x90;
            (h->hud[arg2].spr[3] + D_80179770)->w = 0x2E;
            (h->hud[arg2].spr[3] + D_80179770)->h = 0xC;
        }
        break;
    case 17:
        break;
    }
}
