#include "game.h"

typedef struct {
    u8 unk_00;
    u8 unk_01;
    u8 unk_02;
} GameScene;

extern GameScene D_80172300;
extern u8 D_80170370[];
extern u8 D_801C006E;
extern s32 D_801C0070;

void func_800155B4(void);
void func_8003A8B0(void *arg0);
void func_8001AF84(void);
void func_8004FEA0(void);
void func_8003EDF4(s16 arg0);
s32 func_800403D0(s32 n);
void func_80051578(void);
void func_8004F724(s32 arg0);
void func_8004F808(void (*fn)(void));
void func_800325D0(void);

void func_8001B1B4(void) {
    PlayerState *p1 = &D_80176938[0];
    PlayerState *p2 = &D_80176938[1];
    u8 state = D_80172300.unk_02;

    switch (state) {
    case 0:
        func_800107CC(p1);
        func_800107CC(p2);
        func_8004FEA0();
        func_800155B4();
        func_8003A8B0(D_80170370);
        func_8001AF84();
        if (!((D_801859A0 & 2) && (D_801C2128[0] & 0x40)) && !(D_801C1208 & 3)) {
            if ((p1->flags & 0x120001) == 1) {
                p1->unk_54++;
            }
            if ((p2->flags & 0x120001) == 1) {
                D_80176938[1].unk_54++;
            }
        }
        if ((p1->flags & 4) || (p2->flags & 4)) {
            D_80172300.unk_01 = 2;
            D_80172300.unk_02 = 0;
            D_801C005C |= 1;
            func_8003EDF4(0);
            func_8003EDF4(0x411);
        }
        if (!(D_801C1208 & 0x600)) {
            D_80172300.unk_02++;
            func_80059000(0);
            D_801C006E = 1;
            func_8003EDF4(0);
        }
        break;
    case 1:
        D_80172300.unk_02 = 0;
        func_800403D0(-1);
        func_80051578();
        D_801711D4->state[0] = 0;
        D_801C0070 = state;
        func_8004F724(1);
        func_8004F808(func_800325D0);
        break;
    }
}
