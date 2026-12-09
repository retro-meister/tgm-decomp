#include "game.h"
#include "psyq.h"
u8 D_8017688C;

typedef struct {
    s16 x;
    s16 y;
    char *str;
} MenuEntry;
extern s32 D_801711D8;
extern s32 D_80179778;
extern s32 D_801C0150;
extern s32 D_801C42A8;
void func_8002EF7C(void);
void func_80044630(s32);
void func_80045088(void);
void func_8004AD28(s32 x, s32 y, char *str, s32 color);
void func_8003EDF4(s32 id);

void func_8002D5DC(Process *arg0);
void func_8002E7B0(void);

void func_8002D9B8(void);
void func_8002DFCC(void);
void func_8002EC34();
void func_8002EEE4();

void (*D_80072620[])(Process *) = { func_8002D9B8, func_8002DFCC, func_8002EC34, func_8002EEE4 };

void func_8002D534(void) {
    Process *p = D_801711D4;

    switch (p->state[1]) {
    case 0:
        p->state[1] = 1;
        p->state[3] = 0;
        p->state[2] = 0;
        p->work[0] = D_801859F0;
        p->work[1] = D_801C1204;
    case 1:
        func_8002D5DC(p);
        break;
    case 2:
        D_80072620[p->state[2]](p);
        break;
    }
}

MenuEntry D_80072630[] = {
    { 208, 56, "1. SYSTEM" },
    { 208, 72, "2. GAME" },
    { 208, 88, "3." },
    { 208, 104, "4. SAVE & EXIT" },
};

void func_8002D5DC(Process *arg0) {
    s32 i;

    if (D_801C2120[0] & 0x1000) {
        D_801711D4->state[2]--;
        if (D_801711D4->state[2] == 0xFFFF) {
            D_801711D4->state[2] = 3;
        }
    }
    if (D_801C2120[0] & 0x4000) {
        D_801711D4->state[2]++;
        if (D_801711D4->state[2] >= 4) {
            D_801711D4->state[2] = 0;
        }
    }
    func_8004AD28(0x60, 0x18, "7 . C O N F I G U R A T I O N   M E N U", 0);
    {
        s32 val;
        if (D_801C0068.region == 1 || D_801C0068.region == 3) {
            val = 0xE9;
        } else {
            val = 0xE0;
        }
        if ((s16)D_801711D4->work[0] != val || (s16)D_801711D4->work[1] != 0) {
            func_8004AD28(0xE8, 0x58, "DEFAULT", 2);
        } else if (D_801711D4->state[2] == 2) {
            func_8004AD28(0xE8, 0x58, "DEFAULT", 1);
        } else {
            func_8004AD28(0xE8, 0x58, "DEFAULT", 0);
        }
    }
    func_8004AD28(0xA8, 0xD8, "SELECT = 1P UP or DOWN", 0);
    switch (D_801711D4->state[2]) {
    case 2:
        func_8004AD28(0xA8, 0xE0, "RESET  = 1P SHOT1 & SHOT2", 2);
        break;
    case 3:
        func_8004AD28(0xA8, 0xE0, "EXIT   = 1P SHOT1", 0);
        break;
    default:
        func_8004AD28(0xA8, 0xE0, "START  = 1P SHOT1", 0);
        break;
    }
    func_8004AD28(0xC0, D_801711D4->state[2] * 0x10 + 0x38, ">", 1);
    for (i = 0; i < 4; i++) {
        if (D_801711D4->state[2] == i) {
            func_8004AD28(D_80072630[i].x, D_80072630[i].y, D_80072630[i].str, 1);
        } else {
            func_8004AD28(D_80072630[i].x, D_80072630[i].y, D_80072630[i].str, 0);
        }
    }
    switch (D_801711D4->state[2]) {
    case 2:
        if (D_801C2128[0].u.p[0] == 0x90) {
            s32 val;
            if (D_801C0068.region == 1 || D_801C0068.region == 3) {
                val = 0xE9;
            } else {
                val = 0xE0;
            }
            D_801711D4->work[0] = val;
            D_801711D4->work[1] = 0;
            func_80044630(-1);
            func_80045088();
        }
        if (D_801C2128[0].u.p[0] == 0x880 && (*(D_801C2128[0].u.p + 1) & 0x800)) {
            s32 val;
            if (D_801C0068.region == 1 || D_801C0068.region == 3) {
                val = 0xE9;
            } else {
                val = 0xE0;
            }
            D_801711D8 = 0;
            D_801C0150 = 0;
            D_801C42A8 = 0;
            D_80179778 = 0;
            D_801711D4->work[0] = val;
            D_801711D4->work[1] = 0;
            func_8002EF7C();
            D_80172378.unk_18 = 0;
            D_80172378.unk_14 = 0;
            D_80172378.unk_10 = 0;
            func_80020B34();
            func_80044630(-1);
            func_80045088();
        }
        break;
    case 3:
        if (D_801C2120[0] & 0x80) {
            D_801711D4->state[1] = 2;
            D_801711D4->state[2] = 2;
        }
        break;
    default:
        if (D_801C2120[0] & 0x80) {
            D_801711D4->state[1] = 2;
            D_801711D4->state[3] = 0;
        }
        break;
    }
}

