#include "common.h"

typedef struct {
    u8 flags;
    u8 unk_01;
    s16 unk_02;
    u8 coins[2];
    u8 credits[2];
    u8 unk_08;
    u8 unk_09;
    s16 unk_0A;
    s16 unk_0C;
    u8 pad_0E[2];
    s32 unk_10;
    s32 unk_14;
    s32 unk_18;
} CoinState;

typedef struct {
    u8 region;
    u8 pad_01[0x0D];
    u8 unk_0E[2];
} SysConfig;

typedef struct {
    u8 pad_00[0x48];
    u16 state[8];
} Process;

extern CoinState D_80172378;
extern SysConfig D_801C0068;
extern s32 D_801C1208;
extern u16 D_801859F0;
extern u16 D_801C2120[2];
extern Process *D_801711D4;

void func_800209C0(s32 arg0, s32 arg1);
void func_80020B34(void);
void func_80059000(s32 arg0);

s32 func_80032464(s32 player) {
    if ((D_801859F0 & 0x1F) == 0x11) {
        if (D_801711D4->state[0] >= 1 && D_801711D4->state[0] <= 4) {
            if ((D_801C2120[player] & 0x800) && !(D_801C1208 & 0x20)) {
                D_80172378.unk_18++;
                func_80020B34();
                return 1;
            }
        } else if ((D_801C2120[player] & 0x800) && !(D_801C1208 & 0x20)) {
            func_80059000(0);
            D_801711D4->state[0] = 1;
        }
    } else if (D_80172378.credits[player] != 0 && (D_801C2120[player] & 0x800) && !(D_801C1208 & 0x20)) {
        func_800209C0(player, D_801C0068.unk_0E[player]);
        func_80020B34();
        return 1;
    }
    return 0;
}
