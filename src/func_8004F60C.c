#include "common.h"

typedef struct {
    u16 unk_00;
    s16 unk_02;
    s32 unk_04;
    u32 unk_08;
    s32 unk_0C;
    s32 unk_10;
    u8 pad_14[0x34];
    u16 state[8];
    u16 unk_58;
    u16 unk_5A;
    u8 pad_5C[0x24];
} Process;

extern Process *D_801711D4;

s32 func_80055C9C(s32 func, u32 sp, s32 size);
void func_80055CBC(u32 arg0);
void func_80055CCC(void);
void func_80055CDC(void);

void func_8004F60C(void) {
    for (D_801711D4 = (Process *)0x801F2000; D_801711D4 < (Process *)0x801F2180; D_801711D4++) {
        switch (D_801711D4->unk_00) {
        case 3:
            func_80055CCC();
            D_801711D4->unk_04 = func_80055C9C(D_801711D4->unk_0C, D_801711D4->unk_08, D_801711D4->unk_10);
            func_80055CDC();
        case 2:
            D_801711D4->unk_00 = 4;
            func_80055CBC(D_801711D4->unk_04);
            break;
        }
    }
}
