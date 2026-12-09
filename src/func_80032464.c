#include "game.h"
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
