#include "common.h"

typedef struct {
    u16 x;
    u16 y;
    s16 unk_04;
    s16 unk_06;
} Unk8007A0F0;

extern Unk8007A0F0 D_8007A0F0[];

u16 func_80051DCC(s32 arg0) {
    s16 x = D_8007A0F0[arg0].x;
    s16 y = D_8007A0F0[arg0].y;
    return ((0 & 3) << 7) | ((1 & 3) << 5) | ((y & 0x100) >> 4) | ((x & 0x3FF) >> 6) | ((y & 0x200) << 2);
}
