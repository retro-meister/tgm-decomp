#include "game.h"

typedef struct {
    u32 hdr;
    u8 pad_04[4];
    u8 unk_08[4];
    u8 work[0x400];
    u8 pad_40C[0xC];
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
        D_801C42D0[i].hdr = 0;
        *(u32 *)D_801C42D0[i].unk_08 = 0;
        func_80055EEC(D_801C42D0[i].work, 0, 0x100);
    }
}
