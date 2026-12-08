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
    u16 unk_58;
    u16 unk_5A;
    s16 unk_5C;
    s16 unk_5E;
} Process;

typedef struct {
    u8 region;
    u8 unk_01;
    u8 unk_02;
    u8 unk_03;
    u8 unk_04;
    u8 unk_05;
    u8 unk_06;
    u8 pad_07[0x07];
    u8 unk_0E[2];
    u8 pad_10[0x03];
    u8 unk_13;
} SysConfig;

extern Process *D_801711D4;
extern SysConfig D_801C0068;

void func_80033284(void);
void func_800334A4(void);
void func_800337DC(void);
void func_80034508(void);
void func_80036304(void);
void func_80037AAC(void);
void func_80038704(void);
void func_8003936C(void);
void func_800396E4(void);
void func_800403D0(s32 arg0);
void func_80059000(s32 arg0);

s32 func_80033070(void) {
    switch (D_801711D4->state[1]) {
    case 0:
        D_801C0068.unk_06 = 1;
        switch (D_801711D4->state[2]) {
        case 0:
            D_801711D4->state[2]++;
            func_800396E4();
            func_800403D0(-1);
            D_801C0068.unk_13 = (D_801C0068.unk_13 + 1) % 4;
            break;
        case 1:
            D_801711D4->state[2] = 0;
            D_801711D4->unk_5A = 0xF0;
            D_801711D4->state[1]++;
            func_80059000(1);
            break;
        }
        break;
    case 1:
        D_801C0068.unk_06 = 1;
        func_80033284();
        break;
    case 2:
        if (D_801C0068.region == 1) {
            D_801C0068.unk_06 = 1;
            func_800334A4();
        } else {
            D_801711D4->state[1]++;
        }
        break;
    case 3:
        func_800337DC();
        break;
    case 4:
        D_801C0068.unk_06 = 1;
        switch (D_801C0068.unk_13) {
        case 0:
            func_80038704();
            break;
        case 1:
            func_80034508();
            break;
        case 2:
            func_80037AAC();
            break;
        case 3:
            func_80036304();
            break;
        }
        break;
    case 5:
        D_801C0068.unk_06 = 1;
        func_8003936C();
        break;
    case 6:
        D_801711D4->state[1] = 0;
        break;
    }
}