MenuEntry D_80072650[] = {
    { 88, 48, "1. COIN" },
    { 88, 64, "2. CHUTE TYPE" },
    { 88, 80, "3. DEMO SOUND" },
    { 88, 96, "4. SOUND MODE" },
    { 88, 112, "5. EXIT" },
};

char *D_80072678[] = {
    "1 COIN  1 CREDIT", "1 COIN  2 CREDITS", "1 COIN  3 CREDITS", "1 COIN  4 CREDITS",
    "1 COIN  5 CREDITS", "1 COIN  6 CREDITS", "1 COIN  7 CREDITS", "1 COIN  8 CREDITS",
    "1 COIN  9 CREDITS", "2 COINS 1 CREDIT", "3 COINS 1 CREDIT", "4 COINS 1 CREDIT",
    "5 COINS 1 CREDIT", "6 COINS 1 CREDIT", "7 COINS 1 CREDIT", "8 COINS 1 CREDIT",
    "9 COINS 1 CREDIT", "FREE PLAY",
};

char *D_800726C0[] = { "1 COIN  1 CREDIT", "1 COIN  2 CREDITS", "2 COINS 1 CREDIT" };

char *D_800726CC[] = { "1 COIN  1 CREDIT", "1 COIN  2 CREDITS", "1 COIN  3 CREDITS", "2 COINS 1 CREDIT" };

char *D_800726DC[] = { "OFF ", "ON", "ON", "OFF " };

char *D_800726EC[] = { "MONAURAL", "STEREO (Q SOUND)" };

char *D_800726F4[] = { "2 CHUTES SINGLE ", "2 CHUTES MULTI", "1 CHUTE  SINGLE " };

