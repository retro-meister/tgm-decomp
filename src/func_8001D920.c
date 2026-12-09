#include "game.h"
extern CoinState D_80172378;
extern SysConfig D_801C0068;
extern s32 D_801C1208;
extern u16 D_801859F0;
extern u16 D_801C2120[2];

void func_800209C0(s32 arg0, s32 arg1);

s32 func_8001D920(s32 player) {
    s32 flags = D_801C1208;
    s32 mask;
    s32 mode;

    if (!(flags & 2)) {
        if (flags & 0x20) {
            return 0;
        }
        mask = 0x400;
        if (player == 0) {
            mask = 0x200;
        }
        mode = D_801859F0 & 0x1F;
        if (mode == 0x11 || D_80172378.credits[player] != 0) {
            if ((D_801C2120[player] & 0x800) && !(flags & mask)) {
                if (mode != 0x11) {
                    func_800209C0(player, D_801C0068.unk_0E[player]);
                } else {
                    D_80172378.unk_18++;
                }
                return 1;
            }
        }
    }
    return 0;
}
