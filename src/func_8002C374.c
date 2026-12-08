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
    s16 unk_58;
    s16 unk_5A;
    s16 unk_5C;
    s16 unk_5E;
} Process;

extern Process *D_801711D4;
extern u16 D_801C2120[2];
extern u16 D_801C2128[2];

extern char D_8006E718[];
extern char D_8006E774[];
extern char D_8006E78C[];
extern char D_8006E7A0[];
extern char D_8006E7B4[];
extern char D_8006E7C8[];
extern char D_8006E7DC[];
extern char D_8006E7F0[];
extern char D_8006E804[];
extern s16 D_800725B4[];
extern u8 D_80079DB8[];
extern u8 D_8007A820[];
extern u8 D_8007B844[];

void func_8003EDF4(s32 id);
void func_8003EEF4(s32 arg0, void *arg1, void *arg2, void *arg3);
void func_8004AD28(s32 x, s32 y, char *str, s32 color);

void func_8002C374(void) {
    s32 i;

    func_8004AD28(0xA0, 0x18, D_8006E774, 0);
    func_8004AD28(0xA0, 0xD8, D_8006E718, 0);
    func_8004AD28(0xA8, 0x64, D_8006E78C, 0);
    func_8004AD28(0xA8, 0x6E, D_8006E7A0, 0);
    func_8004AD28(0xA8, 0x78, D_8006E7B4, 0);
    func_8004AD28(0xA8, 0x82, D_8006E7C8, 0);
    func_8004AD28(0xA8, 0x8C, D_8006E7DC, 0);
    func_8004AD28(0xA8, 0x96, D_8006E7F0, 0);
    switch (D_801711D4->state[1]) {
    case 0:
        D_801711D4->state[1]++;
        D_801711D4->unk_58 = 0;
        D_801711D4->unk_5A = 0;
        func_8003EEF4(0, D_8007A820, D_8007B844, D_80079DB8);
    case 1:
        if ((D_801C2120[0] & 0x1000) && !(D_801C2128[0] & 0xE000)) {
            D_801711D4->unk_58++;
            if (D_801711D4->unk_58 >= 9) {
                D_801711D4->unk_58 = 0;
            }
        }
        if ((D_801C2120[0] & 0x4000) && !(D_801C2128[0] & 0xB000)) {
            D_801711D4->unk_58--;
            if (D_801711D4->unk_58 < 0) {
                D_801711D4->unk_58 = 8;
            }
        }
        if ((D_801C2120[0] & 0x2000) && !(D_801C2128[0] & 0xD000)) {
            D_801711D4->unk_58 += 10;
            if (D_801711D4->unk_58 >= 9) {
                D_801711D4->unk_58 = 8;
            }
        }
        if ((D_801C2120[0] & 0x8000) && !(D_801C2128[0] & 0x7000)) {
            D_801711D4->unk_58 -= 10;
            if (D_801711D4->unk_58 < 0) {
                D_801711D4->unk_58 = 0;
            }
        }
        if (D_801C2120[0] & 0x80) {
            func_8003EDF4(D_800725B4[D_801711D4->unk_58]);
        }
        if (D_801C2120[0] & 0x10) {
            func_8003EDF4(0);
        }
        sprintf((char *)0x1F800000, D_8006E804, D_801711D4->unk_58);
        func_8004AD28(0xA8, 0x40, (char *)0x1F800000, 0);
        break;
    }
    if ((D_801C2128[0] & 0x880) == 0x880) {
        D_801711D4->state[0]--;
        for (i = 1; i < 7; i++) {
            D_801711D4->state[i] = 0;
        }
        func_8003EDF4(0);
    }
}
