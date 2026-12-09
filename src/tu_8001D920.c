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

void func_8001DA04(void) {
    RECT *rect;
    u32 c0;
    u32 c1;
    u32 c2;
    s32 level;
    s32 i;
    s32 j;
    s32 x;
    s32 y;

    rect = (RECT *)0x1F800000;
    level = 0x1F00;
    while (1) {
        i = 0;
        func_8005186C();
        rect->y = 0x1F8;
        y = 0x1F8;
        rect->w = 1;
        rect->h = 1;
        do {
            j = level >> 8;
            rect->y = y;
            c0 = (j << 10) | (j << 5) | 0x1F;
            for (j = 1, x = 0x15; j < 11; j++, x += 0x10) {
                rect->x = x;
                LoadImage(rect, &c0);
            }
            j = level >> 8;
            c1 = (0x1F << 10) | (j << 5) | j;
            rect->y++;
            for (j = 1, x = 0x15; j < 11; j++, x += 0x10) {
                rect->x = x;
                LoadImage(rect, &c1);
            }
            j = level >> 8;
            c2 = (j << 10) | (0x1F << 5) | j;
            rect->y++;
            for (j = 1, x = 0x15; j < 11; j++, x += 0x10) {
                rect->x = x;
                LoadImage(rect, &c2);
            }
            y += 3;
        } while (++i < 2);
        level -= 0x111;
        if (level < 0x100) {
            level = 0x1F00;
        }
    }
}
