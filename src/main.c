#include "game.h"

typedef struct {
    s16 cur;
    s16 wait;
} RCntSample;

extern volatile u16 g_vblank_count;
u8 g_frame_sync_state;
RCntSample g_rcnt_sample;
extern u16 g_frame_count;
s32 g_vblank_event;
extern s32 g_debug_switch_prev;
extern u8 g_sfx_entries[];
extern u8 g_vab_header[];
extern u8 g_vab_body[];

void File_InitDirectory(void);
void Display_Init(s32, s32, s32);
void Thread_InitAll(void);
void Text_Init(void);
void Coin_ThreadMain(void);
void Test_ThreadMain(void);
void Sound_Init(void);
void Sound_LoadVab(s32, void *, void *, void *);
void Eeprom_ReadAll(void);
s32 ZnPadRead(s32);
void Coin_SaveCounters(void);
void Coin_Reset(void);
void EnterCriticalSection(void);
void VBlank_Handler(void);
void ExitCriticalSection(void);
void Game_LoadGraphics(void);
void Music_Update(void);
void Thread_Schedule(void);
void Text_Flush(void);
void Ranking_FlushText(void);
void Status_Flush(void);
void Transition_Update(void);
void Display_Flip(void);

int main(void) {
    s32 vs;
    s32 a;
    s32 b;
    s32 pad;

    File_InitDirectory();
    g_pause_state = 0;
    g_sys.allow_slowdown = 1;
    g_sys.eeprom_busy = 1;
    g_debug_flags = 0;
    g_debug_switch_prev = 0;
    Display_Init(320, 240, 800);
    Thread_InitAll();
    Text_Init();
    Thread_Start(0, Coin_ThreadMain);
    Thread_Start(2, Test_ThreadMain);
    Sound_Init();
    Sound_LoadVab(0, g_vab_header, g_vab_body, g_sfx_entries);
    Eeprom_ReadAll();
    a = ZnPadRead(1);
    b = ZnPadRead(2);
    pad = ZnSystemRead() & 0x23;
    if (a == 0x200 && b == a && pad == 0x23) {
        g_coin.freeplay_counter = 0;
        g_coin.service_counter = 0;
        g_coin.coin_counter = 0;
        Coin_SaveCounters();
    }
    Coin_Reset();
    EnterCriticalSection();
    g_vblank_event = OpenEvent(0xF2000003, 2, 0x1000, VBlank_Handler);
    ExitCriticalSection();
    EnableEvent(g_vblank_event);
    SetRCnt(0xF2000003, 1, 0x1000);
    StartRCnt(0xF2000003);
    Game_LoadGraphics();
    for (;;) {
        g_frame_count++;
        ResetRCnt(0xF2000001);
        Music_Update();
        Thread_Schedule();
        Text_Flush();
        Ranking_FlushText();
        Status_Flush();
        Transition_Update();
        g_rcnt_sample.cur = GetRCnt(0xF2000001);
        if (g_sys.allow_slowdown == 0) {
            if (g_vblank_count == 0) {
                g_frame_sync_state = 0;
                while (g_vblank_count == 0) {
                    if (DrawSync(1) > 0) {
                        g_rcnt_sample.wait = GetRCnt(0xF2000001);
                    }
                }
            } else {
                g_frame_sync_state = 0xFF;
                vs = g_vblank_count;
                while (g_vblank_count == vs) {
                    if (DrawSync(1) > 0) {
                        g_rcnt_sample.wait = GetRCnt(0xF2000001);
                    }
                }
            }
            ResetGraph(1);
        } else if (g_vblank_count == 0) {
            g_frame_sync_state = 0;
            while (g_vblank_count == 0) {
                if (DrawSync(1) > 0) {
                    g_rcnt_sample.wait = GetRCnt(0xF2000001);
                }
            }
            if (DrawSync(1) > 0) {
                g_frame_sync_state = 1;
                while (g_vblank_count == 1) {
                    if (DrawSync(1) > 0) {
                        g_rcnt_sample.wait = GetRCnt(0xF2000001);
                    }
                }
            }
        } else {
            g_frame_sync_state = 0xFF;
            vs = g_vblank_count;
            while (g_vblank_count == vs) {
                if (DrawSync(1) > 0) {
                    g_rcnt_sample.wait = GetRCnt(0xF2000001);
                }
            }
        }
        Display_Flip();
        g_vblank_count = 0;
    }
}
