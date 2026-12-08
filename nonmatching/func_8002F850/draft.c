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

typedef struct {
    char s[11];
} FileName;

typedef struct {
    char s[2];
} Str2;

extern u16 D_801C1210[2];
extern char D_8006EEFC[];
extern char D_8006EF10[];
extern char D_8006EF24[];
extern char D_8006EF38[];
extern char D_8006EF4C[];
extern char D_8006EF58[];
extern char D_8006EF68[];
extern char D_80072A30[6][16];
extern char D_80072A90[8][16];

void func_800697A4(void);
void func_800638E4(s32 a, s32 b, s32 c);
void func_800651D4(s32 a, s32 b, s32 c);
s32 func_80069A50(u8 com, u8 *param, u8 *result);
CdlLOC *func_80069EB0(s32 i, CdlLOC *p);
s32 func_80069FB4(CdlLOC *p);
s32 func_8006C8B4(s32 mode);
s32 func_8002FD60(s32 bits);
s32 func_8002FED4(s32 value);
void func_8002FFBC(char *name, s32 len);
void func_8004F724(s32 arg0);
void func_8004AD28(s32 x, s32 y, char *str, s32 color);
char *func_80055F5C(char *dst, char *src);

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
    s32 y;
    s32 cy;
    s32 ry;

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
        sprintf((char *)0x1F800000, D_8006EEFC, func_80069FB4(&file.pos));
        func_8004AD28(0x10, 0x28, (char *)0x1F800000, 6);
        sprintf((char *)0x1F800000, D_8006EF10, sector);
        func_8004AD28(0x10, 0x30, (char *)0x1F800000, 6);
        func_8004AD28(0x10, 0x38, D_8006EF24, 6);
        func_8004AD28(0x90, 0x38, "\\", 2);
        ((char *)0x1F800000)[1] = 0;
        for (i = 0; name[i] != 0; i++) {
            ((char *)0x1F800000)[0] = name[i];
            func_8004AD28(0x98 + i * 8, 0x38, (char *)0x1F800000, 0);
        }
        func_8004AD28(0x98 + i * 8, 0x38, ";1", 2);
        sprintf((char *)0x1F800000, D_8006EF38, filter[1]);
        func_8004AD28(0x10, 0x40, (char *)0x1F800000, 6);
        y = 0x50;
        cy = y;
        func_8004AD28(0x10, cy, D_8006EF4C, 1);
        for (i = 0; i < 6; i++) {
            func_8004AD28(0x24, cy + 8 + i * 8, D_80072A30[i], (cur == i) * 2);
        }
        sprintf((char *)0x1F800000, D_8006EF58, (u8)res);
        ry = y;
        func_8004AD28(0xA0, ry, (char *)0x1F800000, 1);
        func_80069A50(1, 0, result);
        sprintf((char *)0x1F800000, D_8006EF68, result[0]);
        func_8004AD28(0xA0, ry + 8, (char *)0x1F800000, 1);
        for (i = 0, x = 0x10; i < 8; i++) {
            if ((result[0] >> i) & 1) {
                func_8004AD28(0xB0, ry + x, D_80072A90[i], 5);
                x += 8;
            }
        }
    }
}
