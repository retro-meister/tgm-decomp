#include "game.h"
#include "psyq.h"
u8 g_pause_state;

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
void Ranking_Save(void);

void func_8002D5DC(Process *arg0);
void func_8002E7B0(void);

void func_8002D9B8(void);
void func_8002DFCC(void);
void Settings_Save();
void Settings_ShowSaving();

void (*D_80072620[])(Process *) = { func_8002D9B8, func_8002DFCC, Settings_Save, Settings_ShowSaving };

void func_8002D534(void) {
    Process *p = g_cur_thread;

    switch (p->state[1]) {
    case 0:
        p->state[1] = 1;
        p->state[3] = 0;
        p->state[2] = 0;
        p->work[0] = g_system_settings;
        p->work[1] = g_game_settings;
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

    if (g_pad_pressed[0] & 0x1000) {
        g_cur_thread->state[2]--;
        if (g_cur_thread->state[2] == 0xFFFF) {
            g_cur_thread->state[2] = 3;
        }
    }
    if (g_pad_pressed[0] & 0x4000) {
        g_cur_thread->state[2]++;
        if (g_cur_thread->state[2] >= 4) {
            g_cur_thread->state[2] = 0;
        }
    }
    Text_Print(0x60, 0x18, "7 . C O N F I G U R A T I O N   M E N U", 0);
    {
        s32 val;
        if (D_801C0068.region == 1 || D_801C0068.region == 3) {
            val = 0xE9;
        } else {
            val = 0xE0;
        }
        if ((s16)g_cur_thread->work[0] != val || (s16)g_cur_thread->work[1] != 0) {
            Text_Print(0xE8, 0x58, "DEFAULT", 2);
        } else if (g_cur_thread->state[2] == 2) {
            Text_Print(0xE8, 0x58, "DEFAULT", 1);
        } else {
            Text_Print(0xE8, 0x58, "DEFAULT", 0);
        }
    }
    Text_Print(0xA8, 0xD8, "SELECT = 1P UP or DOWN", 0);
    switch (g_cur_thread->state[2]) {
    case 2:
        Text_Print(0xA8, 0xE0, "RESET  = 1P SHOT1 & SHOT2", 2);
        break;
    case 3:
        Text_Print(0xA8, 0xE0, "EXIT   = 1P SHOT1", 0);
        break;
    default:
        Text_Print(0xA8, 0xE0, "START  = 1P SHOT1", 0);
        break;
    }
    Text_Print(0xC0, g_cur_thread->state[2] * 0x10 + 0x38, ">", 1);
    for (i = 0; i < 4; i++) {
        if (g_cur_thread->state[2] == i) {
            Text_Print(D_80072630[i].x, D_80072630[i].y, D_80072630[i].str, 1);
        } else {
            Text_Print(D_80072630[i].x, D_80072630[i].y, D_80072630[i].str, 0);
        }
    }
    switch (g_cur_thread->state[2]) {
    case 2:
        if (g_pad_history[0].u.p[0] == 0x90) {
            s32 val;
            if (D_801C0068.region == 1 || D_801C0068.region == 3) {
                val = 0xE9;
            } else {
                val = 0xE0;
            }
            g_cur_thread->work[0] = val;
            g_cur_thread->work[1] = 0;
            func_80044630(-1);
            Ranking_Save();
        }
        if (g_pad_history[0].u.p[0] == 0x880 && (*(g_pad_history[0].u.p + 1) & 0x800)) {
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
            g_cur_thread->work[0] = val;
            g_cur_thread->work[1] = 0;
            func_8002EF7C();
            g_coin.unk_18 = 0;
            g_coin.unk_14 = 0;
            g_coin.unk_10 = 0;
            func_80020B34();
            func_80044630(-1);
            Ranking_Save();
        }
        break;
    case 3:
        if (g_pad_pressed[0] & 0x80) {
            g_cur_thread->state[1] = 2;
            g_cur_thread->state[2] = 2;
        }
        break;
    default:
        if (g_pad_pressed[0] & 0x80) {
            g_cur_thread->state[1] = 2;
            g_cur_thread->state[3] = 0;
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

    if (g_pad_pressed[0] & 0x1000) {
        if (g_cur_thread->state[3]-- <= 0) {
            g_cur_thread->state[3] = 4;
        }
    }
    if (g_pad_pressed[0] & 0x4000) {
        g_cur_thread->state[3]++;
        if (g_cur_thread->state[3] >= 5) {
            g_cur_thread->state[3] = 0;
        }
    }
    if (g_pad_pressed[0] & 0x8080) {
        switch (g_cur_thread->state[3]) {
        case 0:
            cur = g_cur_thread->work[0] & 0x1F;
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
            g_cur_thread->work[0] = (g_cur_thread->work[0] & ~0x1F) | cur;
            break;
        case 1:
            cur = (g_cur_thread->work[0] >> 8) & 3;
            if (--cur < 0) {
                cur = 2;
            }
            g_cur_thread->work[0] = (g_cur_thread->work[0] & ~0x300) | (cur << 8);
            break;
        case 2:
            g_cur_thread->work[0] ^= 0x40;
            break;
        case 3:
            g_cur_thread->work[0] ^= 0x80;
            if ((g_cur_thread->work[0] >> 7) & 1) {
                Music_Queue(0x3001);
            } else {
                Music_Queue(0x3000);
            }
            break;
        }
    }
    if (g_pad_pressed[0] & 0x2010) {
        switch (g_cur_thread->state[3]) {
        case 0:
            cur = g_cur_thread->work[0] & 0x1F;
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
            g_cur_thread->work[0] = (g_cur_thread->work[0] & ~0x1F) | cur;
            break;
        case 1:
            cur = (g_cur_thread->work[0] >> 8) & 3;
            if (++cur >= 3) {
                cur = 0;
            }
            g_cur_thread->work[0] = (g_cur_thread->work[0] & ~0x300) | (cur << 8);
            break;
        case 2:
            g_cur_thread->work[0] ^= 0x40;
            break;
        case 3:
            g_cur_thread->work[0] ^= 0x80;
            if ((g_cur_thread->work[0] >> 7) & 1) {
                Music_Queue(0x3001);
            } else {
                Music_Queue(0x3000);
            }
            break;
        }
    }
    if (g_cur_thread->state[3] == 4 && (g_pad_pressed[0] & 0x80)) {
        g_cur_thread->state[1]--;
    }
    Text_Print(0x40, 0x18, "7-1 . S Y S T E M   C O N F I G U R A T I O N", 0);
    Text_Print(0x78, 0xD0, "SELECT OPTION  = 1P UP or DOWN", 0);
    if (g_cur_thread->state[3] == 4) {
        Text_Print(0x78, 0xD8, "RETURN TO CONFIGURATION MENU", 6);
        Text_Print(0xF0, 0xE0, "= 1P SHOT1", 6);
    } else {
        Text_Print(0x78, 0xD8, "MODIFY SETTING = 1P LEFT or RIGHT", 0);
        Text_Print(0xF0, 0xE0, "= 1P SHOT1 or SHOT2", 0);
    }
    for (i = 0; i < 5; i++) {
        if (g_cur_thread->state[3] == i) {
            Text_Print(D_80072650[i].x, D_80072650[i].y, D_80072650[i].str, 1);
        } else {
            Text_Print(D_80072650[i].x, D_80072650[i].y, D_80072650[i].str, 0);
        }
    }
    cur = g_cur_thread->work[0] & 0x1F;
    switch (D_801C0068.region) {
    case 4:
        Text_Print(0xD0, 0x30, D_800726C0[cur], (cur != (g_system_settings & 0x1F)) * 2);
        break;
    case 5:
        Text_Print(0xD0, 0x30, D_800726CC[cur], (cur != (g_system_settings & 0x1F)) * 2);
        break;
    case 0:
    default:
        Text_Print(0xD0, 0x30, D_80072678[cur], (cur != (g_system_settings & 0x1F)) * 2);
        break;
    }
    cur = (g_cur_thread->work[0] >> 8) & 3;
    Text_Print(0xD0, 0x40, D_800726F4[cur], (cur != ((g_system_settings >> 8) & 3)) * 2);
    cur = (g_cur_thread->work[0] >> 6) & 1;
    Text_Print(0xD0, 0x50, D_800726DC[cur], (cur != ((g_system_settings >> 6) & 1)) * 2);
    cur = (g_cur_thread->work[0] & 0x80) >> 7;
    Text_Print(0xD0, 0x60, D_800726EC[cur], (cur != ((g_system_settings & 0x80) >> 7)) * 2);
    Text_Print(0x48, g_cur_thread->state[3] * 0x10 + 0x30, ">", 1);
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
        if (g_cur_thread->state[3] == i) {
            Text_Print(D_80072700[i].x, D_80072700[i].y, D_80072700[i].str, 1);
        } else {
            Text_Print(D_80072700[i].x, D_80072700[i].y, D_80072700[i].str, 0);
        }
    }
    if (g_pad_pressed[0] & 0x1000) {
        g_cur_thread->state[3]--;
        if (g_cur_thread->state[3] == 0xFFFF) {
            g_cur_thread->state[3] = 2;
        }
    }
    if (g_pad_pressed[0] & 0x4000) {
        g_cur_thread->state[3]++;
        if (g_cur_thread->state[3] >= 3) {
            g_cur_thread->state[3] = 0;
        }
    }
    if (g_pad_pressed[0] & 0x8080) {
        switch (g_cur_thread->state[3]) {
        case 0:
            cur = (g_cur_thread->work[1] >> 2) & 1;
            cur = !cur;
            g_cur_thread->work[1] = (g_cur_thread->work[1] & ~4) | (cur << 2);
            break;
        case 1:
            cur = g_cur_thread->work[1] & 3;
            if (--cur < 0) {
                cur = 2;
            }
            g_cur_thread->work[1] = (g_cur_thread->work[1] & ~3) | cur;
            break;
        }
    }
    if (g_pad_pressed[0] & 0x2010) {
        switch (g_cur_thread->state[3]) {
        case 0:
            cur = (g_cur_thread->work[1] >> 2) & 1;
            cur = !cur;
            g_cur_thread->work[1] = (g_cur_thread->work[1] & ~4) | (cur << 2);
            break;
        case 1:
            cur = g_cur_thread->work[1] & 3;
            if (++cur >= 3) {
                cur = 0;
            }
            g_cur_thread->work[1] = (g_cur_thread->work[1] & ~3) | cur;
            break;
        }
    }
    if ((g_pad_pressed[0] & 0x80) && g_cur_thread->state[3] == 2) {
        g_cur_thread->state[1]--;
    }
    Text_Print(0x50, 0x18, "7-2 . G A M E   C O N F I G U R A T I O N", 0);
    Text_Print(0x78, 0xD0, "SELECT OPTION  = 1P UP or DOWN", 0);
    if (g_cur_thread->state[3] == 2) {
        Text_Print(0x78, 0xD8, "RETURN TO CONFIGURATION MENU", 6);
        Text_Print(0xF0, 0xE0, "= 1P SHOT1", 6);
    } else {
        Text_Print(0x78, 0xD8, "MODIFY SETTING = 1P LEFT or RIGHT", 0);
        Text_Print(0xF0, 0xE0, "= 1P SHOT1 or SHOT2", 0);
    }
    cur = (g_cur_thread->work[1] >> 2) & 1;
    sys = (g_game_settings >> 2) & 1;
    sprintf((char *)HW_PTR(0x1F800000), "%s", D_80072724[cur]);
    Text_Print(0xF8, 0x30, (char *)HW_PTR(0x1F800000), (cur ^ sys) * 2);
    cur = g_cur_thread->work[1] & 3;
    sys = g_game_settings & 3;
    sprintf((char *)HW_PTR(0x1F800000), "%s", D_80072718[cur]);
    Text_Print(0xF8, 0x40, (char *)HW_PTR(0x1F800000), (cur != sys) * 2);
    Text_Print(0x48, g_cur_thread->state[3] * 0x10 + 0x30, ">", 1);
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

    Text_Print(0xA8, 0x18, "8 . M E M O R Y  C H E C K", 0);
    if (D_800727D8 != 0x69) {
        func_8002E7B0();
    }
    for (i = 0; i < 2; i++) {
        sprintf((char *)HW_PTR(0x1F800100), "%s", D_80072790[i].str);
        Text_Print(D_80072790[i].x, D_80072790[i].y, (char *)HW_PTR(0x1F800100), 0);
    }
    switch (g_cur_thread->state[1]) {
    case 0:
        g_cur_thread->state[1]++;
        for (i = 0; i < 9; i++) {
            memcpy(results[i], "  ", 3);
        }
    case 1:
        for (i = 0; i < 4; i++) {
            c = *(u8 *)(HW_PTR(0x1F000000) + D_8007272C[i]);
            if (D_8007276C[i] != c) {
                g_cur_thread->state[2] = 0xFF;
                memcpy(results[0], "NG", 3);
                g_cur_thread->state[1]++;
                return;
            }
        }
        g_cur_thread->state[1]++;
        memcpy(results[0], "OK", 3);
        break;
    case 2:
        ROM_SET_BANK(0);
        for (i = 0; i < 4; i++) {
            c = *(u8 *)(HW_PTR(0x1F400000) + D_8007272C[i]);
            if (D_80072768[g_cur_thread->state[1]][i] != c) {
                g_cur_thread->state[2] = 0xFF;
                memcpy(results[g_cur_thread->state[1] - 1], "NG", 3);
                g_cur_thread->state[1]++;
                return;
            }
        }
        memcpy(results[g_cur_thread->state[1] - 1], "OK", 3);
        g_cur_thread->state[1]++;
        break;
    case 3:
        if (g_cur_thread->state[2] == 0) {
            g_cur_thread->state[1] = 0x80;
            g_cur_thread->work[0] = 0x78;
        } else {
            g_cur_thread->state[1] = 0xFF;
        }
        break;
    case 0x80:
        g_cur_thread->work[0]--;
        if (g_cur_thread->work[0] == 0) {
            g_cur_thread->state[0]--;
            for (i = 1; i < 7; i++) {
                g_cur_thread->state[i] = 0;
            }
        }
        break;
    case 0xFF:
        break;
    }
    for (i = 0; i < 2; i++) {
        Text_Print(D_80072790[i].x + 0x40, D_80072790[i].y, results[i], 0);
    }
}

void func_8002E7B0(void) {
    s32 i;
    u8 *p;
    for (i = 0; i < 4; i++) {
        p = (u8 *)(D_8007272C[i] + HW_PTR(0x1F000000));
        sprintf((char *)HW_PTR(0x1F800100), "%x", *p);
        Text_Print(i * 24 + 16, 0x20, (char *)HW_PTR(0x1F800100), 0);
    }
    ROM_SET_BANK(0);
    for (i = 0; i < 4; i++) {
        p = (u8 *)(D_8007272C[i] + HW_PTR(0x1F400000));
        sprintf((char *)HW_PTR(0x1F800100), "%x", *p);
        Text_Print(i * 24 + 16, 0x30, (char *)HW_PTR(0x1F800100), 0);
    }
    ROM_SET_BANK(0);
    for (i = 0; i < 4; i++) {
        p = (u8 *)(D_8007272C[i] + HW_PTR(0x1F400000));
        sprintf((char *)HW_PTR(0x1F800100), "%x", *p);
        Text_Print(i * 24 + 16, 0x40, (char *)HW_PTR(0x1F800100), 0);
    }
    ROM_SET_BANK(2);
    for (i = 0; i < 4; i++) {
        p = (u8 *)(D_8007272C[i] + HW_PTR(0x1F400000));
        sprintf((char *)HW_PTR(0x1F800100), "%x", *p);
        Text_Print(i * 24 + 16, 0x50, (char *)HW_PTR(0x1F800100), 0);
    }
    ROM_SET_BANK(3);
    for (i = 0; i < 4; i++) {
        p = (u8 *)(D_8007272C[i] + HW_PTR(0x1F400000));
        sprintf((char *)HW_PTR(0x1F800100), "%x", *p);
        Text_Print(i * 24 + 16, 0x60, (char *)HW_PTR(0x1F800100), 0);
    }
    ROM_SET_BANK(4);
    for (i = 0; i < 4; i++) {
        p = (u8 *)(D_8007272C[i] + HW_PTR(0x1F400000));
        sprintf((char *)HW_PTR(0x1F800100), "%x", *p);
        Text_Print(i * 24 + 16, 0x70, (char *)HW_PTR(0x1F800100), 0);
    }
    ROM_SET_BANK(5);
    for (i = 0; i < 4; i++) {
        p = (u8 *)(D_8007272C[i] + HW_PTR(0x1F400000));
        sprintf((char *)HW_PTR(0x1F800100), "%x", *p);
        Text_Print(i * 24 + 16, 0x80, (char *)HW_PTR(0x1F800100), 0);
    }
    ROM_SET_BANK(6);
    for (i = 0; i < 4; i++) {
        p = (u8 *)(D_8007272C[i] + HW_PTR(0x1F400000));
        sprintf((char *)HW_PTR(0x1F800100), "%x", *p);
        Text_Print(i * 24 + 16, 0x90, (char *)HW_PTR(0x1F800100), 0);
    }
    ROM_SET_BANK(7);
    for (i = 0; i < 4; i++) {
        p = (u8 *)(D_8007272C[i] + HW_PTR(0x1F400000));
        sprintf((char *)HW_PTR(0x1F800100), "%x", *p);
        Text_Print(i * 24 + 16, 0xA0, (char *)HW_PTR(0x1F800100), 0);
    }
    g_pause_state = 1;
}
