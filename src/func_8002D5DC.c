#include "game.h"

typedef struct {
    s16 x;
    s16 y;
    char *str;
} MenuEntry;

extern char D_8006E9C4[];
extern char D_8006E9EC[];
extern char D_8006E9F4[];
extern char D_8006EA0C[];
extern char D_8006EA28[];
extern char D_8006EA3C[];
extern char D_8006EA50[];
extern MenuEntry D_80072630[];
extern s32 D_801711D8;
extern s32 D_80179778;
extern s32 D_801C0150;
extern s32 D_801C42A8;

void func_8002EF7C(void);
void func_80044630(s32);
void func_80045088(void);
void func_8004AD28(s32 x, s32 y, char *str, s32 color);

void func_8002D5DC(void) {
    s32 i;

    if (D_801C2120[0] & 0x1000) {
        D_801711D4->state[2]--;
        if (D_801711D4->state[2] == 0xFFFF) {
            D_801711D4->state[2] = 3;
        }
    }
    if (D_801C2120[0] & 0x4000) {
        D_801711D4->state[2]++;
        if (D_801711D4->state[2] >= 4) {
            D_801711D4->state[2] = 0;
        }
    }
    func_8004AD28(0x60, 0x18, D_8006E9C4, 0);
    {
        s32 val;
        if (D_801C0068.region == 1 || D_801C0068.region == 3) {
            val = 0xE9;
        } else {
            val = 0xE0;
        }
        if ((s16)D_801711D4->unk_58 != val || (s16)D_801711D4->unk_5A != 0) {
            func_8004AD28(0xE8, 0x58, D_8006E9EC, 2);
        } else if (D_801711D4->state[2] == 2) {
            func_8004AD28(0xE8, 0x58, D_8006E9EC, 1);
        } else {
            func_8004AD28(0xE8, 0x58, D_8006E9EC, 0);
        }
    }
    func_8004AD28(0xA8, 0xD8, D_8006E9F4, 0);
    switch (D_801711D4->state[2]) {
    case 2:
        func_8004AD28(0xA8, 0xE0, D_8006EA0C, 2);
        break;
    case 3:
        func_8004AD28(0xA8, 0xE0, D_8006EA28, 0);
        break;
    default:
        func_8004AD28(0xA8, 0xE0, D_8006EA3C, 0);
        break;
    }
    func_8004AD28(0xC0, D_801711D4->state[2] * 0x10 + 0x38, D_8006EA50, 1);
    for (i = 0; i < 4; i++) {
        if (D_801711D4->state[2] == i) {
            func_8004AD28(D_80072630[i].x, D_80072630[i].y, D_80072630[i].str, 1);
        } else {
            func_8004AD28(D_80072630[i].x, D_80072630[i].y, D_80072630[i].str, 0);
        }
    }
    switch (D_801711D4->state[2]) {
    case 2:
        if (D_801C2128[0] == 0x90) {
            s32 val;
            if (D_801C0068.region == 1 || D_801C0068.region == 3) {
                val = 0xE9;
            } else {
                val = 0xE0;
            }
            D_801711D4->unk_58 = val;
            D_801711D4->unk_5A = 0;
            func_80044630(-1);
            func_80045088();
        }
        if (D_801C2128[0] == 0x880 && (D_801C2128[1] & 0x800)) {
            s32 val;
            if (D_801C0068.region == 1 || D_801C0068.region == 3) {
                val = 0xE9;
            } else {
                val = 0xE0;
            }
            D_801711D8 = 0;
            D_801C0150 = 0;
            D_801C42A8 = 0;
            D_80179778 = 0;
            D_801711D4->unk_58 = val;
            D_801711D4->unk_5A = 0;
            func_8002EF7C();
            D_80172378.unk_18 = 0;
            D_80172378.unk_14 = 0;
            D_80172378.unk_10 = 0;
            func_80020B34();
            func_80044630(-1);
            func_80045088();
        }
        break;
    case 3:
        if (D_801C2120[0] & 0x80) {
            D_801711D4->state[1] = 2;
            D_801711D4->state[2] = 2;
        }
        break;
    default:
        if (D_801C2120[0] & 0x80) {
            D_801711D4->state[1] = 2;
            D_801711D4->state[3] = 0;
        }
        break;
    }
}
