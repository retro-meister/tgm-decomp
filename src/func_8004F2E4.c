#include "game.h"

void func_8004F2E4(u32 index, s16 x, u32 *data, s16 w) {
    RECT rect;
    index &= 0xFFFF;
    rect.x = x + (index & 0x3F) * 16;
    rect.y = index >> 6;
    rect.w = w;
    rect.h = 1;
    LoadImage(&rect, data);
}
