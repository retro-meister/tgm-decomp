/* The arcade board's 0x1F000000 page as host memory. See include/port_hw.h. */
#include <stdio.h>
#include <string.h>

#include "common.h"
#include "port.h"

unsigned char port_hw_mem[HW_SIZE];
unsigned char port_ram_mem[RAM_SIZE + 0x1000];
unsigned char port_bios_tcb[4 * 0xC0];

#define ROM_FIXED 0x000000  /* 0x1F000000: ate-05m.3h */
#define ROM_WINDOW 0x400000 /* 0x1F400000: banked view of the other mask ROMs */
#define ROM_BANK_SIZE 0x400000
#define COUNTRY_ROM 0xB80000 /* 0x1FB80000: atej_04.2h */
#define JAMMA_A 0xB40010     /* active-low inputs */
#define JAMMA_B 0xB40020

static unsigned char* rom_banks;
static int rom_bank_count;
static int rom_bank_now = -1;

uptr PortHwAddr(u32 addr) {
    if (addr >= HW_BASE && addr - HW_BASE < HW_SIZE) {
        return (uptr)(port_hw_mem + (addr - HW_BASE));
    }
    return addr;
}

u32 PortHwPs1(const void* ptr) {
    uptr p = (uptr)ptr;
    uptr base = (uptr)port_hw_mem;

    /* One past the end counts: the ROM reader tests its pointer after
     * stepping off the end of the window. */
    if (p >= base && p - base <= HW_SIZE) {
        return HW_BASE + (u32)(p - base);
    }
    return (u32)p;
}

void PortRomSetBank(int bank) {
    if (bank == rom_bank_now) {
        return;
    }
    rom_bank_now = bank;
    if (bank >= 0 && bank < rom_bank_count) {
        memcpy(port_hw_mem + ROM_WINDOW,
               rom_banks + (size_t)bank * ROM_BANK_SIZE, ROM_BANK_SIZE);
    } else {
        memset(port_hw_mem + ROM_WINDOW, 0xFF, ROM_BANK_SIZE);
    }
}

/* The country ROM starts with a routine the game calls after loading a file.
 * On the Japanese board it returns at once. */
void PortCountryRomEntry() {}

void PortHwInit(unsigned char* fixed, unsigned char* banks, int bank_count,
                unsigned char* country, size_t country_size) {
    memcpy(port_hw_mem + ROM_FIXED, fixed, ROM_BANK_SIZE);
    memset(port_hw_mem + COUNTRY_ROM, 0xFF, 0x80000);
    memcpy(port_hw_mem + COUNTRY_ROM, country,
           country_size < 0x80000 ? country_size : 0x80000);
    memset(port_hw_mem + JAMMA_A, 0xFF, 2);
    memset(port_hw_mem + JAMMA_B, 0xFF, 2);
    rom_banks = banks;
    rom_bank_count = bank_count;
    PortRomSetBank(0);
}
