#include "game.h"

typedef struct {
    s16 cur;
    s16 wait;
} RCntSample;

extern volatile u16 g_vblank_count;
u8 D_801859BA;
RCntSample D_80172360;
extern u16 g_frame_count;
s32 D_80172270;
extern s32 D_80176920;
extern u8 g_sfx_entries[];
extern u8 g_vab_header[];
extern u8 g_vab_body[];

void File_InitDirectory(void);
void Display_Init(s32, s32, s32);
void Thread_InitAll(void);
void func_8004A8E0(void);
void Coin_ThreadMain(void);
void func_8002AC54(void);
void Sound_Init(void);
void Sound_LoadVab(s32, void *, void *, void *);
void func_80042F24(void);
s32 ZnPadRead(s32);
void func_80020B34(void);
void Coin_Reset(void);
void EnterCriticalSection(void);
void VBlank_Handler(void);
void ExitCriticalSection(void);
void func_8004F090(void);
void Music_Update(void);
void Thread_Schedule(void);
void func_8004A710(void);
void func_8004512C(void);
void func_800283A8(void);
void func_80039768(void);
void Display_Flip(void);

int main(void) {
    s32 vs;
    s32 a;
    s32 b;
    s32 pad;

    File_InitDirectory();
    g_pause_state = 0;
    D_801C0068.unk_01 = 1;
    D_801C0068.unk_12 = 1;
    g_debug_flags = 0;
    D_80176920 = 0;
    Display_Init(320, 240, 800);
    Thread_InitAll();
    func_8004A8E0();
    Thread_Start(0, Coin_ThreadMain);
    Thread_Start(2, func_8002AC54);
    Sound_Init();
    Sound_LoadVab(0, g_vab_header, g_vab_body, g_sfx_entries);
    func_80042F24();
    a = ZnPadRead(1);
    b = ZnPadRead(2);
    pad = ZnSystemRead() & 0x23;
    if (a == 0x200 && b == a && pad == 0x23) {
        g_coin.unk_18 = 0;
        g_coin.unk_14 = 0;
        g_coin.unk_10 = 0;
        func_80020B34();
    }
    Coin_Reset();
    EnterCriticalSection();
    D_80172270 = OpenEvent(0xF2000003, 2, 0x1000, VBlank_Handler);
    ExitCriticalSection();
    EnableEvent(D_80172270);
    SetRCnt(0xF2000003, 1, 0x1000);
    StartRCnt(0xF2000003);
    func_8004F090();
    for (;;) {
        g_frame_count++;
        ResetRCnt(0xF2000001);
        Music_Update();
        Thread_Schedule();
        func_8004A710();
        func_8004512C();
        func_800283A8();
        func_80039768();
        D_80172360.cur = GetRCnt(0xF2000001);
        if (D_801C0068.unk_01 == 0) {
            if (g_vblank_count == 0) {
                D_801859BA = 0;
                while (g_vblank_count == 0) {
                    if (DrawSync(1) > 0) {
                        D_80172360.wait = GetRCnt(0xF2000001);
                    }
                }
            } else {
                D_801859BA = 0xFF;
                vs = g_vblank_count;
                while (g_vblank_count == vs) {
                    if (DrawSync(1) > 0) {
                        D_80172360.wait = GetRCnt(0xF2000001);
                    }
                }
            }
            ResetGraph(1);
        } else if (g_vblank_count == 0) {
            D_801859BA = 0;
            while (g_vblank_count == 0) {
                if (DrawSync(1) > 0) {
                    D_80172360.wait = GetRCnt(0xF2000001);
                }
            }
            if (DrawSync(1) > 0) {
                D_801859BA = 1;
                while (g_vblank_count == 1) {
                    if (DrawSync(1) > 0) {
                        D_80172360.wait = GetRCnt(0xF2000001);
                    }
                }
            }
        } else {
            D_801859BA = 0xFF;
            vs = g_vblank_count;
            while (g_vblank_count == vs) {
                if (DrawSync(1) > 0) {
                    D_80172360.wait = GetRCnt(0xF2000001);
                }
            }
        }
        Display_Flip();
        g_vblank_count = 0;
    }
}
