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

typedef struct {
    s16 x;
    s16 y;
    char *str;
} MenuEntry;

extern Process *D_801711D4;
extern char D_8006EDA8[];
extern char D_8006EDF4[];
extern char D_8006EE10[];
extern char D_8006EE14[];
extern char D_8006EE18[];
extern s32 D_8007272C[];
extern u8 D_80072768[][4];
extern u8 D_8007276C[];
extern MenuEntry D_80072790[];
extern u8 D_800727D8;

void func_8002E7B0(void);
void func_8004AD28(s32 x, s32 y, char *str, s32 color);

void func_8002E3D0(void) {
    char (*results)[3] = (char (*)[3])0x1F800000;
    s32 i;
    s32 c;

    func_8004AD28(0xA8, 0x18, D_8006EDF4, 0);
    if (D_800727D8 != 0x69) {
        func_8002E7B0();
    }
    for (i = 0; i < 2; i++) {
        sprintf((char *)0x1F800100, D_8006EDA8, D_80072790[i].str);
        func_8004AD28(D_80072790[i].x, D_80072790[i].y, (char *)0x1F800100, 0);
    }
    switch (D_801711D4->state[1]) {
    case 0:
        D_801711D4->state[1]++;
        for (i = 0; i < 9; i++) {
            memcpy(results[i], D_8006EE10, 3);
        }
    case 1:
        for (i = 0; i < 4; i++) {
            c = *(u8 *)(0x1F000000 + D_8007272C[i]);
            if (D_8007276C[i] != c) {
                D_801711D4->state[2] = 0xFF;
                memcpy(results[0], D_8006EE14, 3);
                D_801711D4->state[1]++;
                return;
            }
        }
        D_801711D4->state[1]++;
        memcpy(results[0], D_8006EE18, 3);
        break;
    case 2:
        *(s16 *)0x1FB00000 = 0;
        for (i = 0; i < 4; i++) {
            c = *(u8 *)(0x1F400000 + D_8007272C[i]);
            if (D_80072768[D_801711D4->state[1]][i] != c) {
                D_801711D4->state[2] = 0xFF;
                memcpy(results[D_801711D4->state[1] - 1], D_8006EE14, 3);
                D_801711D4->state[1]++;
                return;
            }
        }
        memcpy(results[D_801711D4->state[1] - 1], D_8006EE18, 3);
        D_801711D4->state[1]++;
        break;
    case 3:
        if (D_801711D4->state[2] == 0) {
            D_801711D4->state[1] = 0x80;
            D_801711D4->unk_58 = 0x78;
        } else {
            D_801711D4->state[1] = 0xFF;
        }
        break;
    case 0x80:
        D_801711D4->unk_58--;
        if (D_801711D4->unk_58 == 0) {
            D_801711D4->state[0]--;
            for (i = 1; i < 7; i++) {
                D_801711D4->state[i] = 0;
            }
        }
        break;
    case 0xFF:
        break;
    }
    for (i = 0; i < 2; i++) {
        func_8004AD28(D_80072790[i].x + 0x40, D_80072790[i].y, results[i], 0);
    }
}
