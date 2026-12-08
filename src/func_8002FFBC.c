#include "game.h"

extern u16 D_801C1210[2];
extern u16 D_80172248;
extern char D_8006EFE4[];
extern char D_8006EFF4[];
extern char D_8006EFF8[];
extern char D_8006EFFC[];
extern char D_8006F000[];
extern char D_8006F004[];
extern char D_8006F008[];
extern char D_80072C50[4][10];

void func_8004F724(s32 arg0);
void func_8004AD28(s32 x, s32 y, char *str, s32 color);

void func_8002FFBC(char *name, s32 len) {
    u8 pos;
    u8 row;
    u8 col;
    s32 i;
    s32 j;

    pos = 0;
    row = 0;
    name[len] = 0;
    col = 0;
    while (1) {
        func_8004F724(1);
        if (D_801C1210[0] & 0x1000) {
            row += 4;
        }
        if (D_801C1210[0] & 0x4000) {
            row++;
        }
        row %= 5;
        if (D_801C1210[0] & 0x8000) {
            col += 9;
        }
        if (D_801C1210[0] & 0x2000) {
            col++;
        }
        col %= 10;
        if ((D_801C1210[0] & 4) && pos != 0) {
            pos--;
        }
        if ((D_801C1210[0] & 8) && pos < len - 1 && name[pos] != 0) {
            pos++;
        }
        if ((D_801C1210[0] & 0x10) && pos != 0) {
            for (i = pos; i <= len; i++) {
                *(name + i - 1) = *(name + i);
            }
            pos--;
        }
        func_8004AD28(0x64, 0x30, D_8006EFE4, 1);
        func_8004AD28(0x98 - len * 4, 0x40, D_8006EFF4, 5);
        func_8004AD28(0xA0 - len * 4, 0x40, name, 0);
        func_8004AD28(len * 4 + 0xA0, 0x40, D_8006EFF8, 5);
        if (D_80172248 & 8) {
            func_8004AD28(pos * 8 + (0xA0 - len * 4), 0x42, D_8006EFFC, 2);
            if (row < 4) {
                func_8004AD28(col * 16 + 0x4C, row * 16 + 0x70, D_8006F000, 2);
                func_8004AD28(col * 16 + 0x5C, row * 16 + 0x70, D_8006F004, 2);
            } else {
                func_8004AD28(0x8C, row * 16 + 0x70, D_8006F000, 2);
                func_8004AD28(0xAC, row * 16 + 0x70, D_8006F004, 2);
            }
        }
        ((char *)0x1F800000)[1] = 0;
        for (i = 0; i < 4; i++) {
            for (j = 0; j < 10; j++) {
                ((char *)0x1F800000)[0] = D_80072C50[i][j];
                func_8004AD28(j * 16 + 0x54, i * 16 + 0x70, (char *)0x1F800000, 0);
            }
        }
        func_8004AD28(0x94, i * 16 + 0x70, D_8006F008, 0);
        if (D_801C2120[0] & 0x20) {
            if (row == 4) {
                return;
            }
            if (name[pos] == 0) {
                name[pos + 1] = 0;
            }
            name[pos] = D_80072C50[row][col];
            if (pos < len - 1 && D_80072C50[row][col] != 0) {
                pos++;
            }
        }
        if (D_801C2120[0] & 0x40) {
            row = 4;
        }
    }
}
