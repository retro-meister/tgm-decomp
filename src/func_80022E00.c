#include "common.h"

s32 strlen(const char *s);
void func_8004AD28(s32 x, s32 y, char *str, s32 arg3);

void func_80022E00(char *str, s32 y) {
    s32 len = strlen(str);

    func_8004AD28(440 - (len >> 1) * 8 - (len % 2) * 4, y, str, 6);
}
