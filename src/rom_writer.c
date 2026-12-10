#include "game.h"
#include "psyq.h"


Process *g_cur_thread;

s32 File_Load(void *dst, char *name);
void SetDispMask(s32 arg0);

typedef struct {
    char name[0x18];
    u32 offset;
    s32 size;
} RomEntry;

u32 g_romw_start_size;
u32 g_romw_main_size;
u32 g_romw_file_size;
u32 g_romw_write_addr;
RomEntry *g_romw_dir_entry;
u16 g_romw_bank;
u16 g_romw_file_index;
extern char *g_rom_file_table[];


s32 ZnBusRegSet(s32 arg0, s32 arg1);
s32 ZnBusRegGet(s32 arg0);
s32 Flash_EraseChip(u8 bank);
s32 Flash_Write(u32 dst, u32 src, u32 size);
s16 RomFile_Dump(s32 data, s16 chip);
s32 RomFile_Write(s32 data);
void Transition_Reset(void);

void Test_RomWriter(void) {
    u32 i;
    u32 j;
    s32 addr;

    Text_Print(0xB8, 0x18, "6. R O M  W R I T E R", 0);
    Text_Print(0xA0, 0xD8, "EXIT = 1P START & SHOT1", 0);
    switch (g_cur_thread->state[1]) {
    case 0:
        g_romw_bank = 0;
        g_romw_file_index = 0;
        g_romw_write_addr = 0x1F000000;
        g_cur_thread->state[2] = 0;
        g_cur_thread->state[1]++;
        SetDispMask(1);
        for (i = 0x804F8000; i < 0x80500000; i += 4) {
            *(u32 *)i = 0;
        }
        VSync(0);
        if (ZnBusRegSet(0, (ZnBusRegGet(0) & ~0xF0) | 0x20) == -1) {
            g_cur_thread->state[1] = 0x5A;
        }
        VSync(0);
        if (ZnBusRegSet(2, (ZnBusRegGet(2) & ~0x2FF) | 0x267) == -1) {
            g_cur_thread->state[1] = 0x5A;
        }
        VSync(0);
        if (ZnBusRegSet(3, (ZnBusRegGet(3) & ~0x2FF) | 0x267) == -1) {
            g_cur_thread->state[1] = 0x5A;
        }
        if (g_pad_history[0].u.p[0] & 0x10) {
            g_cur_thread->state[1] = 0x64;
        }
        if (g_pad_history[0].u.p[0] & 0x40) {
            g_cur_thread->state[1] = 0x65;
        }
        break;
    case 1:
        switch (g_cur_thread->state[2]) {
        case 0:
        case 1:
            g_cur_thread->state[2]++;
            break;
        case 2:
            if (Flash_EraseChip(g_romw_bank) == 0) {
                g_cur_thread->state[1] = 0x5B;
                return;
            }
            if (g_romw_bank == 0) {
                g_romw_bank++;
            } else {
                g_cur_thread->state[1]++;
            }
            g_cur_thread->state[2] = 0;
            break;
        }
        break;
    case 2:
        g_romw_start_size = File_Load((void *)0x80800000, "rom/start.bin");
        if (g_romw_start_size != -1) {
            g_cur_thread->state[1]++;
        }
        break;
    case 3:
        switch (g_cur_thread->state[2]) {
        case 0:
            g_cur_thread->state[2]++;
            break;
        case 1:
            g_romw_start_size = (g_romw_start_size + 8) & ~3;
            if (Flash_Write(g_romw_write_addr, 0x80800000, g_romw_start_size)) {
                g_romw_write_addr += g_romw_start_size / 2 * 2;
                g_cur_thread->state[1]++;
            } else {
                g_cur_thread->state[1] = 0x5C;
            }
            g_cur_thread->state[2] = 0;
            break;
        }
        break;
    case 4:
        g_romw_main_size = File_Load((void *)0x80800000, "MAIN.BIN");
        if (g_romw_main_size != -1) {
            g_cur_thread->state[1]++;
        }
        break;
    case 5:
        switch (g_cur_thread->state[2]) {
        case 0:
            g_cur_thread->state[2] = 1;
            g_romw_dir_entry = (RomEntry *)0x804F8000;
            break;
        case 1:
            strcpy(g_romw_dir_entry->name, g_rom_file_table[g_romw_file_index]);
            g_romw_dir_entry->offset = g_romw_write_addr;
            g_romw_main_size = (g_romw_main_size + 8) & ~3;
            g_romw_dir_entry->size = g_romw_main_size;
            if (Flash_Write(g_romw_write_addr, 0x80800000, g_romw_main_size)) {
                g_romw_file_index++;
                g_romw_dir_entry++;
                g_cur_thread->state[1]++;
                g_romw_write_addr += g_romw_main_size / 2 * 2;
            } else {
                g_cur_thread->state[1] = 0x5D;
            }
            g_cur_thread->state[2] = 0;
            Flash_Write(0x1F100000, 0x80800000, g_romw_main_size);
            break;
        }
        break;
    case 6:
        switch (g_cur_thread->state[2]) {
        case 0:
            g_romw_write_addr = 0x1F400000;
            g_cur_thread->state[2]++;
            break;
        case 1:
            strcpy(g_romw_dir_entry->name, g_rom_file_table[g_romw_file_index]);
            g_romw_dir_entry->offset = g_romw_write_addr;
            if (strcmp(g_rom_file_table[g_romw_file_index], "FILEEND") == 0) {
                g_cur_thread->state[2] = 0;
                g_cur_thread->state[1]++;
            } else {
                g_romw_file_size = File_Load((void *)0x801C9000, g_rom_file_table[g_romw_file_index]);
                if (g_romw_file_size != -1) {
                    g_cur_thread->state[2]++;
                }
            }
            break;
        case 2:
            g_romw_file_size = (g_romw_file_size + 8) & ~3;
            g_cur_thread->state[2]++;
            g_romw_dir_entry->size = g_romw_file_size;
            break;
        case 3:
            if (Flash_Write(g_romw_write_addr, 0x801C9000, g_romw_file_size)) {
                g_cur_thread->state[2] = 4;
                g_cur_thread->work[0] = 1;
                g_romw_file_index++;
                g_romw_dir_entry++;
                g_romw_write_addr += g_romw_file_size / 2 * 2;
            } else {
                g_cur_thread->state[1] = 0x5E;
                g_cur_thread->state[2] = 0;
            }
            break;
        case 4:
            if (--g_cur_thread->work[0] == 0) {
                g_cur_thread->state[2] = 1;
            }
            break;
        }
        break;
    case 7:
        switch (g_cur_thread->state[2]) {
        case 0:
        case 1:
            g_cur_thread->state[2]++;
            break;
        case 2:
            if (Flash_Write(0x1F3F8000, 0x804F8000, 0x8000)) {
                g_cur_thread->state[1]++;
            } else {
                g_cur_thread->state[1] = 0x5F;
            }
            g_cur_thread->state[2] = 0;
            break;
        }
        break;
    case 8:
        sprintf((char *)0x1F800000, "WRITE OK");
        Text_Print(0xC8, 0x98, (char *)0x1F800000, 0);
        break;
    case 0x5A:
        sprintf((char *)0x1F800000, "INITIALIZE ERROR");
        Text_Print(0xC8, 0x98, (char *)0x1F800000, 0);
        break;
    case 0x5B:
        sprintf((char *)0x1F800000, "ERASE ERROR");
        Text_Print(0xC8, 0x98, (char *)0x1F800000, 0);
        break;
    case 0x5C:
        sprintf((char *)0x1F800000, "IPL WRITE ERROR");
        Text_Print(0xC8, 0x98, (char *)0x1F800000, 0);
        break;
    case 0x5D:
        sprintf((char *)0x1F800000, "MAIN WRITE ERROR");
        Text_Print(0xC8, 0x98, (char *)0x1F800000, 0);
        break;
    case 0x5E:
        sprintf((char *)0x1F800000, "DATA WRITE ERROR");
        Text_Print(0xC8, 0x98, (char *)0x1F800000, 0);
        break;
    case 0x5F:
        sprintf((char *)0x1F800000, "DIR WRITE ERROR");
        Text_Print(0xC8, 0x98, (char *)0x1F800000, 0);
        break;
    case 0x64:
        sprintf((char *)0x1F800000, "MAKE MAIN ROM FILE");
        Text_Print(0xA0, 0x98, (char *)0x1F800000, 0);
        switch (g_cur_thread->state[2]) {
        case 0:
        case 1:
            g_cur_thread->state[2]++;
            break;
        case 2:
            addr = 0x1F000000;
            for (i = 0; i < 8; i++) {
                RomFile_Dump(addr, i);
                addr += 0x80000;
            }
            for (j = 0; j < 1; j++) {
                *(u16 *)0x1FB00000 = j;
                addr = 0x1F400000;
                for (i = 0; i < 8; i++) {
                    RomFile_Dump(addr, i + 8 + j * 8);
                    addr += 0x80000;
                }
            }
            g_cur_thread->state[2]++;
            break;
        default:
            sprintf((char *)0x1F800000, "END");
            Text_Print(0xC8, 0xB0, (char *)0x1F800000, 0);
            break;
        }
        break;
    case 0x65:
        sprintf((char *)0x1F800000, "MAKE DEBUG ROM FILE");
        Text_Print(0xA0, 0x50, (char *)0x1F800000, 0);
        switch (g_cur_thread->state[2]) {
        case 0:
        case 1:
            g_cur_thread->state[2]++;
            break;
        case 2:
            sprintf((char *)0x1F800000, "sim:ROMFILE/DEBUG%02X.ROM", *(u8 *)0x1FBFFFFF);
            sprintf((char *)0x1F800080, "sim:ROMFILE/DEBUG%02X.SUM", *(u8 *)0x1FBFFFFF);
            RomFile_Write(0x1FB80000);
            g_cur_thread->state[2]++;
            break;
        default:
            sprintf((char *)0x1F800000, "END");
            Text_Print(0xC8, 0xB0, (char *)0x1F800000, 0);
            break;
        }
        break;
    }
    switch (g_cur_thread->state[1]) {
    case 8:
        sprintf((char *)0x1F800000, "COMPLETE");
        Text_Print(0xC8, 0xA0, (char *)0x1F800000, 0);
    case 7:
    case 0x5F:
        sprintf((char *)0x1F800000, "DIR ENTRY WRITE");
        Text_Print(0xC8, 0x80, (char *)0x1F800000, 0);
    case 6:
    case 0x5E:
        sprintf((char *)0x1F800000, "%s   %x", g_rom_file_table[g_romw_file_index], g_romw_file_size);
        Text_Print(0xC8, 0x78, (char *)0x1F800000, 0);
    case 5:
    case 0x5D:
        sprintf((char *)0x1F800000, "MAIN WRITE");
        Text_Print(0xC8, 0x70, (char *)0x1F800000, 0);
    case 4:
        sprintf((char *)0x1F800000, "MAIN LOAD  %x", g_romw_main_size);
        Text_Print(0xC8, 0x68, (char *)0x1F800000, 0);
    case 3:
    case 0x5C:
        sprintf((char *)0x1F800000, "IPL WRITE");
        Text_Print(0xC8, 0x60, (char *)0x1F800000, 0);
    case 2:
        sprintf((char *)0x1F800000, "IPL LOAD  %x", g_romw_start_size);
        Text_Print(0xC8, 0x58, (char *)0x1F800000, 0);
    case 1:
    case 0x5B:
        sprintf((char *)0x1F800000, "ERASE  %d", g_romw_bank);
        Text_Print(0xC8, 0x50, (char *)0x1F800000, 0);
    case 0:
    case 0x5A:
        sprintf((char *)0x1F800000, "****  FLASH ROM WRITER V0.001  ****");
        Text_Print(0x78, 0x28, (char *)0x1F800000, 0);
        sprintf((char *)0x1F800000, "ROM ADDRESS  %x", g_romw_write_addr);
        Text_Print(0xC8, 0xB8, (char *)0x1F800000, 0);
    }
    if ((g_pad_history[0].u.p[0] & 0x880) == 0x880) {
        g_cur_thread->state[0]--;
        for (i = 1; i < 7; i++) {
            g_cur_thread->state[i] = 0;
        }
        Transition_Reset();
    }
}
