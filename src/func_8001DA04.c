#include "game.h"

void func_8005186C(void);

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
