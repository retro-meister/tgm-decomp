#include "game.h"

extern u32 D_801859A0;
extern u8 D_801C006B;
extern u8 D_8013C745;
extern s16 D_8013C748[8];

void func_8003EDF4(s16 arg0) {
    if (!(D_801859A0 & 0x10)) {
        if (D_801C006B == 0 || (D_801859F0 >> 6) & 1) {
            D_8013C748[D_8013C745] = arg0;
            D_8013C745 = (D_8013C745 + 1) & 7;
        }
    }
}
