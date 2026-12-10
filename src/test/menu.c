#include "game.h"

extern u16 g_debug_pads[4];
void Transition_Reset(void);
void Sound_StopAll(void);
void Thread_Stop(s32);
void ZnCoinOutClear2(s32);
s16 g_test_cursor;
typedef struct {
    s16 x;
    s16 y;
    char *text;
} MenuItem;

typedef struct {
    MenuItem item[9];
} Menu;

void Coin_ThreadMain(void);

void Test_CheckSwitch(void);
void Test_Update(void);
s32 Test_Menu(Process *proc);

void Test_Input();
void Test_Output();
void Test_Sound();
void Test_Color();
void Test_CrossHatch();
void Test_GameData();
void Test_Config();
void Test_MemoryCheck();

void (*g_test_pages[])(Process *) = {
    Test_Input, Test_Output, Test_Sound, Test_Color, Test_CrossHatch, Test_GameData,
    Test_Config, Test_MemoryCheck,
};

void Test_ThreadMain(void) {
    s32 i;

    for (i = 7; i >= 0; i--) {
        g_cur_thread->state[i] = 0;
    }
    while (1) {
        switch (g_cur_thread->state[7]) {
        case 0:
            Test_CheckSwitch();
            break;
        case 1:
            Test_Update();
            break;
        }
        Thread_Wait(1);
    }
}

void Test_CheckSwitch(void) {
    RECT rect;
    s32 sw;
    PlayerState *p1;
    PlayerState *p2;

    sw = ZnSystemRead();
    if ((g_debug_pads[3] & 1) || (sw & 0x10)) {
        g_cur_thread->state[7]++;
        rect.w = 0x300;
        rect.x = 0;
        rect.y = 0;
        rect.h = 0x1E0;
        p1 = &g_players[0];
        p2 = &g_players[1];
        p1->flags &= ~0x80000;
        p2->flags &= ~0x80000;
        ClearImage(&rect, 0, 0, 0);
        SetDispMask(0);
        DrawSync(0);
        GsInitGraph(0x200, 0xF0, 0, 0, 0);
        SetGeomOffset(0x100, 0x80);
        SetDefDrawEnv(&DB_BUF[0].draw, 0, 0, 0x200, 0xF0);
        SetDefDispEnv(&DB_BUF[0].disp, 0, 0xF0, 0x200, 0xF0);
        SetDefDrawEnv(&DB_BUF[1].draw, 0, 0xF0, 0x200, 0xF0);
        SetDefDispEnv(&DB_BUF[1].disp, 0, 0, 0x200, 0xF0);
        DB_BUF[0].draw.isbg = DB_BUF[1].draw.isbg = 1;
        DB_BUF[0].draw.dtd = DB_BUF[1].draw.dtd = 1;
        SetDispMask(1);
        Transition_Reset();
        Music_Queue(0);
        Sound_StopAll();
        g_sys.allow_slowdown = 1;
        g_sys.attract = 0;
        g_sys.test_mode = 1;
        Thread_Stop(0);
        Thread_Stop(1);
        Coin_SaveCounters();
        g_coin.timer.both = 0;
        g_coin.credits[1] = 0;
        g_coin.credits[0] = 0;
        g_coin.coins[1] = 0;
        g_coin.coins[0] = 0;
        g_coin.state.both = 0;
        g_coin.service_state = 0;
        g_coin.flags = 3;
        ZnCoinOutClear2(2);
        ZnCoinOutClear2(0x20);
    }
}

void Test_Update(void) {
    Process *p = g_cur_thread;

    switch (p->state[0]) {
    case 0:
        p->state[0] = 1;
        g_test_cursor = 0;
        break;
    case 1:
        p->state[0] = 2;
        break;
    case 2:
        Test_Menu(p);
        break;
    default:
        g_test_pages[g_test_cursor](p);
        break;
    }
}

s32 Test_Menu(Process *proc) {
    Menu menu = {
        {
            { 0xB8, 0x30, "1.  INPUT" },
            { 0xB8, 0x40, "2.  OUTPUT" },
            { 0xB8, 0x50, "3.  SOUND" },
            { 0xB8, 0x60, "4.  COLOR" },
            { 0xB8, 0x70, "5.  DOT CROSS HATCH" },
            { 0xB8, 0x80, "6.  GAME DATA" },
            { 0xB8, 0x90, "7.  CONFIGURATION" },
            { 0xB8, 0xA0, "8.  MEMORY CHECK" },
            { 0xB8, 0xB0, "9.  EXIT" },
        },
    };
    RECT rect;
    s32 i;
    s32 mode;

    if (g_sys.region == 1 || g_sys.region == 3) {
        mode = 0xE9;
    } else {
        mode = 0xE0;
    }
    setRGB0(&DB_BUF[0].draw, 0, 0, 0);
    setRGB0(&DB_BUF[1].draw, 0, 0, 0);
    if (g_pad_pressed[0] & 0x1000) {
        if (--g_test_cursor < 0) {
            g_test_cursor = 8;
        }
    }
    if (g_pad_pressed[0] & 0x4000) {
        if (++g_test_cursor >= 9) {
            g_test_cursor = 0;
        }
    }
    Text_Print(0xB8, 0x18, "T E S T  M E N U", 0);
    Text_Print(0xA8, 0xD8, "SELECT = 1P UP or DOWN", 0);
    Text_Print(0xA8, 0xE0, "START  = 1P SHOT1", 0);
    Text_Print(0xA0, g_test_cursor * 0x10 + 0x30, ">", 1);
    for (i = 0; i < 9; i++) {
        if (i == g_test_cursor) {
            Text_Print(menu.item[i].x, menu.item[i].y, menu.item[i].text, 1);
        } else if (i == 6) {
            if (mode != (s16)g_system_settings || g_game_settings != 0) {
                Text_Print(menu.item[i].x, menu.item[i].y, menu.item[i].text, 2);
            } else {
                Text_Print(menu.item[i].x, menu.item[i].y, menu.item[i].text, 0);
            }
        } else {
            Text_Print(menu.item[i].x, menu.item[i].y, menu.item[i].text, 0);
        }
    }
    if (g_pad_pressed[0] & 0x80) {
        if (g_test_cursor == 8) {
            rect.w = 0x3FF;
            rect.x = 0;
            rect.y = 0;
            rect.h = 0x1FF;
            ClearImage(&rect, 0, 0, 0);
            SetDispMask(0);
            Thread_Start(0, Coin_ThreadMain);
            for (i = 7; i >= 0; i--) {
                g_cur_thread->state[i] = 0;
            }
            DrawSync(0);
            GsInitGraph(0x140, 0xF0, 0, 0, 0);
            SetGeomOffset(0xA0, 0x80);
            SetDefDrawEnv(&DB_BUF[0].draw, 0, 0, 0x140, 0xF0);
            SetDefDispEnv(&DB_BUF[0].disp, 0, 0xF0, 0x140, 0xF0);
            SetDefDrawEnv(&DB_BUF[1].draw, 0, 0xF0, 0x140, 0xF0);
            SetDefDispEnv(&DB_BUF[1].disp, 0, 0, 0x140, 0xF0);
            DB_BUF[0].draw.isbg = DB_BUF[1].draw.isbg = 1;
            DB_BUF[0].draw.dtd = DB_BUF[1].draw.dtd = 1;
            SetDispMask(1);
        } else {
            g_cur_thread->state[0]++;
        }
    }
}
