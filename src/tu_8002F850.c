#include "game.h"

typedef struct {
    u8 minute;
    u8 second;
    u8 sector;
    u8 track;
} CdlLOC;
typedef struct {
    CdlLOC pos;
    u32 size;
    char name[16];
} CdlFILE;
extern u16 D_801C1210[2];
void func_800697A4(void);
void func_800638E4(s32 a, s32 b, s32 c);
void func_800651D4(s32 a, s32 b, s32 c);
s32 func_80069A50(u8 com, u8 *param, u8 *result);
CdlLOC *func_80069EB0(s32 i, CdlLOC *p);
s32 func_80069FB4(CdlLOC *p);
s32 func_8006C8B4(s32 mode);
void func_8004F724(s32 arg0);
void func_8004AD28(s32 x, s32 y, char *str, s32 color);
char *func_80055F5C(char *dst, char *src);
extern u16 D_80172248;

s32 func_8002FD60(s32 bits);
s32 func_8002FED4(s32 value);
void func_8002FFBC(char *name, s32 len);

char D_80072A30[6][16] = {
    { 67, 100, 82, 101, 97, 100, 50, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 67, 100, 108, 80, 108, 97, 121, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 67, 100, 108, 82, 101, 97, 100, 83, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 67, 100, 108, 83, 101, 116, 77, 111, 100, 101, 0, 0, 0, 0, 0, 0 },
    { 80, 108, 97, 121, 32, 67, 104, 97, 110, 110, 101, 108, 0, 0, 0, 0 },
    { 67, 100, 83, 101, 97, 114, 99, 104, 70, 105, 108, 101, 0, 0, 0, 0 },
};

char D_80072A90[8][16] = {
    { 67, 79, 77, 77, 65, 78, 68, 32, 69, 82, 82, 79, 82, 0, 0, 0 },
    { 77, 79, 84, 79, 82, 32, 82, 79, 84, 65, 84, 69, 0, 0, 0, 0 },
    { 83, 69, 69, 75, 32, 69, 82, 82, 79, 82, 0, 0, 0, 0, 0, 0 },
    { 85, 78, 68, 69, 70, 73, 78, 69, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 83, 72, 69, 76, 76, 32, 79, 80, 69, 78, 0, 0, 0, 0, 0, 0 },
    { 82, 69, 65, 68, 73, 78, 71, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 83, 69, 69, 75, 73, 78, 71, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 68, 65, 32, 80, 76, 65, 89, 73, 78, 71, 0, 0, 0, 0, 0, 0 },
};

char D_80072B10[8][2][20] = {
    {
        { 67, 68, 45, 68, 65, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 79, 70, 70, 0 },
        { 67, 68, 45, 68, 65, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 79, 78, 32, 0 },
    },
    {
        { 65, 85, 84, 79, 32, 80, 65, 85, 83, 69, 32, 32, 32, 32, 32, 32, 79, 70, 70, 0 },
        { 65, 85, 84, 79, 32, 80, 65, 85, 83, 69, 32, 32, 32, 32, 32, 32, 79, 78, 32, 0 },
    },
    {
        { 82, 69, 80, 79, 82, 84, 32, 77, 79, 68, 69, 32, 32, 32, 32, 32, 79, 70, 70, 0 },
        { 82, 69, 80, 79, 82, 84, 32, 77, 79, 68, 69, 32, 32, 32, 32, 32, 79, 78, 32, 0 },
    },
    {
        { 65, 68, 80, 67, 77, 32, 70, 73, 76, 84, 69, 82, 32, 32, 32, 32, 79, 70, 70, 0 },
        { 65, 68, 80, 67, 77, 32, 70, 73, 76, 84, 69, 82, 32, 32, 32, 32, 79, 78, 32, 0 },
    },
    {
        { 83, 69, 67, 84, 79, 82, 32, 83, 73, 90, 69, 32, 32, 32, 32, 45, 45, 45, 45, 0 },
        { 83, 69, 67, 84, 79, 82, 32, 83, 73, 90, 69, 32, 32, 32, 32, 50, 51, 50, 56, 0 },
    },
    {
        { 83, 69, 67, 84, 79, 82, 32, 83, 73, 90, 69, 32, 32, 32, 32, 50, 48, 52, 56, 0 },
        { 83, 69, 67, 84, 79, 82, 32, 83, 73, 90, 69, 32, 32, 32, 32, 50, 51, 52, 48, 0 },
    },
    {
        { 65, 68, 80, 67, 77, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 79, 70, 70, 0 },
        { 65, 68, 80, 67, 77, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 79, 78, 32, 0 },
    },
    {
        { 83, 80, 69, 69, 68, 32, 32, 32, 32, 32, 32, 32, 32, 78, 79, 82, 77, 65, 76, 0 },
        { 83, 80, 69, 69, 68, 32, 32, 32, 32, 32, 32, 32, 32, 68, 79, 85, 66, 76, 69, 0 },
    },
};