void func_8002D9B8(void) {
    s32 i;
    s32 cur;

    if (D_801C2120[0] & 0x1000) {
        if (D_801711D4->state[3]-- <= 0) {
            D_801711D4->state[3] = 4;
        }
    }
    if (D_801C2120[0] & 0x4000) {
        D_801711D4->state[3]++;
        if (D_801711D4->state[3] >= 5) {
            D_801711D4->state[3] = 0;
        }
    }
    if (D_801C2120[0] & 0x8080) {
        switch (D_801711D4->state[3]) {
        case 0:
            cur = D_801711D4->work[0] & 0x1F;
            if (--cur < 0) {
                switch (D_801C0068.region) {
                case 4:
                    cur = 2;
                    break;
                case 5:
                    cur = 3;
                    break;
                case 0:
                default:
                    cur = 17;
                    break;
                }
            }
            D_801711D4->work[0] = (D_801711D4->work[0] & ~0x1F) | cur;
            break;
        case 1:
            cur = (D_801711D4->work[0] >> 8) & 3;
            if (--cur < 0) {
                cur = 2;
            }
            D_801711D4->work[0] = (D_801711D4->work[0] & ~0x300) | (cur << 8);
            break;
        case 2:
            D_801711D4->work[0] ^= 0x40;
            break;
        case 3:
            D_801711D4->work[0] ^= 0x80;
            if ((D_801711D4->work[0] >> 7) & 1) {
                func_8003EDF4(0x3001);
            } else {
                func_8003EDF4(0x3000);
            }
            break;
        }
    }
    if (D_801C2120[0] & 0x2010) {
        switch (D_801711D4->state[3]) {
        case 0:
            cur = D_801711D4->work[0] & 0x1F;
            switch (D_801C0068.region) {
            case 4:
                if (++cur >= 3) {
                    cur = 0;
                }
                break;
            case 5:
                if (++cur >= 4) {
                    cur = 0;
                }
                break;
            case 0:
            default:
                if (++cur >= 18) {
                    cur = 0;
                }
                break;
            }
            D_801711D4->work[0] = (D_801711D4->work[0] & ~0x1F) | cur;
            break;
        case 1:
            cur = (D_801711D4->work[0] >> 8) & 3;
            if (++cur >= 3) {
                cur = 0;
            }
            D_801711D4->work[0] = (D_801711D4->work[0] & ~0x300) | (cur << 8);
            break;
        case 2:
            D_801711D4->work[0] ^= 0x40;
            break;
        case 3:
            D_801711D4->work[0] ^= 0x80;
            if ((D_801711D4->work[0] >> 7) & 1) {
                func_8003EDF4(0x3001);
            } else {
                func_8003EDF4(0x3000);
            }
            break;
        }
    }
    if (D_801711D4->state[3] == 4 && (D_801C2120[0] & 0x80)) {
        D_801711D4->state[1]--;
    }
    func_8004AD28(0x40, 0x18, "7-1 . S Y S T E M   C O N F I G U R A T I O N", 0);
    func_8004AD28(0x78, 0xD0, "SELECT OPTION  = 1P UP or DOWN", 0);
    if (D_801711D4->state[3] == 4) {
        func_8004AD28(0x78, 0xD8, "RETURN TO CONFIGURATION MENU", 6);
        func_8004AD28(0xF0, 0xE0, "= 1P SHOT1", 6);
    } else {
        func_8004AD28(0x78, 0xD8, "MODIFY SETTING = 1P LEFT or RIGHT", 0);
        func_8004AD28(0xF0, 0xE0, "= 1P SHOT1 or SHOT2", 0);
    }
    for (i = 0; i < 5; i++) {
        if (D_801711D4->state[3] == i) {
            func_8004AD28(D_80072650[i].x, D_80072650[i].y, D_80072650[i].str, 1);
        } else {
            func_8004AD28(D_80072650[i].x, D_80072650[i].y, D_80072650[i].str, 0);
        }
    }
    cur = D_801711D4->work[0] & 0x1F;
    switch (D_801C0068.region) {
    case 4:
        func_8004AD28(0xD0, 0x30, D_800726C0[cur], (cur != (D_801859F0 & 0x1F)) * 2);
        break;
    case 5:
        func_8004AD28(0xD0, 0x30, D_800726CC[cur], (cur != (D_801859F0 & 0x1F)) * 2);
        break;
    case 0:
    default:
        func_8004AD28(0xD0, 0x30, D_80072678[cur], (cur != (D_801859F0 & 0x1F)) * 2);
        break;
    }
    cur = (D_801711D4->work[0] >> 8) & 3;
    func_8004AD28(0xD0, 0x40, D_800726F4[cur], (cur != ((D_801859F0 >> 8) & 3)) * 2);
    cur = (D_801711D4->work[0] >> 6) & 1;
    func_8004AD28(0xD0, 0x50, D_800726DC[cur], (cur != ((D_801859F0 >> 6) & 1)) * 2);
    cur = (D_801711D4->work[0] & 0x80) >> 7;
    func_8004AD28(0xD0, 0x60, D_800726EC[cur], (cur != ((D_801859F0 & 0x80) >> 7)) * 2);
    func_8004AD28(0x48, D_801711D4->state[3] * 0x10 + 0x30, ">", 1);
}

MenuEntry D_80072700[] = { { 88, 48, "1. GAME MODE" }, { 88, 64, "2. MAX-ROUND(VS)" }, { 88, 80, "3. EXIT" } };

char *D_80072718[] = { "1 ROUND", "3 ROUNDS", "5 ROUNDS" };

char *D_80072724[] = { "SINGLE MODE(VS)", "DOUBLE MODE(NOT VS)" };

s32 D_8007272C[] = {
    0, 1398101, 2796202, 4194303, 0, 699050, 1398101, 2097151, 0, 349525, 699050, 1048575, 0,
    174762, 349525,
};

u8 D_80072768[][4] = { { 0xFF, 0xFF, 7, 0 } };

u8 D_8007276C[] = {
    3, 0x10, 0xFF, 0, 0, 0x59, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
    0xFF, 0xFF,
};

