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

extern u16 g_pad_repeat[2];
void CdInit(void);
s32 CdControl(u8 com, u8 *param, u8 *result);
CdlLOC *CdIntToPos(s32 i, CdlLOC *p);
s32 CdPosToInt(CdlLOC *p);
s32 CdRead2(s32 mode);
extern u16 g_vblank_ticks;

s32 CdTest_EditMode(s32 bits);
s32 CdTest_EditChannel(s32 value);
void CdTest_EditName(char *name, s32 len);

char g_cd_test_commands[6][16] = {
    "CdRead2",
    "CdlPlay",
    "CdlReadS",
    "CdlSetMode",
    "Play Channel",
    "CdSearchFile",
};

char g_cd_status_bits[8][16] = {
    "COMMAND ERROR",
    "MOTOR ROTATE",
    "SEEK ERROR",
    "UNDEFINE",
    "SHELL OPEN",
    "READING",
    "SEEKING",
    "DA PLAYING",
};

char g_cd_mode_bits[8][2][20] = {
    {
        "CD-DA           OFF",
        "CD-DA           ON ",
    },
    {
        "AUTO PAUSE      OFF",
        "AUTO PAUSE      ON ",
    },
    {
        "REPORT MODE     OFF",
        "REPORT MODE     ON ",
    },
    {
        "ADPCM FILTER    OFF",
        "ADPCM FILTER    ON ",
    },
    {
        "SECTOR SIZE    ----",
        "SECTOR SIZE    2328",
    },
    {
        "SECTOR SIZE    2048",
        "SECTOR SIZE    2340",
    },
    {
        "ADPCM           OFF",
        "ADPCM           ON ",
    },
    {
        "SPEED        NORMAL",
        "SPEED        DOUBLE",
    },
};

char g_cd_name_chars[4][10] = {
    "ABCDEFGHIJ",
    "KLMNOPQRST",
    "UVWXYZ_.\\",
    "0123456789",
};

void Test_CdRom(void) {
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

    CdInit();
    SsSetSerialAttr(0, 0, 1);
    SsSetSerialVol(0, 0x7F, 0x7F);
    strcpy(name, "TETBGM.BIN");
    res = 0;
    sector = 0;
    mode = 0x48;
    CdControl(0xE, &mode, result);
    cur = 0;
    filter[0] = 1;
    filter[1] = 0;
    while (1) {
        Thread_Wait(1);
        i = 1;
        if (g_pad_history[0].u.p[0] & 0x40) {
            i = 100;
        }
        if (g_pad_repeat[0] & 0x8000) {
            sector -= i;
        }
        if (g_pad_repeat[0] & 0x2000) {
            sector += i;
        }
        if (g_pad_pressed[0] & 0x1000) {
            cur += 5;
        }
        if (g_pad_pressed[0] & 0x4000) {
            cur += 1;
        }
        cur %= 6;
        if (g_pad_pressed[0] & 0x20) {
            CdIntToPos(sector, &file.pos);
            CdControl(2, (u8 *)&file.pos, result);
            switch (cur) {
            case 0:
                res = CdRead2(mode);
                break;
            case 1:
                CdControl(3, 0, result);
                break;
            case 2:
                CdControl(0x1B, 0, result);
                break;
            case 3:
                mode = CdTest_EditMode(mode);
                CdControl(0xE, &mode, result);
                break;
            case 4:
                filter[1] = CdTest_EditChannel(filter[1]);
                CdControl(0xD, filter, result);
                break;
            case 5:
                CdTest_EditName(name, 20);
                strcpy((char *)0x1F800000, "\\");
                strcat((char *)0x1F800000, name);
                strcat((char *)0x1F800000, ";1");
                break;
            }
            Thread_Wait(10);
        }
        CdControl(0x10, 0, result);
        file.pos.minute = result[0];
        file.pos.second = result[1];
        file.pos.sector = result[2];
        sprintf((char *)0x1F800000, "PLAY SECTOR    :%d", CdPosToInt(&file.pos));
        Text_Print(0x10, 0x28, (char *)0x1F800000, 6);
        sprintf((char *)0x1F800000, "ABSOLUTE SECTOR:%d", sector);
        Text_Print(0x10, 0x30, (char *)0x1F800000, 6);
        Text_Print(0x10, 0x38, "SEARCH FILE    :", 6);
        Text_Print(0x90, 0x38, "\\", 2);
        ((char *)0x1F800000)[1] = 0;
        for (i = 0; name[i] != 0; i++) {
            ((char *)0x1F800000)[0] = name[i];
            Text_Print(0x98 + i * 8, 0x38, (char *)0x1F800000, 0);
        }
        Text_Print(0x98 + i * 8, 0x38, ";1", 2);
        sprintf((char *)0x1F800000, "PLAY CHANNEL   :%d", filter[1]);
        Text_Print(0x10, 0x40, (char *)0x1F800000, 6);
        y = 0x50;
        Text_Print(0x10, y, "CD COMMAND", 1);
        for (i = 0, j = cur; i < 6; i++) {
            Text_Print(0x24, y + 8 + i * 8, g_cd_test_commands[i], (j == i) * 2);
        }
        sprintf((char *)0x1F800000, "RESULT   :%2.2X", (u8)res);
        Text_Print(0xA0, y, (char *)0x1F800000, 1);
        CdControl(1, 0, result);
        sprintf((char *)0x1F800000, "CD STATUS:%2.2X", result[0]);
        Text_Print(0xA0, y + 8, (char *)0x1F800000, 1);
        for (i = 0, j = y, x = 0x10; i < 8; i++) {
            if ((result[0] >> i) & 1) {
                Text_Print(0xB0, j + x, g_cd_status_bits[i], 5);
                x += 8;
            }
        }
    }
}