char D_80072C50[4][10] = {
    { 65, 66, 67, 68, 69, 70, 71, 72, 73, 74 },
    { 75, 76, 77, 78, 79, 80, 81, 82, 83, 84 },
    { 85, 86, 87, 88, 89, 90, 95, 46, 92, 0 },
    { 48, 49, 50, 51, 52, 53, 54, 55, 56, 57 },
};

void func_8002F850(void) {
    char name[24];
    u8 result[8];
    CdlFILE file;
    u8 filter[2];
    u8 mode;
    s32 res;
    s32 sector;
    u8 cur;
    s32 i;
    s32 x;
    s16 y;
    s32 j;

    func_800697A4();
    func_800638E4(0, 0, 1);
    func_800651D4(0, 0x7F, 0x7F);
    strcpy(name, "TETBGM.BIN");
    res = 0;
    sector = 0;
    mode = 0x48;
    func_80069A50(0xE, &mode, result);
    cur = 0;
    filter[0] = 1;
    filter[1] = 0;
    while (1) {
        func_8004F724(1);
        i = 1;
        if (D_801C2128[0] & 0x40) {
            i = 100;
        }
        if (D_801C1210[0] & 0x8000) {
            sector -= i;
        }
        if (D_801C1210[0] & 0x2000) {
            sector += i;
        }
        if (D_801C2120[0] & 0x1000) {
            cur += 5;
        }
        if (D_801C2120[0] & 0x4000) {
            cur += 1;
        }
        cur %= 6;
        if (D_801C2120[0] & 0x20) {
            func_80069EB0(sector, &file.pos);
            func_80069A50(2, (u8 *)&file.pos, result);
            switch (cur) {
            case 0:
                res = func_8006C8B4(mode);
                break;
            case 1:
                func_80069A50(3, 0, result);
                break;
            case 2:
                func_80069A50(0x1B, 0, result);
                break;
            case 3:
                mode = func_8002FD60(mode);
                func_80069A50(0xE, &mode, result);
                break;
            case 4:
                filter[1] = func_8002FED4(filter[1]);
                func_80069A50(0xD, filter, result);
                break;
            case 5:
                func_8002FFBC(name, 20);
                strcpy((char *)0x1F800000, "\\");
                func_80055F5C((char *)0x1F800000, name);
                func_80055F5C((char *)0x1F800000, ";1");
                break;
            }
            func_8004F724(10);
        }
        func_80069A50(0x10, 0, result);
        file.pos.minute = result[0];
        file.pos.second = result[1];
        file.pos.sector = result[2];
        sprintf((char *)0x1F800000, "PLAY SECTOR    :%d", func_80069FB4(&file.pos));
        func_8004AD28(0x10, 0x28, (char *)0x1F800000, 6);
        sprintf((char *)0x1F800000, "ABSOLUTE SECTOR:%d", sector);
        func_8004AD28(0x10, 0x30, (char *)0x1F800000, 6);
        func_8004AD28(0x10, 0x38, "SEARCH FILE    :", 6);
        func_8004AD28(0x90, 0x38, "\\", 2);
        ((char *)0x1F800000)[1] = 0;
        for (i = 0; name[i] != 0; i++) {
            ((char *)0x1F800000)[0] = name[i];
            func_8004AD28(0x98 + i * 8, 0x38, (char *)0x1F800000, 0);
        }
        func_8004AD28(0x98 + i * 8, 0x38, ";1", 2);
        sprintf((char *)0x1F800000, "PLAY CHANNEL   :%d", filter[1]);
        func_8004AD28(0x10, 0x40, (char *)0x1F800000, 6);
        y = 0x50;
        func_8004AD28(0x10, y, "CD COMMAND", 1);
        for (i = 0, j = cur; i < 6; i++) {
            func_8004AD28(0x24, y + 8 + i * 8, D_80072A30[i], (j == i) * 2);
        }
        sprintf((char *)0x1F800000, "RESULT   :%2.2X", (u8)res);
        func_8004AD28(0xA0, y, (char *)0x1F800000, 1);
        func_80069A50(1, 0, result);
        sprintf((char *)0x1F800000, "CD STATUS:%2.2X", result[0]);
        func_8004AD28(0xA0, y + 8, (char *)0x1F800000, 1);
        for (i = 0, j = y, x = 0x10; i < 8; i++) {
            if ((result[0] >> i) & 1) {
                func_8004AD28(0xB0, j + x, D_80072A90[i], 5);
                x += 8;
            }
        }
    }
}

