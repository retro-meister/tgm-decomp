#include "game.h"

typedef struct {
    s16 x, y;
} Pos16;

typedef struct {
    u8 grade;
    char name[7];
    s32 score;
    u16 time;
    u8 unk_0E;
    u8 pad_0F[5];
} RankEntry;

typedef struct {
    RankEntry e[3];
} RankTable;

char *func_800295B8(u32 val);
void func_80046524(u16 x, u16 y, char *str, s32 color);
void func_80046708(u16 x, u16 y, char *str, s32 color);
s32 func_80046170(char *str);
void func_80046AF8(void);

extern char D_800702A4[];
extern char D_800702A8[];
extern char D_800702AC[];
extern Pos16 D_800747A4[6];
extern u16 D_800747C4;
extern RankTable D_80170330;
extern RankTable D_80171198;

void func_80045CD0(void) {
    char buf[128];
    s32 i;
    u32 grade;

    D_800747C4++;
    for (i = 0; i < 3; i++) {
        sprintf(buf, D_800702A4, i + 1);
        func_80046524(D_800747A4[i].x, D_800747A4[i].y + 1, buf, 0);
        sprintf(buf, D_800702A8, D_80170330.e[i].name);
        if (func_80046170(buf)) {
            func_80046524(D_800747A4[i].x + 0x28, D_800747A4[i].y + 1, buf, (D_800747C4 & 4) ? 8 : 15);
        } else {
            func_80046524(D_800747A4[i].x + 0x28, D_800747A4[i].y + 1, buf, 0);
        }
        grade = D_80170330.e[i].grade;
        if (grade < 9) {
            sprintf(buf, D_800702A4, 9 - grade);
            func_80046524(D_800747A4[i].x + 0x6E, D_800747A4[i].y + 1, buf, 0);
        } else if (grade >= 9 && grade < 19) {
            buf[0] = grade + 0x58;
            buf[1] = 0;
            if (grade == 18) {
                func_80046708(D_800747A4[i].x + 0x6E, D_800747A4[i].y + 1, buf, (D_800747C4 & 4) ? 8 : 15);
            } else {
                func_80046708(D_800747A4[i].x + 0x6E, D_800747A4[i].y + 1, buf, 8);
            }
        } else {
            func_80046524(D_800747A4[i].x + 0x6E, D_800747A4[i].y + 1, D_800702AC, 0);
        }
        func_80046524(D_800747A4[i].x + 0xB1, D_800747A4[i].y + 1, func_800295B8(D_80170330.e[i].score), 0);
    }
    for (i = 0; i < 3; i++) {
        sprintf(buf, D_800702A4, i + 1);
        func_80046524(D_800747A4[i + 3].x, D_800747A4[i + 3].y + 1, buf, 0);
        sprintf(buf, D_800702A8, D_80171198.e[i].name);
        if (func_80046170(buf)) {
            func_80046524(D_800747A4[i + 3].x + 0x28, D_800747A4[i + 3].y + 1, buf, (D_800747C4 & 4) ? 8 : 15);
        } else {
            func_80046524(D_800747A4[i + 3].x + 0x28, D_800747A4[i + 3].y + 1, buf, 0);
        }
        grade = D_80171198.e[i].grade;
        if (grade < 9) {
            sprintf(buf, D_800702A4, 9 - grade);
            func_80046524(D_800747A4[i + 3].x + 0x6E, D_800747A4[i + 3].y + 1, buf, 0);
        } else if (grade >= 9 && grade < 19) {
            buf[0] = grade + 0x58;
            buf[1] = 0;
            if (grade == 18) {
                func_80046708(D_800747A4[i + 3].x + 0x6E, D_800747A4[i + 3].y + 1, buf, (D_800747C4 & 4) ? 8 : 15);
            } else {
                func_80046708(D_800747A4[i + 3].x + 0x6E, D_800747A4[i + 3].y + 1, buf, 8);
            }
        } else {
            func_80046524(D_800747A4[i + 3].x + 0x6E, D_800747A4[i + 3].y + 1, D_800702AC, 0);
        }
        func_80046524(D_800747A4[i + 3].x + 0xB1, D_800747A4[i + 3].y + 1, func_800295B8(D_80171198.e[i].score), 0);
    }
    func_80046AF8();
}
