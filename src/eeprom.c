#include "game.h"

s32 ZnEepromWrite(void *buf, s32 size, s32 addr);
void Ranking_Init(s32 cmd);
void Ranking_Save(void);
extern s32 g_play_count;
extern s32 g_play_time;
extern s32 g_vs_play_count;
extern s32 g_vs_play_time;

void Coin_DrawCounters(void) {
    sprintf((char *)HW_PTR(0x1F800300), "%06d", g_coin.coin_counter);
    Text_Print(8, 0xD8, (char *)HW_PTR(0x1F800300), 0);
    sprintf((char *)HW_PTR(0x1F800300), "%06d", g_coin.service_counter);
    Text_Print(8, 0xE4, (char *)HW_PTR(0x1F800300), 0);
}

void Settings_Save(void) {
    u32 i;
    char *buf = (char *)HW_PTR(0x1F800100);

    g_sys.eeprom_busy = 1;
    if (((u16)g_game_settings ^ (u16)g_cur_thread->work[1]) & 0x600) {
        Ranking_Init(-1);
        Ranking_Save();
    }
    g_system_settings = g_cur_thread->work[0];
    g_game_settings = g_cur_thread->work[1];
    strcpy((char *)HW_PTR(0x1F800100), (char *)HW_PTR(0x1FBFFFF8));

    i = 0;
    while (ZnEepromWrite(buf, 4, 0) != 4) {
        if (++i >= 3) {
            sprintf((char *)HW_PTR(0x1F800000), "NG:Write Code Data");
            Text_Print(0xB8, 0xA0, (char *)HW_PTR(0x1F800000), 2);
            return;
        }
    }
    i = 0;
    while (ZnEepromWrite(buf, 4, 4) != 4) {
        if (++i >= 3) {
            sprintf((char *)HW_PTR(0x1F800000), "NG:Write Code Data");
            Text_Print(0xB8, 0xA0, (char *)HW_PTR(0x1F800000), 2);
            return;
        }
    }
    i = 0;
    while (ZnEepromWrite(&g_system_settings, 2, 8) != 2) {
        if (++i >= 3) {
            sprintf((char *)HW_PTR(0x1F800000), "NG:Write System DataA");
            Text_Print(0xB8, 0xA0, (char *)HW_PTR(0x1F800000), 2);
            memcpy(buf, "NGNG", 5);
            ZnEepromWrite(buf, 4, 0);
            return;
        }
    }
    i = 0;
    while (ZnEepromWrite(&g_system_settings, 2, 10) != 2) {
        if (++i >= 3) {
            sprintf((char *)HW_PTR(0x1F800000), "NG:Write System DataB");
            Text_Print(0xB8, 0xA0, (char *)HW_PTR(0x1F800000), 2);
            memcpy(buf, "NGNG", 5);
            ZnEepromWrite(buf, 4, 0);
            return;
        }
    }
    i = 0;
    while (ZnEepromWrite(&g_game_settings, 2, 12) != 2) {
        if (++i >= 3) {
            sprintf((char *)HW_PTR(0x1F800000), "NG:Write Game DataA");
            Text_Print(0xB8, 0xA0, (char *)HW_PTR(0x1F800000), 2);
            memcpy(buf, "NGNG", 5);
            ZnEepromWrite(buf, 4, 0);
            return;
        }
    }
    i = 0;
    while (ZnEepromWrite(&g_game_settings, 2, 14) != 2) {
        if (++i >= 3) {
            sprintf((char *)HW_PTR(0x1F800000), "NG:Write Game DataB");
            Text_Print(0xB8, 0xA0, (char *)HW_PTR(0x1F800000), 2);
            memcpy(buf, "NGNG", 5);
            ZnEepromWrite(buf, 4, 0);
            return;
        }
    }
    g_cur_thread->state[2] = 3;
    g_cur_thread->state[3] = 0;
    g_sys.eeprom_busy = 0;
}

void Settings_ShowSaving(void) {
    s32 i;

    Text_Print(0x68, 0x70, "NOW  SAVING  NEW  CONFIGURATION", 0);
    Text_Print(0x130, 0x80, "IN  EEPROM...", 0);
    if (++g_cur_thread->state[3] > 0x40) {
        g_cur_thread->state[0]--;
        for (i = 1; i < 7; i++) {
            g_cur_thread->state[i] = 0;
        }
    }
}

void Stats_Save(void) {
    u32 i;

    g_sys.eeprom_busy = 1;
    for (i = 0; i < 3; i++) {
        if (ZnEepromWrite(&g_play_count, 4, 0x40) == 4) {
            break;
        }
    }
    for (i = 0; i < 3; i++) {
        if (ZnEepromWrite(&g_play_count, 4, 0x44) == 4) {
            break;
        }
    }
    for (i = 0; i < 3; i++) {
        if (ZnEepromWrite(&g_play_time, 4, 0x38) == 4) {
            break;
        }
    }
    for (i = 0; i < 3; i++) {
        if (ZnEepromWrite(&g_play_time, 4, 0x3C) == 4) {
            break;
        }
    }
}

void Stats_SaveVs(void) {
    u32 i;

    g_sys.eeprom_busy = 1;
    for (i = 0; i < 3; i++) {
        if (ZnEepromWrite(&g_vs_play_count, 4, 0x50) == 4) {
            break;
        }
    }
    for (i = 0; i < 3; i++) {
        if (ZnEepromWrite(&g_vs_play_count, 4, 0x54) == 4) {
            break;
        }
    }
    for (i = 0; i < 3; i++) {
        if (ZnEepromWrite(&g_vs_play_time, 4, 0x48) == 4) {
            break;
        }
    }
    for (i = 0; i < 3; i++) {
        if (ZnEepromWrite(&g_vs_play_time, 4, 0x4C) == 4) {
            break;
        }
    }
}

void func_8002F174(void) {
}

void func_8002F17C(void) {
}
