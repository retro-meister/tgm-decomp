#include "game.h"

typedef struct {
    u8 data[0x5DC8];
} PlayerBufA;

typedef struct {
    u8 data[0x11F88];
} PlayerBufB;

typedef struct {
    u8 data[0x98C];
} Panel;

extern PlayerBufA D_800E8370[2];
extern PlayerBufB D_800F3F00[2];
extern SPRT_16 D_80124B70[2][800];
extern Panel D_80120FF0[2];
extern Panel D_80122310[2];
extern Panel D_80123630[2];

void func_80015DF8(PlayerState *p, PlayerBufA *a, PlayerBufB *b);
void func_80017A24(Panel *panel);

void func_8001A0FC(void) {
    s32 i;
    s32 j;
    SPRT_16 *sp;

    for (i = 0; i < 2; i++) {
        D_80176938[i].unk_34 = i;
        func_80015DF8(&D_80176938[i], &D_800E8370[i], &D_800F3F00[i]);
        sp = D_80124B70[i];
        for (j = 0; j < 800; j++, sp++) {
            SetLineF2(sp);
            sp->r0 = 0x80;
            sp->g0 = 0x80;
            sp->b0 = 0x80;
        }
        func_80017A24(&D_80120FF0[i]);
        func_80017A24(&D_80122310[i]);
        func_80017A24(&D_80123630[i]);
    }
}