void func_8002DFCC(void) {
    s32 i;
    s32 cur;
    s32 sys;

    for (i = 0; i < 3; i++) {
        if (D_801711D4->state[3] == i) {
            func_8004AD28(D_80072700[i].x, D_80072700[i].y, D_80072700[i].str, 1);
        } else {
            func_8004AD28(D_80072700[i].x, D_80072700[i].y, D_80072700[i].str, 0);
        }
    }
    if (D_801C2120[0] & 0x1000) {
        D_801711D4->state[3]--;
        if (D_801711D4->state[3] == 0xFFFF) {
            D_801711D4->state[3] = 2;
        }
    }
    if (D_801C2120[0] & 0x4000) {
        D_801711D4->state[3]++;
        if (D_801711D4->state[3] >= 3) {
            D_801711D4->state[3] = 0;
        }
    }
    if (D_801C2120[0] & 0x8080) {
        switch (D_801711D4->state[3]) {
        case 0:
            cur = (D_801711D4->work[1] >> 2) & 1;
            cur = !cur;
            D_801711D4->work[1] = (D_801711D4->work[1] & ~4) | (cur << 2);
            break;
        case 1:
            cur = D_801711D4->work[1] & 3;
            if (--cur < 0) {
                cur = 2;
            }
            D_801711D4->work[1] = (D_801711D4->work[1] & ~3) | cur;
            break;
        }
    }
    if (D_801C2120[0] & 0x2010) {
        switch (D_801711D4->state[3]) {
        case 0:
            cur = (D_801711D4->work[1] >> 2) & 1;
            cur = !cur;
            D_801711D4->work[1] = (D_801711D4->work[1] & ~4) | (cur << 2);
            break;
        case 1:
            cur = D_801711D4->work[1] & 3;
            if (++cur >= 3) {
                cur = 0;
            }
            D_801711D4->work[1] = (D_801711D4->work[1] & ~3) | cur;
            break;
        }
    }
    if ((D_801C2120[0] & 0x80) && D_801711D4->state[3] == 2) {
        D_801711D4->state[1]--;
    }
    func_8004AD28(0x50, 0x18, "7-2 . G A M E   C O N F I G U R A T I O N", 0);
    func_8004AD28(0x78, 0xD0, "SELECT OPTION  = 1P UP or DOWN", 0);
    if (D_801711D4->state[3] == 2) {
        func_8004AD28(0x78, 0xD8, "RETURN TO CONFIGURATION MENU", 6);
        func_8004AD28(0xF0, 0xE0, "= 1P SHOT1", 6);
    } else {
        func_8004AD28(0x78, 0xD8, "MODIFY SETTING = 1P LEFT or RIGHT", 0);
        func_8004AD28(0xF0, 0xE0, "= 1P SHOT1 or SHOT2", 0);
    }
    cur = (D_801711D4->work[1] >> 2) & 1;
    sys = (D_801C1204 >> 2) & 1;
    sprintf((char *)HW_PTR(0x1F800000), "%s", D_80072724[cur]);
    func_8004AD28(0xF8, 0x30, (char *)HW_PTR(0x1F800000), (cur ^ sys) * 2);
    cur = D_801711D4->work[1] & 3;
    sys = D_801C1204 & 3;
    sprintf((char *)HW_PTR(0x1F800000), "%s", D_80072718[cur]);
    func_8004AD28(0xF8, 0x40, (char *)HW_PTR(0x1F800000), (cur != sys) * 2);
    func_8004AD28(0x48, D_801711D4->state[3] * 0x10 + 0x30, ">", 1);
}

MenuEntry D_80072790[] = {
    { 152, 80, "ROM 05" },
    { 152, 96, "ROM 06" },
    { 152, 112, "ROM 07" },
    { 272, 64, "ROM 08" },
    { 272, 80, "ROM 09" },
    { 272, 96, "ROM 10" },
    { 272, 112, "ROM 11" },
    { 272, 128, "ROM 12" },
    { 272, 144, "ROM 13" },
};

u8 D_800727D8 = 0x69;

void func_8002E3D0(void) {
    char (*results)[3] = (char (*)[3])HW_PTR(0x1F800000);
    s32 i;
    s32 c;

    func_8004AD28(0xA8, 0x18, "8 . M E M O R Y  C H E C K", 0);
    if (D_800727D8 != 0x69) {
        func_8002E7B0();
    }
    for (i = 0; i < 2; i++) {
        sprintf((char *)HW_PTR(0x1F800100), "%s", D_80072790[i].str);
        func_8004AD28(D_80072790[i].x, D_80072790[i].y, (char *)HW_PTR(0x1F800100), 0);
    }
    switch (D_801711D4->state[1]) {
    case 0:
        D_801711D4->state[1]++;
        for (i = 0; i < 9; i++) {
            memcpy(results[i], "  ", 3);
        }
    case 1:
        for (i = 0; i < 4; i++) {
            c = *(u8 *)(HW_PTR(0x1F000000) + D_8007272C[i]);
            if (D_8007276C[i] != c) {
                D_801711D4->state[2] = 0xFF;
                memcpy(results[0], "NG", 3);
                D_801711D4->state[1]++;
                return;
            }
        }
        D_801711D4->state[1]++;
        memcpy(results[0], "OK", 3);
        break;
    case 2:
        ROM_SET_BANK(0);
        for (i = 0; i < 4; i++) {
            c = *(u8 *)(HW_PTR(0x1F400000) + D_8007272C[i]);
            if (D_80072768[D_801711D4->state[1]][i] != c) {
                D_801711D4->state[2] = 0xFF;
                memcpy(results[D_801711D4->state[1] - 1], "NG", 3);
                D_801711D4->state[1]++;
                return;
            }
        }
        memcpy(results[D_801711D4->state[1] - 1], "OK", 3);
        D_801711D4->state[1]++;
        break;
    case 3:
        if (D_801711D4->state[2] == 0) {
            D_801711D4->state[1] = 0x80;
            D_801711D4->work[0] = 0x78;
        } else {
            D_801711D4->state[1] = 0xFF;
        }
        break;
    case 0x80:
        D_801711D4->work[0]--;
        if (D_801711D4->work[0] == 0) {
            D_801711D4->state[0]--;
            for (i = 1; i < 7; i++) {
                D_801711D4->state[i] = 0;
            }
        }
        break;
    case 0xFF:
        break;
    }
    for (i = 0; i < 2; i++) {
        func_8004AD28(D_80072790[i].x + 0x40, D_80072790[i].y, results[i], 0);
    }
}

