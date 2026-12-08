#include "game.h"

typedef struct {
    u8 pad_00[0xC];
    u16 unk_0C;
    u16 unk_0E;
} Unk801606D0;

extern Unk801606D0 *D_801606D0[2];
extern u16 D_8007A6D0[];

void func_80055EEC(void *dst, s32 c, s32 n);

void func_80053178(PlayerState *p) {
    Unk801606D0 *s;
    s32 n;
    s32 idx;

    idx = p->unk_34;
    D_801606D0[0] = (Unk801606D0 *)0x801DEFD0;
    D_801606D0[1] = (Unk801606D0 *)0x801E7400;
    s = D_801606D0[idx];
    func_80055EEC(s, 0, 0xB4);
    n = 0;
    if (D_801C1208 & 0x100) {
        n = p->unk_34 + 1;
    }
    s->unk_0C = n;
    s->unk_0E = D_8007A6D0[n];
}
