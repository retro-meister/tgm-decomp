#include "game.h"

extern s32 D_80073E7C;

void func_800396E4(void);
s32 func_80039728(u8 type, u8 arg, s16 timer);
void func_8003EDF4(s16 arg0);
s32 func_8004F8AC(void);
void func_8004FAE8(void);
void func_8004FA5C(s32 i);
void func_8004FB54(s32 i);

void func_80033284(void) {
    switch (D_801711D4->state[2]) {
    case 0:
        D_80073E7C = 0;
        func_8004F8AC();
        func_8004FAE8();
        D_801711D4->state[2]++;
        break;
    case 1:
        D_801711D4->state[2]++;
        if (D_80073E7C == 2) {
            D_801711D4->unk_5C = 300;
        } else {
            D_801711D4->unk_5C = 240;
        }
        D_801711D4->unk_5E = 0;
        func_800396E4();
        func_80039728(1, 0, 60);
        func_80059000(1);
        break;
    case 2:
        if (D_80073E7C == 2 && D_801711D4->unk_5C == 270) {
            func_8003EDF4(0x409);
        }
        if (--D_801711D4->unk_5C == 0) {
            D_801711D4->unk_5C = 60;
            D_801711D4->state[2]++;
            func_800396E4();
            func_80039728(0, 0, 60);
        }
        if (D_80073E7C < 2) {
            func_8004FA5C(D_80073E7C);
        } else {
            func_8004FB54(D_80073E7C);
        }
        break;
    case 3:
        if (--D_801711D4->unk_5C != 0) {
            if (D_80073E7C < 2) {
                func_8004FA5C(D_80073E7C);
            } else {
                func_8004FB54(D_80073E7C);
            }
        } else {
            D_80073E7C++;
            if (D_80073E7C < 3) {
                D_801711D4->state[2] = 1;
            } else {
                D_801711D4->state[2] = 0;
                D_801711D4->unk_5E = 0;
                D_801711D4->unk_5C = 0;
                D_801711D4->state[1]++;
                func_800396E4();
            }
            func_80059000(0);
        }
        break;
    }
}
