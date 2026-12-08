#include "game.h"

extern u8 *D_80179768;
extern u16 D_80172248;
extern u8 D_8017036C;
extern char D_8006E4AC[];

void func_80022E00(char *str, s32 y);
void func_8005018C(u8 *ot, void *prim);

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
                func_80022E00(D_8006E4AC, 0xE4);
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
