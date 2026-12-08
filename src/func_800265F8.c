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
extern s32 D_80172804;
extern u8 D_80072228[][2];

void func_8005018C(u8 *ot, void *prim);
void func_80022E70(s32 arg0, s32 arg1, s32 arg2);
void func_80024A30(s32 arg0, s32 arg1, s32 arg2);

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
