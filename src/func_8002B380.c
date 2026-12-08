#include "game.h"

extern u16 D_801C2128[2];
extern char D_8006E63C[];
extern char D_8006E650[];
extern char D_8006E66C[];
extern char D_8006E674[];
extern char D_8006E678[];
extern char D_8006E680[];
extern char D_8006E68C[];
extern char D_8006E698[];
extern char D_8006E6A4[];
extern char D_8006E6B0[];
extern char D_8006E6BC[];
extern char D_8006E6C8[];
extern char D_8006E6D4[];
extern char D_8006E6E0[];
extern char D_8006E6EC[];

void func_80059000(s32 arg0);
void func_8004AD28(s32 x, s32 y, char *str, s32 color);

void func_8002B380(void) {
    s32 i;

    func_80059000(1);
    func_8004AD28(0xBC, 0x18, D_8006E63C, 0);
    func_8004AD28(0x94, 0xE0, D_8006E650, 6);
    sprintf((char *)0x1F800000, D_8006E66C);
    func_8004AD28(0x78, 0x28, (char *)0x1F800000, 6);
    sprintf((char *)0x1F800000, D_8006E674, (D_801C2128[0] >> 12) & 1);
    func_8004AD28(0x78, 0x30, (char *)0x1F800000, 0);
    sprintf((char *)0x1F800000, D_8006E674, (D_801C2128[0] >> 14) & 1);
    func_8004AD28(0x78, 0x40, (char *)0x1F800000, 0);
    sprintf((char *)0x1F800000, D_8006E674, (D_801C2128[0] >> 13) & 1);
    func_8004AD28(0x80, 0x38, (char *)0x1F800000, 0);
    sprintf((char *)0x1F800000, D_8006E674, D_801C2128[0] >> 15);
    func_8004AD28(0x70, 0x38, (char *)0x1F800000, 0);
    sprintf((char *)0x1F800000, D_8006E678);
    func_8004AD28(0x78, 0x58, (char *)0x1F800000, 6);
    sprintf((char *)0x1F800000, D_8006E680, (D_801C2128[0] >> 4) & 1);
    func_8004AD28(0x78, 0x60, (char *)0x1F800000, 0);
    sprintf((char *)0x1F800000, D_8006E68C, (D_801C2128[0] >> 6) & 1);
    func_8004AD28(0x78, 0x68, (char *)0x1F800000, 0);
    sprintf((char *)0x1F800000, D_8006E698, (D_801C2128[0] >> 5) & 1);
    func_8004AD28(0x78, 0x70, (char *)0x1F800000, 0);
    sprintf((char *)0x1F800000, D_8006E6A4, (D_801C2128[0] >> 7) & 1);
    func_8004AD28(0x78, 0x78, (char *)0x1F800000, 0);
    sprintf((char *)0x1F800000, D_8006E6B0, (D_801C2128[0] >> 3) & 1);
    func_8004AD28(0x78, 0x80, (char *)0x1F800000, 0);
    sprintf((char *)0x1F800000, D_8006E6BC, (D_801C2128[0] >> 1) & 1);
    func_8004AD28(0x78, 0x88, (char *)0x1F800000, 0);
    sprintf((char *)0x1F800000, D_8006E6C8, (D_801C2128[0] >> 2) & 1);
    func_8004AD28(0x78, 0x90, (char *)0x1F800000, 0);
    sprintf((char *)0x1F800000, D_8006E6D4, D_801C2128[0] & 1);
    func_8004AD28(0x78, 0x98, (char *)0x1F800000, 0);
    sprintf((char *)0x1F800000, D_8006E6E0, (D_801C2128[0] >> 8) & 1);
    func_8004AD28(0x78, 0xA0, (char *)0x1F800000, 0);
    sprintf((char *)0x1F800000, D_8006E6EC, (D_801C2128[0] >> 11) & 1);
    func_8004AD28(0x78, 0xA8, (char *)0x1F800000, 0);
    sprintf((char *)0x1F800000, D_8006E66C);
    func_8004AD28(0xC8, 0x28, (char *)0x1F800000, 6);
    sprintf((char *)0x1F800000, D_8006E680, (D_801C2128[1] >> 12) & 1);
    func_8004AD28(0xC8, 0x30, (char *)0x1F800000, 0);
    sprintf((char *)0x1F800000, D_8006E68C, (D_801C2128[1] >> 14) & 1);
    func_8004AD28(0xC8, 0x38, (char *)0x1F800000, 0);
    sprintf((char *)0x1F800000, D_8006E698, (D_801C2128[1] >> 13) & 1);
    func_8004AD28(0xC8, 0x40, (char *)0x1F800000, 0);
    sprintf((char *)0x1F800000, D_8006E6A4, D_801C2128[1] >> 15);
    func_8004AD28(0xC8, 0x48, (char *)0x1F800000, 0);
    sprintf((char *)0x1F800000, D_8006E678);
    func_8004AD28(0xC8, 0x58, (char *)0x1F800000, 6);
    sprintf((char *)0x1F800000, D_8006E680, (D_801C2128[1] >> 4) & 1);
    func_8004AD28(0xC8, 0x60, (char *)0x1F800000, 0);
    sprintf((char *)0x1F800000, D_8006E68C, (D_801C2128[1] >> 6) & 1);
    func_8004AD28(0xC8, 0x68, (char *)0x1F800000, 0);
    sprintf((char *)0x1F800000, D_8006E698, (D_801C2128[1] >> 5) & 1);
    func_8004AD28(0xC8, 0x70, (char *)0x1F800000, 0);
    sprintf((char *)0x1F800000, D_8006E6A4, (D_801C2128[1] >> 7) & 1);
    func_8004AD28(0xC8, 0x78, (char *)0x1F800000, 0);
    sprintf((char *)0x1F800000, D_8006E6B0, (D_801C2128[1] >> 3) & 1);
    func_8004AD28(0xC8, 0x80, (char *)0x1F800000, 0);
    sprintf((char *)0x1F800000, D_8006E6BC, (D_801C2128[1] >> 1) & 1);
    func_8004AD28(0xC8, 0x88, (char *)0x1F800000, 0);
    sprintf((char *)0x1F800000, D_8006E6C8, (D_801C2128[1] >> 2) & 1);
    func_8004AD28(0xC8, 0x90, (char *)0x1F800000, 0);
    sprintf((char *)0x1F800000, D_8006E6D4, D_801C2128[1] & 1);
    func_8004AD28(0xC8, 0x98, (char *)0x1F800000, 0);
    sprintf((char *)0x1F800000, D_8006E6E0, (D_801C2128[1] >> 8) & 1);
    func_8004AD28(0xC8, 0xA0, (char *)0x1F800000, 0);
    sprintf((char *)0x1F800000, D_8006E6EC, (D_801C2128[1] >> 11) & 1);
    func_8004AD28(0xC8, 0xA8, (char *)0x1F800000, 0);

    if ((D_801C2128[0] & 0x900) == 0x900 || (D_801C2128[1] & 0x900) == 0x900) {
        D_801711D4->state[0]--;
        for (i = 1; i < 7; i++) {
            D_801711D4->state[i] = 0;
        }
    }
}
