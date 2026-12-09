#include "game.h"

extern char D_8006EE28[];
extern char D_8006EE3C[];
extern char D_8006EE54[];
extern char D_8006EE5C[];
extern char D_8006EE74[];
extern char D_8006EE88[];

s32 func_8006DA14(void *buf, s32 size, s32 addr);
void func_8004AD28(s32 x, s32 y, char *str, s32 color);
void func_80044630(s32 arg0);
void func_80045088(void);

void func_8002EC34(void) {
    u32 i;
    char *buf = (char *)0x1F800100;

    D_801C0068.unk_12 = 1;
    if (((u16)D_801C1204 ^ D_801711D4->unk_5A) & 0x600) {
        func_80044630(-1);
        func_80045088();
    }
    D_801859F0 = D_801711D4->unk_58;
    D_801C1204 = D_801711D4->unk_5A;
    strcpy((char *)0x1F800100, (char *)0x1FBFFFF8);

    i = 0;
    while (func_8006DA14(buf, 4, 0) != 4) {
        if (++i >= 3) {
            sprintf((char *)0x1F800000, D_8006EE28);
            func_8004AD28(0xB8, 0xA0, (char *)0x1F800000, 2);
            return;
        }
    }
    i = 0;
    while (func_8006DA14(buf, 4, 4) != 4) {
        if (++i >= 3) {
            sprintf((char *)0x1F800000, D_8006EE28);
            func_8004AD28(0xB8, 0xA0, (char *)0x1F800000, 2);
            return;
        }
    }
    i = 0;
    while (func_8006DA14(&D_801859F0, 2, 8) != 2) {
        if (++i >= 3) {
            sprintf((char *)0x1F800000, D_8006EE3C);
            func_8004AD28(0xB8, 0xA0, (char *)0x1F800000, 2);
            memcpy(buf, D_8006EE54, 5);
            func_8006DA14(buf, 4, 0);
            return;
        }
    }
    i = 0;
    while (func_8006DA14(&D_801859F0, 2, 10) != 2) {
        if (++i >= 3) {
            sprintf((char *)0x1F800000, D_8006EE5C);
            func_8004AD28(0xB8, 0xA0, (char *)0x1F800000, 2);
            memcpy(buf, D_8006EE54, 5);
            func_8006DA14(buf, 4, 0);
            return;
        }
    }
    i = 0;
    while (func_8006DA14(&D_801C1204, 2, 12) != 2) {
        if (++i >= 3) {
            sprintf((char *)0x1F800000, D_8006EE74);
            func_8004AD28(0xB8, 0xA0, (char *)0x1F800000, 2);
            memcpy(buf, D_8006EE54, 5);
            func_8006DA14(buf, 4, 0);
            return;
        }
    }
    i = 0;
    while (func_8006DA14(&D_801C1204, 2, 14) != 2) {
        if (++i >= 3) {
            sprintf((char *)0x1F800000, D_8006EE88);
            func_8004AD28(0xB8, 0xA0, (char *)0x1F800000, 2);
            memcpy(buf, D_8006EE54, 5);
            func_8006DA14(buf, 4, 0);
            return;
        }
    }
    D_801711D4->state[2] = 3;
    D_801711D4->state[3] = 0;
    D_801C0068.unk_12 = 0;
}