void func_8002E7B0(void) {
    s32 i;
    u8 *p;
    for (i = 0; i < 4; i++) {
        p = (u8 *)(D_8007272C[i] + HW_PTR(0x1F000000));
        sprintf((char *)HW_PTR(0x1F800100), "%x", *p);
        func_8004AD28(i * 24 + 16, 0x20, (char *)HW_PTR(0x1F800100), 0);
    }
    ROM_SET_BANK(0);
    for (i = 0; i < 4; i++) {
        p = (u8 *)(D_8007272C[i] + HW_PTR(0x1F400000));
        sprintf((char *)HW_PTR(0x1F800100), "%x", *p);
        func_8004AD28(i * 24 + 16, 0x30, (char *)HW_PTR(0x1F800100), 0);
    }
    ROM_SET_BANK(0);
    for (i = 0; i < 4; i++) {
        p = (u8 *)(D_8007272C[i] + HW_PTR(0x1F400000));
        sprintf((char *)HW_PTR(0x1F800100), "%x", *p);
        func_8004AD28(i * 24 + 16, 0x40, (char *)HW_PTR(0x1F800100), 0);
    }
    ROM_SET_BANK(2);
    for (i = 0; i < 4; i++) {
        p = (u8 *)(D_8007272C[i] + HW_PTR(0x1F400000));
        sprintf((char *)HW_PTR(0x1F800100), "%x", *p);
        func_8004AD28(i * 24 + 16, 0x50, (char *)HW_PTR(0x1F800100), 0);
    }
    ROM_SET_BANK(3);
    for (i = 0; i < 4; i++) {
        p = (u8 *)(D_8007272C[i] + HW_PTR(0x1F400000));
        sprintf((char *)HW_PTR(0x1F800100), "%x", *p);
        func_8004AD28(i * 24 + 16, 0x60, (char *)HW_PTR(0x1F800100), 0);
    }
    ROM_SET_BANK(4);
    for (i = 0; i < 4; i++) {
        p = (u8 *)(D_8007272C[i] + HW_PTR(0x1F400000));
        sprintf((char *)HW_PTR(0x1F800100), "%x", *p);
        func_8004AD28(i * 24 + 16, 0x70, (char *)HW_PTR(0x1F800100), 0);
    }
    ROM_SET_BANK(5);
    for (i = 0; i < 4; i++) {
        p = (u8 *)(D_8007272C[i] + HW_PTR(0x1F400000));
        sprintf((char *)HW_PTR(0x1F800100), "%x", *p);
        func_8004AD28(i * 24 + 16, 0x80, (char *)HW_PTR(0x1F800100), 0);
    }
    ROM_SET_BANK(6);
    for (i = 0; i < 4; i++) {
        p = (u8 *)(D_8007272C[i] + HW_PTR(0x1F400000));
        sprintf((char *)HW_PTR(0x1F800100), "%x", *p);
        func_8004AD28(i * 24 + 16, 0x90, (char *)HW_PTR(0x1F800100), 0);
    }
    ROM_SET_BANK(7);
    for (i = 0; i < 4; i++) {
        p = (u8 *)(D_8007272C[i] + HW_PTR(0x1F400000));
        sprintf((char *)HW_PTR(0x1F800100), "%x", *p);
        func_8004AD28(i * 24 + 16, 0xA0, (char *)HW_PTR(0x1F800100), 0);
    }
    D_8017688C = 1;
}
