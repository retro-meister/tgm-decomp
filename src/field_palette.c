#include "game.h"

CoinState g_coin;
SysConfig g_sys;
s32 g_mode_flags_latched;
u16 g_system_settings;
u16 g_pad_pressed[2];
void Coin_UseCredit(s32 player, s32 pool);

s32 Player_CheckStart(s32 player) {
    s32 flags = g_mode_flags_latched;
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
        mode = g_system_settings & 0x1F;
        if (mode == 0x11 || g_coin.credits[player] != 0) {
            if ((g_pad_pressed[player] & 0x800) && !(flags & mask)) {
                if (mode != 0x11) {
                    Coin_UseCredit(player, g_sys.credit_pool[player]);
                } else {
                    g_coin.freeplay_counter++;
                }
                return 1;
            }
        }
    }
    return 0;
}

void Item_BlockPulseTask(void) {
    RECT *rect;
    u32 c0;
    u32 c1;
    u32 c2;
    s32 level;
    s32 i;
    s32 j;
    s32 x;
    s32 y;

    rect = (RECT *)HW_PTR(0x1F800000);
    level = 0x1F00;
    while (1) {
        i = 0;
        Task_Yield();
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
