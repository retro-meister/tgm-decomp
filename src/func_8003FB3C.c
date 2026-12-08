#include "game.h"

void func_8003FB3C(u32 *data, s32 count, s16 x, s16 y) {
    RECT rect;
    s32 i;

    rect.x = x;
    rect.y = y;
    rect.w = 8;
    rect.h = 0x20;
    for (i = 0; i < count; i++) {
        LoadImage(&rect, data);
        rect.y += 0x20;
        if ((u8)rect.y == 0) {
            rect.y = y;
            rect.x += 8;
        }
        data += 0x80;
    }
}
