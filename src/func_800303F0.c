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

extern Process *D_801711D4;
extern u16 D_801C2128[2];

s32 func_8003F4F4(void *dst, char *name);
void func_80059000(s32 arg0);
void func_8006289C(s32 arg0);

typedef struct {
    char name[0x18];
    u32 offset;
    s32 size;
} RomEntry;

extern u32 D_8012B550;
extern u32 D_8012B554;
extern u32 D_8012B558;
extern u32 D_8012B55C;
extern RomEntry *D_8012B560;
extern u16 D_8012B564;
extern u16 D_8012B566;
extern char *g_rom_file_table[];

extern char D_8006F00C[];
extern char D_8006F024[];
extern char D_8006F03C[];
extern char D_8006F04C[];
extern char D_8006F058[];
extern char D_8006F060[];
extern char D_8006F06C[];
extern char D_8006F080[];
extern char D_8006F08C[];
extern char D_8006F09C[];
extern char D_8006F0B0[];
extern char D_8006F0C4[];
extern char D_8006F0D4[];
extern char D_8006F0E8[];
extern char D_8006F0EC[];
extern char D_8006F100[];
extern char D_8006F11C[];
extern char D_8006F138[];
extern char D_8006F144[];
extern char D_8006F154[];
extern char D_8006F15C[];
extern char D_8006F168[];
extern char D_8006F178[];
extern char D_8006F184[];
extern char D_8006F194[];
extern char D_8006F1A0[];
extern char D_8006F1C4[];

void func_8004AD28(s32 x, s32 y, char *str, s32 color);
s32 func_8006D70C(s32 arg0, s32 arg1);
s32 func_8006D7B0(s32 arg0);
s32 func_80054074(u8 arg0);
s32 func_80054228(u32 dst, u32 src, u32 size);
s16 func_8003FD9C(s32 arg0, s16 arg1);
s32 func_8003FE08(s32 arg0);
void func_800396E4(void);

