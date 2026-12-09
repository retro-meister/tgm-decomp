#include "common.h"
#include "psyq.h"

typedef struct {
    s16 unk_00;
    s16 unk_02;
    s32 unk_04;
    u8 pad_08[0x04];
    s32 unk_0C;
    u8 pad_10[0x38];
    u16 state[8];
    s16 timer[8];
} Process;

typedef struct {
    u8 region;
    u8 unk_01;
    u8 unk_02;
    u8 unk_03;
    u8 unk_04;
    u8 unk_05;
    u8 unk_06;
    u8 pad_07;
    s32 unk_08;
    u8 pad_0C[0x02];
    u8 unk_0E[2];
} SysConfig;

typedef struct {
    u8 flags;
    u8 unk_01;
    s16 unk_02;
    u8 coins[2];
    u8 credits[2];
    u8 unk_08;
    u8 unk_09;
    s16 unk_0A;
    s16 unk_0C;
} CoinState;

typedef struct {
    s32 unk_00;
    u8 pad_04[0x10];
    s32 unk_14;
} SceneState;

typedef struct {
    RECT clip;
    s16 ofs[2];
    RECT tw;
    u16 tpage;
    u8 dtd;
    u8 dfe;
    u8 isbg;
    u8 r0, g0, b0;
    u8 dr_env[0x40];
} DRAWENV;

typedef struct {
    u8 disp[0x14];
    DRAWENV draw;
    u32 ot[0x41A];
} DB;

extern Process *D_801711D4;
extern SysConfig D_801C0068;
extern CoinState D_80172378;
extern SceneState D_80172300;
extern u32 D_801859A0;
extern u16 D_801859F0;
extern s16 D_801C1204;
extern s32 D_801C1208;
extern u32 D_801C005C;
extern u16 D_801C2120[2];
extern u16 D_801C2128[2];
extern u8 D_8007425C[2][4];
extern u8 D_80172376;
extern u8 D_801C5BB0;

void func_80059000(s32);
void func_800419F0(void);
void func_8003FD40(void);
void func_8003FD88(void);
void func_80042F88(void);
void func_8006DD60(s32);
void func_8006DD90(s32);
void func_8003EDF4(s32);
void func_800513CC(void);
void func_80051370(void);
void func_800396E4(void);
void func_800432BC(void);
void func_80059098(s32);
void func_8005DC4C(s32, s32, s32, s32, s32);
void func_80060D2C(s32, s32);
void func_8005762C(DRAWENV *, s32, s32, s32, s32);
void func_800576E0(void *, s32, s32, s32, s32);
void func_80042D98(void);
void func_80042E40(void);
void func_80043358(void);
void func_80051D44(void);
void func_80044630(s32);
void func_80020DCC(void);
void func_800325D0(void);
void func_8004F6C4(s32, void (*)(void));
void func_8004F808(void (*)(void));
void func_8004F724(s32);

#define COIN_FLAGS (*(volatile u8 *)&D_80172378.flags)

#define SET_SCREEN(w, cx)                                                  \
    func_80059098(0);                                                      \
    func_8005DC4C(w, 0xF0, 0, 0, 0);                                       \
    func_80060D2C(cx, 0x80);                                               \
    func_8005762C(&((DB *)0x801E8000)[0].draw, 0, 0, w, 0xF0);             \
    func_800576E0(&((DB *)0x801E8000)[0].disp, 0, 0xF0, w, 0xF0);          \
    func_8005762C(&((DB *)0x801E8000)[1].draw, 0, 0xF0, w, 0xF0);          \
    func_800576E0(&((DB *)0x801E8000)[1].disp, 0, 0, w, 0xF0);             \
    ((DB *)0x801E8000)[0].draw.isbg = ((DB *)0x801E8000)[1].draw.isbg = 1; \
    ((DB *)0x801E8000)[0].draw.dtd = ((DB *)0x801E8000)[1].draw.dtd = 1

