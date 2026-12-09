#include "game.h"

typedef struct {
    s16 cur;
    s16 wait;
} RCntSample;

extern volatile u16 D_80172358;
u8 D_801859BA;
RCntSample D_80172360;
extern u16 D_8017976C;
s32 D_80172270;
extern s32 D_80176920;
extern u8 D_80079DB8[];
extern u8 D_8007A820[];
extern u8 D_8007B844[];

void func_8003FCA0(void);
void func_80040C68(s32, s32, s32);
void func_8004F5C0(void);
void func_8004A8E0(void);
void func_8004F6C4(s32, void (*)(void));
void func_80042710(void);
void func_8002AC54(void);
void func_8003EC28(void);
void func_8003EEF4(s32, void *, void *, void *);
void func_80042F24(void);
s32 ZnPadRead(s32);
void func_80020B34(void);
void func_800435E0(void);
void EnterCriticalSection(void);
s32 OpenEvent(u32, s32, s32, void (*)(void));
void func_80041A68(void);
void ExitCriticalSection(void);
void EnableEvent(s32);
void SetRCnt(u32, s32, s32);
void StartRCnt(u32);
void func_8004F090(void);
void ResetRCnt(u32);
void func_8003ED18(void);
void func_8004F60C(void);
void func_8004A710(void);
void func_8004512C(void);
void func_800283A8(void);
void func_80039768(void);
s16 GetRCnt(u32);
s32 DrawSync(s32);
void ResetGraph(s32);
void func_80041C88(void);

int main(void) {
    s32 vs;
    s32 a;
    s32 b;
    s32 pad;

    func_8003FCA0();
    D_8017688C = 0;
    D_801C0068.unk_01 = 1;
    D_801C0068.unk_12 = 1;
    D_801859A0 = 0;
    D_80176920 = 0;
    func_80040C68(320, 240, 800);
    func_8004F5C0();
    func_8004A8E0();
    func_8004F6C4(0, func_80042710);
    func_8004F6C4(2, func_8002AC54);
    func_8003EC28();
    func_8003EEF4(0, D_8007A820, D_8007B844, D_80079DB8);
    func_80042F24();
    a = ZnPadRead(1);
    b = ZnPadRead(2);
    pad = ZnSystemRead() & 0x23;
    if (a == 0x200 && b == a && pad == 0x23) {
        D_80172378.unk_18 = 0;
        D_80172378.unk_14 = 0;
        D_80172378.unk_10 = 0;
        func_80020B34();
    }
    func_800435E0();
    EnterCriticalSection();
    D_80172270 = OpenEvent(0xF2000003, 2, 0x1000, func_80041A68);
    ExitCriticalSection();
    EnableEvent(D_80172270);
    SetRCnt(0xF2000003, 1, 0x1000);
    StartRCnt(0xF2000003);
    func_8004F090();
    for (;;) {
        D_8017976C++;
        ResetRCnt(0xF2000001);
        func_8003ED18();
        func_8004F60C();
        func_8004A710();
        func_8004512C();
        func_800283A8();
        func_80039768();
        D_80172360.cur = GetRCnt(0xF2000001);
        if (D_801C0068.unk_01 == 0) {
            if (D_80172358 == 0) {
                D_801859BA = 0;
                while (D_80172358 == 0) {
                    if (DrawSync(1) > 0) {
                        D_80172360.wait = GetRCnt(0xF2000001);
                    }
                }
            } else {
                D_801859BA = 0xFF;
                vs = D_80172358;
                while (D_80172358 == vs) {
                    if (DrawSync(1) > 0) {
                        D_80172360.wait = GetRCnt(0xF2000001);
                    }
                }
            }
            ResetGraph(1);
        } else if (D_80172358 == 0) {
            D_801859BA = 0;
            while (D_80172358 == 0) {
                if (DrawSync(1) > 0) {
                    D_80172360.wait = GetRCnt(0xF2000001);
                }
            }
            if (DrawSync(1) > 0) {
                D_801859BA = 1;
                while (D_80172358 == 1) {
                    if (DrawSync(1) > 0) {
                        D_80172360.wait = GetRCnt(0xF2000001);
                    }
                }
            }
        } else {
            D_801859BA = 0xFF;
            vs = D_80172358;
            while (D_80172358 == vs) {
                if (DrawSync(1) > 0) {
                    D_80172360.wait = GetRCnt(0xF2000001);
                }
            }
        }
        func_80041C88();
        D_80172358 = 0;
    }
}
