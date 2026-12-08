#include "game.h"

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

extern u16 D_801C2128[2];
extern u8 *D_80179768;
extern s32 D_80179770;
extern u8 D_80073E80[3][6][2];
extern u8 D_80073EB0[7][2];

void func_8005018C(u8 *ot, void *prim);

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
