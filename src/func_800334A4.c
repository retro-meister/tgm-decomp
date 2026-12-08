#include "common.h"

typedef struct {
    u8 pad_00[0x48];
    u16 state[8];
    u16 unk_58;
    u16 unk_5A;
    s16 unk_5C;
    s16 unk_5E;
} Process;

extern Process *D_801711D4;

void func_80059000(s32 arg0);
void func_800396E4(void);
s32 func_80039728(u8 type, u8 arg, s16 timer);
void func_80033630(void);
void func_800406E0(void);

void func_800334A4(void) {
    switch (D_801711D4->state[2]) {
    case 0:
        func_80033630();
        D_801711D4->unk_5C = 180;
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
        func_800406E0();
        break;
    case 2:
        if (--D_801711D4->unk_5C == 0) {
            D_801711D4->unk_5C = 60;
            D_801711D4->state[2]++;
            func_800396E4();
            func_80039728(0, 0, 60);
        }
        func_800406E0();
        break;
    case 3:
        if (--D_801711D4->unk_5C != 0) {
            func_800406E0();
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
