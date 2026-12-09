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

Process *D_801711D4;
typedef struct {
    union {
        u32 raw;
        u16 p[2];
    } u;
    u32 pad;
} PadSlot;
extern PadSlot D_801C2128[4];

s32 func_8003F4F4(void *dst, char *name);
void func_80059000(s32 arg0);
void func_8006289C(s32 arg0);

typedef struct {
    char name[0x18];
    u32 offset;
    s32 size;
} RomEntry;

u32 D_8012B550;
u32 D_8012B554;
u32 D_8012B558;
u32 D_8012B55C;
RomEntry *D_8012B560;
u16 D_8012B564;
u16 D_8012B566;
extern char *g_rom_file_table[];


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

    func_8004AD28(0xB8, 0x18, "6. R O M  W R I T E R", 0);
    func_8004AD28(0xA0, 0xD8, "EXIT = 1P START & SHOT1", 0);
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
        if (D_801C2128[0].u.p[0] & 0x10) {
            D_801711D4->state[1] = 0x64;
        }
        if (D_801C2128[0].u.p[0] & 0x40) {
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
        D_8012B550 = func_8003F4F4((void *)0x80800000, "rom/start.bin");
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
        D_8012B554 = func_8003F4F4((void *)0x80800000, "MAIN.BIN");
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
            if (strcmp(g_rom_file_table[D_8012B566], "FILEEND") == 0) {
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
        sprintf((char *)0x1F800000, "WRITE OK");
        func_8004AD28(0xC8, 0x98, (char *)0x1F800000, 0);
        break;
    case 0x5A:
        sprintf((char *)0x1F800000, "INITIALIZE ERROR");
        func_8004AD28(0xC8, 0x98, (char *)0x1F800000, 0);
        break;
    case 0x5B:
        sprintf((char *)0x1F800000, "ERASE ERROR");
        func_8004AD28(0xC8, 0x98, (char *)0x1F800000, 0);
        break;
    case 0x5C:
        sprintf((char *)0x1F800000, "IPL WRITE ERROR");
        func_8004AD28(0xC8, 0x98, (char *)0x1F800000, 0);
        break;
    case 0x5D:
        sprintf((char *)0x1F800000, "MAIN WRITE ERROR");
        func_8004AD28(0xC8, 0x98, (char *)0x1F800000, 0);
        break;
    case 0x5E:
        sprintf((char *)0x1F800000, "DATA WRITE ERROR");
        func_8004AD28(0xC8, 0x98, (char *)0x1F800000, 0);
        break;
    case 0x5F:
        sprintf((char *)0x1F800000, "DIR WRITE ERROR");
        func_8004AD28(0xC8, 0x98, (char *)0x1F800000, 0);
        break;
    case 0x64:
        sprintf((char *)0x1F800000, "MAKE MAIN ROM FILE");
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
            sprintf((char *)0x1F800000, "END");
            func_8004AD28(0xC8, 0xB0, (char *)0x1F800000, 0);
            break;
        }
        break;
    case 0x65:
        sprintf((char *)0x1F800000, "MAKE DEBUG ROM FILE");
        func_8004AD28(0xA0, 0x50, (char *)0x1F800000, 0);
        switch (D_801711D4->state[2]) {
        case 0:
        case 1:
            D_801711D4->state[2]++;
            break;
        case 2:
            sprintf((char *)0x1F800000, "sim:ROMFILE/DEBUG%02X.ROM", *(u8 *)0x1FBFFFFF);
            sprintf((char *)0x1F800080, "sim:ROMFILE/DEBUG%02X.SUM", *(u8 *)0x1FBFFFFF);
            func_8003FE08(0x1FB80000);
            D_801711D4->state[2]++;
            break;
        default:
            sprintf((char *)0x1F800000, "END");
            func_8004AD28(0xC8, 0xB0, (char *)0x1F800000, 0);
            break;
        }
        break;
    }
    switch (D_801711D4->state[1]) {
    case 8:
        sprintf((char *)0x1F800000, "COMPLETE");
        func_8004AD28(0xC8, 0xA0, (char *)0x1F800000, 0);
    case 7:
    case 0x5F:
        sprintf((char *)0x1F800000, "DIR ENTRY WRITE");
        func_8004AD28(0xC8, 0x80, (char *)0x1F800000, 0);
    case 6:
    case 0x5E:
        sprintf((char *)0x1F800000, "%s   %x", g_rom_file_table[D_8012B566], D_8012B558);
        func_8004AD28(0xC8, 0x78, (char *)0x1F800000, 0);
    case 5:
    case 0x5D:
        sprintf((char *)0x1F800000, "MAIN WRITE");
        func_8004AD28(0xC8, 0x70, (char *)0x1F800000, 0);
    case 4:
        sprintf((char *)0x1F800000, "MAIN LOAD  %x", D_8012B554);
        func_8004AD28(0xC8, 0x68, (char *)0x1F800000, 0);
    case 3:
    case 0x5C:
        sprintf((char *)0x1F800000, "IPL WRITE");
        func_8004AD28(0xC8, 0x60, (char *)0x1F800000, 0);
    case 2:
        sprintf((char *)0x1F800000, "IPL LOAD  %x", D_8012B550);
        func_8004AD28(0xC8, 0x58, (char *)0x1F800000, 0);
    case 1:
    case 0x5B:
        sprintf((char *)0x1F800000, "ERASE  %d", D_8012B564);
        func_8004AD28(0xC8, 0x50, (char *)0x1F800000, 0);
    case 0:
    case 0x5A:
        sprintf((char *)0x1F800000, "****  FLASH ROM WRITER V0.001  ****");
        func_8004AD28(0x78, 0x28, (char *)0x1F800000, 0);
        sprintf((char *)0x1F800000, "ROM ADDRESS  %x", D_8012B55C);
        func_8004AD28(0xC8, 0xB8, (char *)0x1F800000, 0);
    }
    if ((D_801C2128[0].u.p[0] & 0x880) == 0x880) {
        D_801711D4->state[0]--;
        for (i = 1; i < 7; i++) {
            D_801711D4->state[i] = 0;
        }
        func_800396E4();
    }
}
