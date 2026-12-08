#include "game.h"

s32 func_8006DCC8(void);
void func_8003F028(s32 arg0, s32 arg1, s32 arg2);
void func_80020454(s32 arg0);
void func_8002058C(s32 arg0);
void func_800206A4(s32 arg0);

void func_800207BC(s32 arg0) {
    s32 buttons = func_8006DCC8();
    CoinState *cs = &D_80172378;

    switch (cs->unk_01) {
    case 0:
        if (buttons & 0x20) {
            cs->unk_01 = 1;
        }
        break;
    case 1:
        if (!(buttons & 0x20)) {
            cs->unk_01 = 0;
            func_8003F028(0, 7, -1);
            if ((D_801859F0 & 0x1F) != 17) {
                cs->unk_14++;
                switch (D_801C0068) {
                case 4:
                    func_8002058C(arg0);
                    break;
                case 5:
                    func_800206A4(arg0);
                    break;
                case 0:
                default:
                    func_80020454(arg0);
                    break;
                }
            }
        }
        break;
    }
}