void func_800303F0(void) {
    u32 i;
    u32 j;
    s32 addr;

    func_8004AD28(0xB8, 0x18, D_8006F00C, 0);
    func_8004AD28(0xA0, 0xD8, D_8006F024, 0);
    switch (D_801711D4->state[1]) {
    case 0:
        D_8012B564 = 0;
        D_8012B566 = 0;
        D_8012B55C = 0x1F000000;
        D_801711D4->state[2] = 0;
        D_801711D4->state[1]++;
        func_80059000(1);
        for (i = 0x804F8000; i < 0x80500000; i += 4) {
            *(u32 *)i = 0;
        }
        func_8006289C(0);
        if (func_8006D70C(0, (func_8006D7B0(0) & ~0xF0) | 0x20) == -1) {
            D_801711D4->state[1] = 0x5A;
        }
        func_8006289C(0);
        if (func_8006D70C(2, (func_8006D7B0(2) & ~0x2FF) | 0x267) == -1) {
            D_801711D4->state[1] = 0x5A;
        }
        func_8006289C(0);
        if (func_8006D70C(3, (func_8006D7B0(3) & ~0x2FF) | 0x267) == -1) {
            D_801711D4->state[1] = 0x5A;
        }
        if (D_801C2128[0] & 0x10) {
            D_801711D4->state[1] = 0x64;
        }
        if (D_801C2128[0] & 0x40) {
            D_801711D4->state[1] = 0x65;
        }
        break;
    case 1:
        switch (D_801711D4->state[2]) {
        case 0:
        case 1:
            D_801711D4->state[2]++;
            break;
        case 2:
            if (func_80054074(D_8012B564) == 0) {
                D_801711D4->state[1] = 0x5B;
                return;
            }
            if (D_8012B564 == 0) {
                D_8012B564++;
            } else {
                D_801711D4->state[1]++;
            }
            D_801711D4->state[2] = 0;
            break;
        }
        break;
    case 2:
        D_8012B550 = func_8003F4F4((void *)0x80800000, D_8006F03C);
        if (D_8012B550 != -1) {
            D_801711D4->state[1]++;
        }
        break;
    case 3:
        switch (D_801711D4->state[2]) {
        case 0:
            D_801711D4->state[2]++;
            break;
        case 1:
            D_8012B550 = (D_8012B550 + 8) & ~3;
            if (func_80054228(D_8012B55C, 0x80800000, D_8012B550)) {
                D_8012B55C += D_8012B550 / 2 * 2;
                D_801711D4->state[1]++;
            } else {
                D_801711D4->state[1] = 0x5C;
            }
            D_801711D4->state[2] = 0;
            break;
        }
        break;
    case 4:
        D_8012B554 = func_8003F4F4((void *)0x80800000, D_8006F04C);
        if (D_8012B554 != -1) {
            D_801711D4->state[1]++;
        }
        break;
    case 5:
        switch (D_801711D4->state[2]) {
        case 0:
            D_801711D4->state[2] = 1;
            D_8012B560 = (RomEntry *)0x804F8000;
            break;
        case 1:
            strcpy(D_8012B560->name, g_rom_file_table[D_8012B566]);
            D_8012B560->offset = D_8012B55C;
            D_8012B554 = (D_8012B554 + 8) & ~3;
            D_8012B560->size = D_8012B554;
            if (func_80054228(D_8012B55C, 0x80800000, D_8012B554)) {
                D_8012B566++;
                D_8012B560++;
                D_801711D4->state[1]++;
                D_8012B55C += D_8012B554 / 2 * 2;
            } else {
                D_801711D4->state[1] = 0x5D;
            }
            D_801711D4->state[2] = 0;
            func_80054228(0x1F100000, 0x80800000, D_8012B554);
            break;
        }
        break;
    case 6:
        switch (D_801711D4->state[2]) {
        case 0:
            D_8012B55C = 0x1F400000;
            D_801711D4->state[2]++;
            break;
        case 1:
            strcpy(D_8012B560->name, g_rom_file_table[D_8012B566]);
            D_8012B560->offset = D_8012B55C;
            if (strcmp(g_rom_file_table[D_8012B566], D_8006F058) == 0) {
                D_801711D4->state[2] = 0;
                D_801711D4->state[1]++;
            } else {
                D_8012B558 = func_8003F4F4((void *)0x801C9000, g_rom_file_table[D_8012B566]);
                if (D_8012B558 != -1) {
                    D_801711D4->state[2]++;
                }
            }
            break;
        case 2:
            D_8012B558 = (D_8012B558 + 8) & ~3;
            D_801711D4->state[2]++;
            D_8012B560->size = D_8012B558;
            break;
        case 3:
            if (func_80054228(D_8012B55C, 0x801C9000, D_8012B558)) {
                D_801711D4->state[2] = 4;
                D_801711D4->unk_58 = 1;
                D_8012B566++;
                D_8012B560++;
                D_8012B55C += D_8012B558 / 2 * 2;
            } else {
                D_801711D4->state[1] = 0x5E;
                D_801711D4->state[2] = 0;
            }
            break;
        case 4:
            if (--D_801711D4->unk_58 == 0) {
                D_801711D4->state[2] = 1;
            }
            break;
        }
        break;
    case 7:
        switch (D_801711D4->state[2]) {
        case 0:
        case 1:
            D_801711D4->state[2]++;
            break;
        case 2:
            if (func_80054228(0x1F3F8000, 0x804F8000, 0x8000)) {
                D_801711D4->state[1]++;
            } else {
                D_801711D4->state[1] = 0x5F;
            }
            D_801711D4->state[2] = 0;
            break;
        }
        break;
    case 8:
        sprintf((char *)0x1F800000, D_8006F060);
        func_8004AD28(0xC8, 0x98, (char *)0x1F800000, 0);
        break;
    case 0x5A:
        sprintf((char *)0x1F800000, D_8006F06C);
        func_8004AD28(0xC8, 0x98, (char *)0x1F800000, 0);
        break;
    case 0x5B:
        sprintf((char *)0x1F800000, D_8006F080);
        func_8004AD28(0xC8, 0x98, (char *)0x1F800000, 0);
        break;
    case 0x5C:
        sprintf((char *)0x1F800000, D_8006F08C);
        func_8004AD28(0xC8, 0x98, (char *)0x1F800000, 0);
        break;
    case 0x5D:
        sprintf((char *)0x1F800000, D_8006F09C);
        func_8004AD28(0xC8, 0x98, (char *)0x1F800000, 0);
        break;
    case 0x5E:
        sprintf((char *)0x1F800000, D_8006F0B0);
        func_8004AD28(0xC8, 0x98, (char *)0x1F800000, 0);
        break;
    case 0x5F:
        sprintf((char *)0x1F800000, D_8006F0C4);
        func_8004AD28(0xC8, 0x98, (char *)0x1F800000, 0);
        break;
    case 0x64:
        sprintf((char *)0x1F800000, D_8006F0D4);
        func_8004AD28(0xA0, 0x98, (char *)0x1F800000, 0);
        switch (D_801711D4->state[2]) {
        case 0:
        case 1:
            D_801711D4->state[2]++;
            break;
        case 2:
            addr = 0x1F000000;
            for (i = 0; i < 8; i++) {
                func_8003FD9C(addr, i);
                addr += 0x80000;
            }
            for (j = 0; j < 1; j++) {
                *(u16 *)0x1FB00000 = j;
                addr = 0x1F400000;
                for (i = 0; i < 8; i++) {
                    func_8003FD9C(addr, i + 8 + j * 8);
                    addr += 0x80000;
                }
            }
            D_801711D4->state[2]++;
            break;
        default:
            sprintf((char *)0x1F800000, D_8006F0E8);
            func_8004AD28(0xC8, 0xB0, (char *)0x1F800000, 0);
            break;
        }
        break;
    case 0x65:
        sprintf((char *)0x1F800000, D_8006F0EC);
        func_8004AD28(0xA0, 0x50, (char *)0x1F800000, 0);
        switch (D_801711D4->state[2]) {
        case 0:
        case 1:
            D_801711D4->state[2]++;
            break;
        case 2:
            sprintf((char *)0x1F800000, D_8006F100, *(u8 *)0x1FBFFFFF);
            sprintf((char *)0x1F800080, D_8006F11C, *(u8 *)0x1FBFFFFF);
            func_8003FE08(0x1FB80000);
            D_801711D4->state[2]++;
            break;
        default:
            sprintf((char *)0x1F800000, D_8006F0E8);
            func_8004AD28(0xC8, 0xB0, (char *)0x1F800000, 0);
            break;
        }
        break;
    }
    switch (D_801711D4->state[1]) {
    case 8:
        sprintf((char *)0x1F800000, D_8006F138);
        func_8004AD28(0xC8, 0xA0, (char *)0x1F800000, 0);
    case 7:
    case 0x5F:
        sprintf((char *)0x1F800000, D_8006F144);
        func_8004AD28(0xC8, 0x80, (char *)0x1F800000, 0);
    case 6:
    case 0x5E:
        sprintf((char *)0x1F800000, D_8006F154, g_rom_file_table[D_8012B566], D_8012B558);
        func_8004AD28(0xC8, 0x78, (char *)0x1F800000, 0);
    case 5:
    case 0x5D:
        sprintf((char *)0x1F800000, D_8006F15C);
        func_8004AD28(0xC8, 0x70, (char *)0x1F800000, 0);
    case 4:
        sprintf((char *)0x1F800000, D_8006F168, D_8012B554);
        func_8004AD28(0xC8, 0x68, (char *)0x1F800000, 0);
    case 3:
    case 0x5C:
        sprintf((char *)0x1F800000, D_8006F178);
        func_8004AD28(0xC8, 0x60, (char *)0x1F800000, 0);
    case 2:
        sprintf((char *)0x1F800000, D_8006F184, D_8012B550);
        func_8004AD28(0xC8, 0x58, (char *)0x1F800000, 0);
    case 1:
    case 0x5B:
        sprintf((char *)0x1F800000, D_8006F194, D_8012B564);
        func_8004AD28(0xC8, 0x50, (char *)0x1F800000, 0);
    case 0:
    case 0x5A:
        sprintf((char *)0x1F800000, D_8006F1A0);
        func_8004AD28(0x78, 0x28, (char *)0x1F800000, 0);
        sprintf((char *)0x1F800000, D_8006F1C4, D_8012B55C);
        func_8004AD28(0xC8, 0xB8, (char *)0x1F800000, 0);
    }
    if ((D_801C2128[0] & 0x880) == 0x880) {
        D_801711D4->state[0]--;
        for (i = 1; i < 7; i++) {
            D_801711D4->state[i] = 0;
        }
        func_800396E4();
    }
}
