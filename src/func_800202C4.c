#include "common.h"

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
extern u16 D_801859F0;

s32 func_8006DCC8(void);
void func_8003F028(s32 arg0, s32 arg1, s32 arg2);

void func_800202C4(s32 mask, s32 id) {
    s32 buttons;
    s32 other;

    buttons = func_8006DCC8();
    other = mask != 1;
    if ((D_801859F0 & 0x1F) != 17) {
        switch (D_80172378.state[other]) {
        case 0:
            if ((buttons & mask) == mask) {
                D_80172378.state[other] = 1;
                D_80172378.timer[other] = 50;
            }
            break;
        case 1:
            if (!(buttons & mask)) {
                D_80172378.state[other] = 0;
                func_8003F028(0, 7, -1);
                D_80172378.unk_10++;
                D_80172378.unk_0A++;
                if (D_80172378.coins[0] < 0xFF) {
                    D_80172378.coins[0]++;
                }
            } else if (--D_80172378.timer[other] == 0) {
                D_80172378.state[other]++;
            }
            break;
        case 2:
            if (!(buttons & mask)) {
                D_80172378.state[other] = 0;
            }
            break;
        }
    } else {
        switch (D_80172378.state[other]) {
        case 0:
            if ((buttons & mask) == mask) {
                D_80172378.state[other] = 1;
            }
            break;
        case 1:
            if (!(buttons & mask)) {
                D_80172378.state[other] = 0;
                func_8003F028(0, 7, -1);
            }
            break;
        }
    }
}
