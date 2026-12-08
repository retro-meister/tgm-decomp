#include "common.h"

typedef struct {
    s16 unk_00;
    s16 unk_02;
    s32 unk_04;
    u8 pad_08[0x04];
    s32 unk_0C;
    u8 pad_10[0x38];
    u16 state[8];
} Process;

typedef struct {
    u8 flags;
    u8 unk_01;
    u8 state[2];
    u8 coins[2];
    u8 credits[2];
    u8 unk_08;
    u8 unk_09;
    s16 unk_0A;
    u8 timer[2];
    u8 pad_0E[2];
    s32 unk_10;
    s32 unk_14;
    s32 unk_18;
} CoinState;

extern CoinState D_80172378;
extern Process *D_801711D4;
extern u16 D_801C2128[2];
extern u16 D_801C212A;
extern char D_8006E920[];
extern char D_8006E93C[];
extern char D_8006E95C[];
extern char D_8006E97C[];
extern char D_8006E718[];

void func_8004AD28(s32 x, s32 y, char *str, s32 color);
void func_8006DD60(s32);
void func_8006DD90(s32);

void func_8002D2C0(void) {
    s32 i;

    func_8004AD28(0x98, 0x18, D_8006E920, 0);
    func_8004AD28(0x90, 0x38, D_8006E93C, 0);
    func_8004AD28(0x90, 0x48, D_8006E95C, 0);
    func_8004AD28(0x90, 0x60, D_8006E97C, 0);
    func_8004AD28(0xA0, 0xD8, D_8006E718, 0);

    switch (D_801711D4->state[2]) {
    case 0:
        D_801711D4->state[2]++;
        func_8006DD60(2);
        func_8006DD60(0x20);
    case 1:
        if (D_801C2128[0] & 0x80) {
            func_8006DD90(2);
        } else {
            func_8006DD60(2);
        }
        if (D_801C212A & 0x80) {
            func_8006DD90(0x20);
        } else {
            func_8006DD60(0x20);
        }
        switch (D_80172378.state[0]) {
        case 0:
            if (D_801C2128[0] & 0x10) {
                D_80172378.state[0] = 1;
                D_80172378.timer[0] = 50;
            }
            break;
        case 1:
            if (!(D_801C2128[0] & 0x10)) {
                D_80172378.state[0] = 0;
                D_80172378.unk_0A++;
                if (D_80172378.coins[0] < 0xFF) {
                    D_80172378.coins[0]++;
                }
            }
            if (--D_80172378.timer[0] == 0) {
                D_80172378.state[0]++;
            }
            break;
        case 2:
            if (!(D_801C2128[0] & 0x10)) {
                D_80172378.state[0] = 0;
            }
            break;
        }
        break;
    }

    if ((D_801C2128[0] & 0x880) == 0x880) {
        func_8006DD90(2);
        func_8006DD90(0x20);
        D_801711D4->state[0]--;
        for (i = 1; i < 7; i++) {
            D_801711D4->state[i] = 0;
        }
    }
}
