#include "game.h"

typedef struct {
    s16 unk_00;
    s16 unk_02;
    u32 unk_04;
    u32 unk_08;
    s16 unk_0C;
    s32 unk_10;
} Unk8013C780;

extern Unk8013C780 D_8013C780;
extern u16 D_800741F0;
extern s32 D_800741B8[10];

void func_80040678(s16 a, s16 b) {
    char buf[64];
    D_8013C780.unk_00 = a;
    D_8013C780.unk_0C = b;
    D_8013C780.unk_04 = 0x801C9000;
    D_8013C780.unk_08 = 0x801C9000;
    D_8013C780.unk_02 = D_800741F0 ^ 1;
    D_8013C780.unk_10 = D_800741B8[b];
}
