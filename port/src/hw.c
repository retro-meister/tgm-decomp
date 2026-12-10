/* The arcade board's 0x1F000000 page as host memory. See include/port_hw.h. */
#include <stdio.h>
#include <string.h>

#include "common.h"
#include "port.h"

unsigned char port_hw_mem[HW_SIZE];
unsigned char port_ram_mem[RAM_SIZE + 0x1000] __attribute__((aligned(16)));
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

#define PORT_RAM_SAVE_START 0x1C9000u
#define PORT_RAM_SAVE_END 0x240000u
#define PORT_RAM_SAVE_SIZE (PORT_RAM_SAVE_END - PORT_RAM_SAVE_START)
#define PORT_SCRATCH_OFF 0x800000u
#define PORT_SCRATCH_SIZE 0x1000u

static const u32 hw_input_offs[6] = {
    0xA00000u, 0xA00100u, 0xA10000u, 0xA10100u, 0xA00200u, 0xA00300u,
};

typedef struct {
    unsigned char scratch[PORT_SCRATCH_SIZE];
    unsigned char inputs[6];
    unsigned char jamma_a[2];
    unsigned char jamma_b[2];
    unsigned char snd_ctrl[2];
    unsigned char snd_latch[2];
    int rom_bank_now;
    unsigned char bios_tcb[sizeof(port_bios_tcb)];
    _Alignas(8) unsigned char ram[PORT_RAM_SAVE_SIZE];
} PortHwState;

size_t PortHwStateSize(void) { return sizeof(PortHwState); }
size_t PortHwRamSaveSize(void) { return PORT_RAM_SAVE_SIZE; }
const unsigned char* PortHwRamSavePtr(void) {
    return port_ram_mem + PORT_RAM_SAVE_START;
}

void PortHwSaveState(void* dst) {
    PortHwState* s = (PortHwState*)dst;
    int i;
    memcpy(s->scratch, port_hw_mem + PORT_SCRATCH_OFF, PORT_SCRATCH_SIZE);
    for (i = 0; i < 6; i++) {
        s->inputs[i] = port_hw_mem[hw_input_offs[i]];
    }
    memcpy(s->jamma_a, port_hw_mem + JAMMA_A, 2);
    memcpy(s->jamma_b, port_hw_mem + JAMMA_B, 2);
    memcpy(s->snd_ctrl, port_hw_mem + 0xB40040u, 2);
    memcpy(s->snd_latch, port_hw_mem + 0xB60000u, 2);
    s->rom_bank_now = rom_bank_now;
    memcpy(s->bios_tcb, port_bios_tcb, sizeof(port_bios_tcb));
    memcpy(s->ram, port_ram_mem + PORT_RAM_SAVE_START, PORT_RAM_SAVE_SIZE);
}

void PortHwLoadState(const void* src) {
    const PortHwState* s = (const PortHwState*)src;
    int i;
    memcpy(port_hw_mem + PORT_SCRATCH_OFF, s->scratch, PORT_SCRATCH_SIZE);
    for (i = 0; i < 6; i++) {
        port_hw_mem[hw_input_offs[i]] = s->inputs[i];
    }
    memcpy(port_hw_mem + JAMMA_A, s->jamma_a, 2);
    memcpy(port_hw_mem + JAMMA_B, s->jamma_b, 2);
    memcpy(port_hw_mem + 0xB40040u, s->snd_ctrl, 2);
    memcpy(port_hw_mem + 0xB60000u, s->snd_latch, 2);
    PortRomSetBank(s->rom_bank_now);
    memcpy(port_bios_tcb, s->bios_tcb, sizeof(port_bios_tcb));
    memcpy(port_ram_mem + PORT_RAM_SAVE_START, s->ram, PORT_RAM_SAVE_SIZE);
}

void PortHwScanRamBounds(size_t* out_min, size_t* out_max,
                         size_t* out_outside_count) {
    size_t i;
    size_t min_nz = sizeof(port_ram_mem);
    size_t max_nz = 0;
    size_t outside = 0;
    for (i = 0; i < sizeof(port_ram_mem); i++) {
        if (port_ram_mem[i] != 0) {
            if (i < min_nz) {
                min_nz = i;
            }
            if (i > max_nz) {
                max_nz = i;
            }
            if (i < PORT_RAM_SAVE_START || i >= PORT_RAM_SAVE_END) {
                outside++;
            }
        }
    }
    if (out_min != NULL) {
        *out_min = min_nz;
    }
    if (out_max != NULL) {
        *out_max = max_nz;
    }
    if (out_outside_count != NULL) {
        *out_outside_count = outside;
    }
}
