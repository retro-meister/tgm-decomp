#include "game.h"

typedef struct {
    s32 unk_00;
    s32 unk_04;
    s32 unk_08;
    s16 unk_0C;
    s16 unk_0E;
    s32 unk_10;
} NvEntry;

extern NvEntry D_800746D8[6];
extern NvEntry D_80170330[3];
extern NvEntry D_80171198[3];

void func_80044F94(void);
void func_800403D0(s32);
s32 func_80044854(s16);
void func_800448C8(void);

void func_80044630(s32 arg0) {
    s32 i;

    switch (arg0) {
    case -1:
        for (i = 0; i < 3; i++) {
            D_800746D8[i].unk_0C = D_80073CC4[2 - i];
            D_800746D8[i + 3].unk_0C = D_80073CC4[2 - i];
            D_80170330[i] = D_800746D8[i];
            D_80171198[i] = D_800746D8[i + 3];
        }
        break;
    case 0:
        for (i = 0; i < 3; i++) {
            D_800746D8[i].unk_0C = D_80073CC4[2 - i];
            D_800746D8[i + 3].unk_0C = D_80073CC4[2 - i];
            D_80170330[i] = D_800746D8[i];
            D_80171198[i] = D_800746D8[i + 3];
        }
        func_80044F94();
        break;
    case 1:
        func_800403D0(func_80044854(D_80171198[0].unk_0C) | 0x100);
        break;
    case 2:
        func_800448C8();
        break;
    }
}
