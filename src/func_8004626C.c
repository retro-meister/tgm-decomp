#include "game.h"

typedef struct {
    POLY_G4 bg[2];
    POLY_G4 shadeA[6];
    POLY_G4 shadeB[6];
    SPRT spr[2];
    SPRT row[2][3];
    DR_TPAGE tpage[2];
} HudShades;

typedef struct {
    u8 pad_00[0xC];
    u16 unk_0C;
    u8 unk_0E;
    u8 pad_0F[0x5];
} NvEntry;

extern HudShades D_80170698[2];
extern u8 *D_80179768;
extern u8 *D_8013C7D8;
extern NvEntry D_80170330[3];
extern NvEntry D_80171198[3];
extern DR_TPAGE D_8013D878[2];
extern DR_TPAGE D_8013D888[2];

void func_8005018C(void *ot, void *prim);
void func_800452C8(void);
void func_80045CD0(void);
void func_800406E0(void);

void func_8004626C(void) {
    HudShades *h = &D_80170698[D_80179770];
    POLY_G4 *p;
    s32 i;
    s32 hit;

    func_800452C8();
    func_80045CD0();
    D_8013C7D8 = D_80179768 + 0x180;
    for (i = 0; i < 6; i++) {
        hit = 0;
        if (i < 3) {
            if (D_80170330[i].unk_0C >= D_80073CC4[9]) {
                hit = 1;
            }
        } else if (D_80171198[i - 3].unk_0C >= D_80073CC4[9]) {
            hit = 1;
        }
        p = &h->shadeA[i];
        if (hit) {
            func_8005881C(p, 1);
            p->g0 = 0x10;
            p->g1 = 0x10;
            p->g2 = 0x80;
            p->g3 = 0x80;
            p->r0 = 0;
            p->b0 = 0;
            p->r1 = 0;
            p->b1 = 0;
            p->r2 = 0;
            p->b2 = 0;
            p->r3 = 0;
            p->b3 = 0;
            func_8005018C(D_8013C7D8 + 4, p);
        }
    }
    func_8005018C(D_8013C7D8 + 4, &D_8013D888[D_80179770]);
    for (i = 0; i < 6; i++) {
        hit = 0;
        if (i < 3) {
            if (D_80170330[i].unk_0C >= D_80073CC4[9]) {
                hit = 1;
            }
        } else if (D_80171198[i - 3].unk_0C >= D_80073CC4[9]) {
            hit = 1;
        }
        p = &h->shadeA[i];
        if (!hit) {
            func_8005881C(p, 1);
            p->r0 = 8;
            p->g0 = 8;
            p->b0 = 8;
            p->r1 = 8;
            p->g1 = 8;
            p->b1 = 8;
            p->r2 = 0x80;
            p->g2 = 0x80;
            p->b2 = 0x80;
            p->r3 = 0x80;
            p->g3 = 0x80;
            p->b3 = 0x80;
            func_8005018C(D_8013C7D8 + 4, p);
        }
    }
    func_8005018C(D_8013C7D8 + 4, &D_8013D878[D_80179770]);
    func_800406E0();
}
