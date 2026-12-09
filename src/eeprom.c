#include "game.h"

void func_8004AD28(s32 x, s32 y, char *str, s32 arg3);
s32 ZnEepromWrite(void *buf, s32 size, s32 addr);
void func_80044630(s32 arg0);
void func_80045088(void);
extern s32 D_801711D8;
extern s32 D_801C42A8;
extern s32 D_801C0150;
extern s32 D_80179778;

void func_8002EBA4(void) {
    sprintf((char *)HW_PTR(0x1F800300), "%06d", D_80172378.unk_10);
    func_8004AD28(8, 0xD8, (char *)HW_PTR(0x1F800300), 0);
    sprintf((char *)HW_PTR(0x1F800300), "%06d", D_80172378.unk_14);
    func_8004AD28(8, 0xE4, (char *)HW_PTR(0x1F800300), 0);
}

void func_8002EC34(void) {
    u32 i;
    char *buf = (char *)HW_PTR(0x1F800100);

    D_801C0068.unk_12 = 1;
    if (((u16)D_801C1204 ^ (u16)D_801711D4->work[1]) & 0x600) {
        func_80044630(-1);
        func_80045088();
    }
    D_801859F0 = D_801711D4->work[0];
    D_801C1204 = D_801711D4->work[1];
    strcpy((char *)HW_PTR(0x1F800100), (char *)HW_PTR(0x1FBFFFF8));

    i = 0;
    while (ZnEepromWrite(buf, 4, 0) != 4) {
        if (++i >= 3) {
            sprintf((char *)HW_PTR(0x1F800000), "NG:Write Code Data");
            func_8004AD28(0xB8, 0xA0, (char *)HW_PTR(0x1F800000), 2);
            return;
        }
    }
    i = 0;
    while (ZnEepromWrite(buf, 4, 4) != 4) {
        if (++i >= 3) {
            sprintf((char *)HW_PTR(0x1F800000), "NG:Write Code Data");
            func_8004AD28(0xB8, 0xA0, (char *)HW_PTR(0x1F800000), 2);
            return;
        }
    }
    i = 0;
    while (ZnEepromWrite(&D_801859F0, 2, 8) != 2) {
        if (++i >= 3) {
            sprintf((char *)HW_PTR(0x1F800000), "NG:Write System DataA");
            func_8004AD28(0xB8, 0xA0, (char *)HW_PTR(0x1F800000), 2);
            memcpy(buf, "NGNG", 5);
            ZnEepromWrite(buf, 4, 0);
            return;
        }
    }
    i = 0;
    while (ZnEepromWrite(&D_801859F0, 2, 10) != 2) {
        if (++i >= 3) {
            sprintf((char *)HW_PTR(0x1F800000), "NG:Write System DataB");
            func_8004AD28(0xB8, 0xA0, (char *)HW_PTR(0x1F800000), 2);
            memcpy(buf, "NGNG", 5);
            ZnEepromWrite(buf, 4, 0);
            return;
        }
    }
    i = 0;
    while (ZnEepromWrite(&D_801C1204, 2, 12) != 2) {
        if (++i >= 3) {
            sprintf((char *)HW_PTR(0x1F800000), "NG:Write Game DataA");
            func_8004AD28(0xB8, 0xA0, (char *)HW_PTR(0x1F800000), 2);
            memcpy(buf, "NGNG", 5);
            ZnEepromWrite(buf, 4, 0);
            return;
        }
    }
    i = 0;
    while (ZnEepromWrite(&D_801C1204, 2, 14) != 2) {
        if (++i >= 3) {
            sprintf((char *)HW_PTR(0x1F800000), "NG:Write Game DataB");
            func_8004AD28(0xB8, 0xA0, (char *)HW_PTR(0x1F800000), 2);
            memcpy(buf, "NGNG", 5);
            ZnEepromWrite(buf, 4, 0);
            return;
        }
    }
    D_801711D4->state[2] = 3;
    D_801711D4->state[3] = 0;
    D_801C0068.unk_12 = 0;
}

void func_8002EEE4(void) {
    s32 i;

    func_8004AD28(0x68, 0x70, "NOW  SAVING  NEW  CONFIGURATION", 0);
    func_8004AD28(0x130, 0x80, "IN  EEPROM...", 0);
    if (++D_801711D4->state[3] > 0x40) {
        D_801711D4->state[0]--;
        for (i = 1; i < 7; i++) {
            D_801711D4->state[i] = 0;
        }
    }
}

void func_8002EF7C(void) {
    u32 i;

    D_801C0068.unk_12 = 1;
    for (i = 0; i < 3; i++) {
        if (ZnEepromWrite(&D_801711D8, 4, 0x40) == 4) {
            break;
        }
    }
    for (i = 0; i < 3; i++) {
        if (ZnEepromWrite(&D_801711D8, 4, 0x44) == 4) {
            break;
        }
    }
    for (i = 0; i < 3; i++) {
        if (ZnEepromWrite(&D_801C42A8, 4, 0x38) == 4) {
            break;
        }
    }
    for (i = 0; i < 3; i++) {
        if (ZnEepromWrite(&D_801C42A8, 4, 0x3C) == 4) {
            break;
        }
    }
}

void func_8002F078(void) {
    u32 i;

    D_801C0068.unk_12 = 1;
    for (i = 0; i < 3; i++) {
        if (ZnEepromWrite(&D_801C0150, 4, 0x50) == 4) {
            break;
        }
    }
    for (i = 0; i < 3; i++) {
        if (ZnEepromWrite(&D_801C0150, 4, 0x54) == 4) {
            break;
        }
    }
    for (i = 0; i < 3; i++) {
        if (ZnEepromWrite(&D_80179778, 4, 0x48) == 4) {
            break;
        }
    }
    for (i = 0; i < 3; i++) {
        if (ZnEepromWrite(&D_80179778, 4, 0x4C) == 4) {
            break;
        }
    }
}

void func_8002F174(void) {
}

void func_8002F17C(void) {
}
