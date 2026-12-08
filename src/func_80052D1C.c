#include "game.h"

typedef struct {
    u8 pad_00[0x14];
    u8 unk_14;
} Unk52D1CArg0;

typedef struct {
    s16 x;
    s16 y;
} Pos2D;

typedef struct {
    SPRT sprt[2][13];
    DR_TPAGE tpage[2];
} Unk801602A0;

extern Pos2D D_8007A178[4][7];
extern u8 D_8007A308[7];
extern Unk801602A0 D_801602A0[2];
extern u32 *D_80179768;

char *func_800295B8(u32 val);
void func_80046524(u16 x, u16 y, char *str, s32 color);
void func_8005018C(u32 *ot, void *prim);

void func_80052D1C(Unk52D1CArg0 *arg0, PlayerState *p) {
    char buf[64];
    s32 i;
    s32 mode;
    u32 *ot;
    Unk801602A0 *hud;
    Pos2D *pos;
    SPRT *sp;

    ot = &D_80179768[0x1D];
    mode = ((D_801C1208 & 0x100) != 0) ? 2 : 0;
    hud = &D_801602A0[D_80179770];

    for (i = 0; i < 7; i++) {
        pos = &D_8007A178[mode + p->unk_34][i];
        if (i == 1) {
            if (arg0->unk_14 & 7) {
                D_8007A308[1] = ((arg0->unk_14 & 7) >> 1) + 3;
            } else {
                D_8007A308[1] = 6;
            }
        }
        if (i == 3) {
            if (arg0->unk_14 & 0x70) {
                D_8007A308[3] = ((arg0->unk_14 & 0x70) >> 5) + 7;
            } else {
                D_8007A308[3] = 10;
            }
        }
        sp = &hud->sprt[p->unk_34][D_8007A308[i]];
        sp->x0 = pos->x;
        sp->y0 = pos->y;
        func_8005018C(ot, sp);
    }
    func_8005018C(ot, &hud->tpage[p->unk_34]);

    pos = &D_8007A178[mode + p->unk_34][0];
    strcpy(buf, func_800295B8(p->unk_58));
    func_80046524(pos->x, 158, buf, 0xFF);
}
