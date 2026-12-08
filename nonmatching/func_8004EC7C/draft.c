#include "game.h"

typedef struct {
    s32 unk_00;
    u8 pad_04[4];
    s32 unk_08;
    u8 buf[0x100];
    u8 pad_10C[0x418 - 0x10C];
} Channel;

extern s16 D_801C42C4;
extern s32 D_801722F8;
extern s32 D_801C0060;
extern Channel D_801C42D0[6];

void func_80055EEC(void *dst, s32 c, s32 n);

void func_8004EC7C(void) {
    s32 i;

    D_801C42C4 = 6;
    D_801722F8 = 0;
    D_801C0060 = 0;
    for (i = 0; i < 6; i++) {
        D_801C42D0[i].unk_00 = 0;
        D_801C42D0[i].unk_08 = 0;
        func_80055EEC(D_801C42D0[i].buf, 0, 0x100);
    }
}
