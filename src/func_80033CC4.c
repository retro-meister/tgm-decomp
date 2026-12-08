#include "game.h"

extern char **D_8007A4B0[];
extern char **D_8007A4D8[];

void func_8004AD28(s32 x, s32 y, char *str, s32 arg3);
void func_800581A4(char *str);
void func_80057DE4(s32 arg0);

void func_80033CC4(s32 index) {
    char **lines;
    s32 i;

    if (D_801C0068.region == 0) {
        lines = D_8007A4B0[index];
    } else {
        lines = D_8007A4D8[index];
    }
    for (i = 0; lines[i] != NULL; i++) {
        if (D_801C0068.region == 0) {
            func_800581A4(lines[i]);
        } else {
            func_8004AD28(0x82, 0x78 + i * 10, lines[i], 8);
        }
    }
    if (D_801C0068.region == 0) {
        func_80057DE4(-1);
    }
}