s32 func_8002FD60(s32 bits) {
    s32 cur;
    s32 i;
    s32 sel;

    cur = 0;
    do {
        func_8004F724(1);
        if (D_801C2120[0] & 0x1000) {
            cur += 7;
        }
        if (D_801C2120[0] & 0x4000) {
            cur += 1;
        }
        cur &= 7;
        if (D_801C2120[0] & 0x8000) {
            bits &= ~(1 << cur);
        }
        if (D_801C2120[0] & 0x2000) {
            bits |= 1 << cur;
        }
        func_8004AD28(0x58, 0x30, "CD-ROM MODE CHANGE", 1);
        sprintf((char *)0x1F800000, "CD-ROM MODE:%2.2X", bits);
        func_8004AD28(0x48, 0x50, (char *)0x1F800000, 5);
        for (i = 0, sel = (u8)cur; i < 8; i++) {
            func_8004AD28(0x58, 0x58 + i * 8, D_80072B10[i][(bits >> i) & 1], (sel == i) * 2);
        }
    } while (!(D_801C2120[0] & 0x60));
    return bits;
}

s32 func_8002FED4(s32 value) {
    do {
        func_8004F724(1);
        if ((D_801C1210[0] & 0x8000) && value > 0) {
            value--;
        }
        if ((D_801C1210[0] & 0x2000) && value < 7) {
            value++;
        }
        func_8004AD28(0x48, 0x30, "XA PLAY CHANNEL CHANGE", 1);
        func_8004AD28(0x68, 0x70, "PLAY CHANNEL:", 5);
        sprintf((char *)0x1F800000, "%d", value);
        func_8004AD28(0xD0, 0x70, (char *)0x1F800000, 0);
    } while (!(D_801C2120[0] & 0x60));
    return value;
}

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
        func_8004AD28(0x64, 0x30, "FILE NAME INPUT", 1);
        func_8004AD28(0x98 - len * 4, 0x40, "[", 5);
        func_8004AD28(0xA0 - len * 4, 0x40, name, 0);
        func_8004AD28(len * 4 + 0xA0, 0x40, "]", 5);
        if (D_80172248 & 8) {
            func_8004AD28(pos * 8 + (0xA0 - len * 4), 0x42, "_", 2);
            if (row < 4) {
                func_8004AD28(col * 16 + 0x4C, row * 16 + 0x70, ">", 2);
                func_8004AD28(col * 16 + 0x5C, row * 16 + 0x70, "<", 2);
            } else {
                func_8004AD28(0x8C, row * 16 + 0x70, ">", 2);
                func_8004AD28(0xAC, row * 16 + 0x70, "<", 2);
            }
        }
        ((char *)0x1F800000)[1] = 0;
        for (i = 0; i < 4; i++) {
            for (j = 0; j < 10; j++) {
                ((char *)0x1F800000)[0] = D_80072C50[i][j];
                func_8004AD28(j * 16 + 0x54, i * 16 + 0x70, (char *)0x1F800000, 0);
            }
        }
        func_8004AD28(0x94, i * 16 + 0x70, "END", 0);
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
