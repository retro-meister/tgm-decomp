#include "game.h"

void func_8003FBEC(u32 *data, s32 count, s16 x, s16 y) {
    RECT rect;
    s32 i;

    rect.x = x;
    rect.y = y;
    rect.w = 0x10;
    rect.h = 1;
    for (i = 0; i < count; i++) {
        LoadImage(&rect, data);
        rect.x += 0x10;
        if ((rect.x % 512) == 0) {
            rect.x = x;
            rect.y++;
        }
        data += 8;
    }
}
