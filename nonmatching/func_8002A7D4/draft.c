#include "game.h"

typedef struct {
    u16 enable;
    u16 x;
    u16 y;
} HudPos;

extern HudPos D_800724DC[][2][3];
extern POLY_G4 D_8012B428[2][4];
extern u8 *D_80179768;
extern s16 D_80072548;
extern char D_8006E524[];
extern PlayerState D_80176EE0;

void func_80028518(s32 x, s32 y, u8 *str, PlayerState *ps);
void func_8005018C(u8 *ot, void *prim);

void func_8002A7D4(u8 arg0) {
    HudPos *pos[2];
    char buf[8];
    PlayerState *ps0;
    POLY_G4 *row;
    u8 *ot;
    PlayerState *ps;
    POLY_G4 *bg;
    POLY_G4 *bar;
    s16 i;
    s16 lv;
    s16 lim;
    s16 n;
    s32 v;
    u16 x;
    u16 y;

    ps0 = D_80176938;
    ot = D_80179768 + 0x180;
    pos[0] = D_800724DC[arg0][0];
    pos[1] = D_800724DC[arg0][1];
    if (arg0 == 0 && (D_801C1208 & 0x400)) {
        ps0 = &D_80176EE0;
        pos[0] = D_800724DC[0][1];
    }
    row = D_8012B428[D_80179770];
    for (i = 0; i < 2; i++) {
        if (arg0 == 0 && i != 0) {
            continue;
        }
        ps = &D_80176EE0;
        bg = &row[i];
        bar = &row[i + 2];
        if (i == 0) {
            ps = ps0;
        }
        if (ps->unk_62 > D_80073CC4[9]) {
            ps->unk_62 = D_80073CC4[9];
        }
        v = D_80072C84[(s16)ps->unk_62] / 0x10000;
        if (v >= 0) {
            lv = v;
            if (v > 20) {
                lv = 20;
            }
        } else {
            lv = 0;
        }
        if (ps->flags & 0x800000) {
            lv = 20;
        }
        if (pos[i][1].enable != 0) {
            x = pos[i][1].x;
            y = pos[i][1].y;
            bg->x0 = x;
            bg->y0 = y;
            bg->x1 = x + 22;
            bg->y1 = y;
            bg->x2 = x;
            bg->y2 = y + 2;
            bg->x3 = x + 22;
            bg->y3 = y + 2;
            x++;
            if (lv >= 20) {
                if (D_80072548 < 2) {
                    bar->r0 = 0x60;
                    bar->g0 = 0xC0;
                    bar->b0 = 0x60;
                    bar->r1 = 0x60;
                    bar->g1 = 0xC0;
                    bar->b1 = 0x60;
                } else {
                    bar->r0 = 0xC0;
                    bar->g0 = 0xC0;
                    bar->b0 = 0;
                    bar->r1 = 0xC0;
                    bar->g1 = 0xC0;
                    bar->b1 = 0;
                }
                D_80072548 = (D_80072548 + 1) % 4;
            } else {
                bar->r0 = 0x60;
                bar->g0 = 0xC0;
                bar->b0 = 0x60;
                bar->r1 = 0x60;
                bar->g1 = 0xC0;
                bar->b1 = 0x60;
            }
            bar->x0 = x;
            bar->y0 = y;
            bar->x1 = x + lv;
            bar->y1 = y;
            bar->x2 = x;
            bar->y2 = y + 2;
            bar->x3 = x + lv;
            bar->y3 = y + 2;
            func_8005018C(ot + 4, bg);
            func_8005018C(ot, bar);
        }
        n = ps->unk_66;
        if (D_80073CC4[(s16)(n < 10 ? n : 9)] > D_80073CC4[9]) {
            lim = D_80073CC4[9];
        } else {
            lim = D_80073CC4[(s16)(n < 10 ? n : 9)];
        }
        if (lim < ps->unk_62) {
            ps->unk_62 = lim;
        }
        if (pos[i][0].enable != 0) {
            x = pos[i][0].x;
            y = pos[i][0].y;
            sprintf(buf, D_8006E524, ps->unk_62);
            func_80028518(x, y, buf, ps);
        }
        if (pos[i][2].enable != 0) {
            x = pos[i][2].x;
            y = pos[i][2].y;
            sprintf(buf, D_8006E524, lim);
            func_80028518(x, y, buf, ps);
        }
    }
}