s32 CdTest_EditMode(s32 bits) {
    s32 cur;
    s32 i;
    s32 sel;

    cur = 0;
    do {
        Thread_Wait(1);
        if (g_pad_pressed[0] & 0x1000) {
            cur += 7;
        }
        if (g_pad_pressed[0] & 0x4000) {
            cur += 1;
        }
        cur &= 7;
        if (g_pad_pressed[0] & 0x8000) {
            bits &= ~(1 << cur);
        }
        if (g_pad_pressed[0] & 0x2000) {
            bits |= 1 << cur;
        }
        Text_Print(0x58, 0x30, "CD-ROM MODE CHANGE", 1);
        sprintf((char *)0x1F800000, "CD-ROM MODE:%2.2X", bits);
        Text_Print(0x48, 0x50, (char *)0x1F800000, 5);
        for (i = 0, sel = (u8)cur; i < 8; i++) {
            Text_Print(0x58, 0x58 + i * 8, g_cd_mode_bits[i][(bits >> i) & 1], (sel == i) * 2);
        }
    } while (!(g_pad_pressed[0] & 0x60));
    return bits;
}

s32 CdTest_EditChannel(s32 value) {
    do {
        Thread_Wait(1);
        if ((g_pad_repeat[0] & 0x8000) && value > 0) {
            value--;
        }
        if ((g_pad_repeat[0] & 0x2000) && value < 7) {
            value++;
        }
        Text_Print(0x48, 0x30, "XA PLAY CHANNEL CHANGE", 1);
        Text_Print(0x68, 0x70, "PLAY CHANNEL:", 5);
        sprintf((char *)0x1F800000, "%d", value);
        Text_Print(0xD0, 0x70, (char *)0x1F800000, 0);
    } while (!(g_pad_pressed[0] & 0x60));
    return value;
}

void CdTest_EditName(char *name, s32 len) {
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
        Thread_Wait(1);
        if (g_pad_repeat[0] & 0x1000) {
            row += 4;
        }
        if (g_pad_repeat[0] & 0x4000) {
            row++;
        }
        row %= 5;
        if (g_pad_repeat[0] & 0x8000) {
            col += 9;
        }
        if (g_pad_repeat[0] & 0x2000) {
            col++;
        }
        col %= 10;
        if ((g_pad_repeat[0] & 4) && pos != 0) {
            pos--;
        }
        if ((g_pad_repeat[0] & 8) && pos < len - 1 && name[pos] != 0) {
            pos++;
        }
        if ((g_pad_repeat[0] & 0x10) && pos != 0) {
            for (i = pos; i <= len; i++) {
                *(name + i - 1) = *(name + i);
            }
            pos--;
        }
        Text_Print(0x64, 0x30, "FILE NAME INPUT", 1);
        Text_Print(0x98 - len * 4, 0x40, "[", 5);
        Text_Print(0xA0 - len * 4, 0x40, name, 0);
        Text_Print(len * 4 + 0xA0, 0x40, "]", 5);
        if (g_vblank_ticks & 8) {
            Text_Print(pos * 8 + (0xA0 - len * 4), 0x42, "_", 2);
            if (row < 4) {
                Text_Print(col * 16 + 0x4C, row * 16 + 0x70, ">", 2);
                Text_Print(col * 16 + 0x5C, row * 16 + 0x70, "<", 2);
            } else {
                Text_Print(0x8C, row * 16 + 0x70, ">", 2);
                Text_Print(0xAC, row * 16 + 0x70, "<", 2);
            }
        }
        ((char *)0x1F800000)[1] = 0;
        for (i = 0; i < 4; i++) {
            for (j = 0; j < 10; j++) {
                ((char *)0x1F800000)[0] = g_cd_name_chars[i][j];
                Text_Print(j * 16 + 0x54, i * 16 + 0x70, (char *)0x1F800000, 0);
            }
        }
        Text_Print(0x94, i * 16 + 0x70, "END", 0);
        if (g_pad_pressed[0] & 0x20) {
            if (row == 4) {
                return;
            }
            if (name[pos] == 0) {
                name[pos + 1] = 0;
            }
            name[pos] = g_cd_name_chars[row][col];
            if (pos < len - 1 && g_cd_name_chars[row][col] != 0) {
                pos++;
            }
        }
        if (g_pad_pressed[0] & 0x40) {
            row = 4;
        }
    }
}
