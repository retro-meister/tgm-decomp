#include "game.h"

extern char D_8006E718[];
extern char D_8006E818[];
extern char D_8006E830[];
extern char D_8006E854[];
extern char D_8006E878[];
extern char D_8006E894[];
extern char D_8006E8B0[];
extern u32 D_801711D8;
extern u32 D_80179778;
extern u32 D_801C0150;
extern u32 D_801C42A8;

void func_8004AD28(s32 x, s32 y, char *str, s32 color);

void func_8002C6F8(void) {
    u16 *sp = (u16 *)0x1F800000;
    s32 i;

    func_8004AD28(0xA8, 0x18, D_8006E818, 0);
    func_8004AD28(0xA0, 0xD8, D_8006E718, 0);
    if (D_801711D8 != 0) {
        sp[0] = D_801C42A8 / D_801711D8;
    } else {
        sp[0] = 0;
    }
    sp[2] = sp[0] / 3600;
    sp[1] = (sp[0] - sp[2] * 3600) / 60;
    sp[0] = sp[0] - sp[2] * 3600 - sp[1] * 60;
    sprintf((char *)0x1F800000, D_8006E830, sp[2], sp[1], sp[0]);
    func_8004AD28(0x98, 0x30, (char *)0x1F800000, 0);
    if (D_801C0150 != 0) {
        sp[0] = D_80179778 / D_801C0150;
    } else {
        sp[0] = 0;
    }
    sp[2] = sp[0] / 3600;
    sp[1] = (sp[0] - sp[2] * 3600) / 60;
    sp[0] = sp[0] - sp[2] * 3600 - sp[1] * 60;
    sprintf((char *)0x1F800000, D_8006E854, sp[2], sp[1], sp[0]);
    func_8004AD28(0x98, 0x40, (char *)0x1F800000, 0);
    sprintf((char *)0x1F800000, D_8006E878, D_80172378.unk_10);
    func_8004AD28(0x98, 0x50, (char *)0x1F800000, 0);
    sprintf((char *)0x1F800000, D_8006E894, D_80172378.unk_14);
    func_8004AD28(0x98, 0x60, (char *)0x1F800000, 0);
    if (D_801C0068.region != 4 && D_801C0068.region != 5) {
        sprintf((char *)0x1F800000, D_8006E8B0, D_80172378.unk_18);
        func_8004AD28(0x98, 0x70, (char *)0x1F800000, 0);
    }
    if ((D_801C2128[0] & 0x880) == 0x880) {
        D_801711D4->state[0]--;
        for (i = 1; i < 7; i++) {
            D_801711D4->state[i] = 0;
        }
    }
}