void func_80042710(void) {
    s32 i;
    u32 sel;

    func_80059000(0);
    D_801711D4->state[0] = 0;
    while (1) {
        func_800419F0();
        switch (D_801711D4->state[0]) {
        case 0:
            func_8003FD40();
            if ((D_801859A0 & 1) && (D_801C2128[1] & 0x80)) {
                D_801859A0 |= 0x10;
            } else {
                D_801859A0 &= ~0x10;
            }
            if ((D_801859A0 & 1) && (D_801C2128[0] & 0x80)) {
                D_801859A0 |= 8;
            } else {
                D_801859A0 &= ~8;
            }
            D_80172378.flags = D_80172378.unk_01 = D_80172378.unk_02 = D_80172378.coins[0] =
                D_80172378.coins[1] = D_80172378.credits[0] = D_80172378.credits[1] =
                    D_80172378.unk_0C = 0;
            func_8003FD88();
            D_801859F0 = 0xE0;
            D_801C1204 = 0;
            func_80042F88();
            sel = D_801859F0;
            D_801C0068.unk_0E[0] = D_8007425C[0][(sel >> 8) & 3];
            D_801C0068.unk_0E[1] = D_8007425C[1][(sel >> 8) & 3];
            if ((sel & 0x1F) == 0x11) {
                D_80172378.flags = COIN_FLAGS | 3;
                func_8006DD90(2);
                func_8006DD90(0x20);
            } else if (((sel >> 8) & 3) == 2) {
                D_80172378.flags = COIN_FLAGS | 2;
                func_8006DD60(2);
                func_8006DD90(0x20);
            } else {
                func_8006DD60(2);
                func_8006DD60(0x20);
            }
            func_8003EDF4(((D_801859F0 & 0x80) >> 7) ? 0x3001 : 0x3000);
            D_801C0068.unk_02 = 0;
            D_801C0068.unk_03 = 1;
            D_801C0068.unk_06 = 0;
            D_801C005C = 0x800;
            D_801C1208 = 0x800;
            D_801C0068.unk_08 = 0;
            D_80172300.unk_14 = 0;
            D_80172376 = 0;
            D_80172300.unk_00 = 0;
            D_801C5BB0 = 0;
            func_800513CC();
            func_80051370();
            func_800396E4();
            D_801711D4->state[0]++;
            ((DRAWENV *)0x801E8014)->r0 = 0;
            ((DRAWENV *)0x801E8014)->g0 = 0;
            ((DRAWENV *)0x801E8014)->b0 = 0;
            ((DRAWENV *)0x801E90EC)->r0 = 0;
            ((DRAWENV *)0x801E90EC)->g0 = 0;
            ((DRAWENV *)0x801E90EC)->b0 = 0;
            break;
        case 1:
            ((DRAWENV *)0x801E8014)->r0 = 0;
            ((DRAWENV *)0x801E8014)->g0 = 0;
            ((DRAWENV *)0x801E8014)->b0 = 0;
            ((DRAWENV *)0x801E90EC)->r0 = 0;
            ((DRAWENV *)0x801E90EC)->g0 = 0;
            ((DRAWENV *)0x801E90EC)->b0 = 0;
            D_801711D4->state[0]++;
            D_801711D4->timer[0] = 0xF0;
            func_800432BC();
            for (i = 1; i < 8; i++) {
                D_801711D4->state[i] = 0;
                D_801711D4->timer[i] = 0;
            }
            D_801711D4->timer[1] = 0xB4;
            break;
        case 2:
            switch (D_801711D4->state[1]) {
            case 0:
                D_801711D4->state[1]++;
                SET_SCREEN(0x200, 0x100);
                break;
            case 1:
            case 2:
            case 3:
                D_801711D4->state[1]++;
                break;
            case 4:
                D_801711D4->state[1] = 10;
                func_80059000(1);
                break;
            case 10:
                func_80042D98();
                if (D_801C2120[0] | D_801C2120[1]) {
                    D_801711D4->timer[1] = 0xB4;
                    D_801711D4->state[1]++;
                } else if (--D_801711D4->timer[1] == 0) {
                    D_801711D4->timer[1] = 0xB4;
                    D_801711D4->state[1]++;
                }
                break;
            case 11:
                func_80042E40();
                if (D_801C2120[0] | D_801C2120[1]) {
                    D_801711D4->state[1] = 0;
                    D_801711D4->timer[1] = 0;
                    D_801711D4->state[0]++;
                    SET_SCREEN(0x140, 0xA0);
                } else if (--D_801711D4->timer[1] == 0) {
                    D_801711D4->state[1] = 0;
                    D_801711D4->timer[1] = 0;
                    D_801711D4->state[0]++;
                    SET_SCREEN(0x140, 0xA0);
                }
                break;
            }
            break;
        case 3:
            func_80043358();
            func_80051D44();
            func_80044630(0);
            func_80044630(2);
            ((DRAWENV *)0x801E8014)->r0 = 0;
            ((DRAWENV *)0x801E8014)->g0 = 0;
            ((DRAWENV *)0x801E8014)->b0 = 0;
            ((DRAWENV *)0x801E90EC)->r0 = 0;
            ((DRAWENV *)0x801E90EC)->g0 = 0;
            ((DRAWENV *)0x801E90EC)->b0 = 0;
            D_801C0068.unk_06 = 1;
            D_801711D4->state[0] = 0;
            func_8004F6C4(1, func_80020DCC);
            func_8004F808(func_800325D0);
            break;
        }
        func_8004F724(1);
    }
}
