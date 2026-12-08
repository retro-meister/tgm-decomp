#include "game.h"

void func_80044630(s32);
void func_80045294(void);
void func_800396E4(void);
s32 func_80039728(u8 type, u8 arg, s16 timer);
void func_800452C8(void);
void func_800406E0(void);
s32 func_800453F8(void);
void func_8004626C(void);

s32 func_8003936C(void) {
    switch (D_801711D4->state[2]) {
    case 0:
        func_80044630(1);
        func_80044630(2);
        func_80045294();
        D_801711D4->unk_5C = 60;
        D_801711D4->unk_5E = 0;
        D_801711D4->state[2]++;
        func_800396E4();
        func_80039728(1, 0, 60);
        func_80059000(1);
    case 1:
        if (--D_801711D4->unk_5C == 0) {
            D_801711D4->unk_5C = 60;
            D_801711D4->state[2]++;
            func_800396E4();
        }
        func_800452C8();
        func_800406E0();
        break;
    case 2:
        if (func_800453F8() == 0) {
            D_801711D4->unk_5C = 300;
            D_801711D4->state[2]++;
        }
        break;
    case 3:
        if (--D_801711D4->unk_5C == 0) {
            D_801711D4->unk_5C = 60;
            D_801711D4->state[2]++;
            func_800396E4();
            func_80039728(0, 0, 60);
        }
        func_8004626C();
        break;
    case 4:
        if (--D_801711D4->unk_5C != 0) {
            func_8004626C();
        } else {
            D_801711D4->state[2] = 0;
            D_801711D4->unk_5E = 0;
            D_801711D4->unk_5C = 0;
            D_801711D4->state[1]++;
            func_800396E4();
            func_80059000(0);
        }
        break;
    }
}
