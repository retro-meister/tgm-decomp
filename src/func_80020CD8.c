#include "game.h"

void func_8006DCFC(u8 bits);
void func_8006DD2C(u8 bits);

void func_80020CD8(void) {
    CoinState *cs = &D_80172378;

    switch (cs->unk_08) {
    case 0:
        if ((u16)cs->unk_0A != 0) {
            cs->unk_08 = 1;
            cs->unk_09 = 0x20;
            func_8006DCFC(1);
        }
        break;
    case 1:
        if (--cs->unk_09 == 0) {
            cs->unk_09 = 0x20;
            cs->unk_08++;
            func_8006DD2C(1);
            cs->unk_0A--;
        }
        break;
    case 2:
        if (--cs->unk_09 == 0) {
            cs->unk_08 = 0;
        }
        break;
    }
}
