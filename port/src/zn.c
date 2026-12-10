/* The ZN board's I/O library (the last block of the SDK in MAIN.BIN,
 * 0x8006D70C-0x8006DDD4), rewritten for the port.
 *
 * The input functions read the board's input bytes (input.c fills them) and
 * combine them exactly as the original does. The 2 KB AT28C16 EEPROM is a
 * file in the settings directory, written through on every change.
 * TGM_EEPROM=path uses another file, and TGM_EEPROM=none keeps it in memory
 * only (a factory-fresh board on every run, for tests). The coin counters,
 * bus registers and the BIOS call have nothing to drive on a PC. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <SDL3/SDL.h>

#include "common.h"
#include "port_hw.h"
#include "port.h"

#define P1 HW_PTR(0x1FA00000)
#define P2 HW_PTR(0x1FA00100)
#define SERVICE HW_PTR(0x1FA00200)
#define SYSTEM HW_PTR(0x1FA00300)
#define P3 HW_PTR(0x1FA10000)
#define P4 HW_PTR(0x1FA10100)

#define EEPROM_SIZE 0x800

static u8 eeprom[EEPROM_SIZE];
static char *eeprom_path;
static int eeprom_ready;
static u32 bus_reg[4];
static u8 coin_out;
static u8 coin_out2;

/* Player n's lever and buttons in bits 0-7, the SERVICE bit 0x10 << (n - 1)
 * in bit 8 and its start button in bit 9, active high. */
u32 ZnPadRead(s32 n) {
    static u8 *const pads[4] = {P1, P2, P3, P4};
    u32 v;

    if (n < 1 || n > 4) {
        return 0;
    }
    v = *pads[n - 1] | ((*SERVICE & (0x10 << (n - 1))) << (5 - n)) |
        ((*SYSTEM & (1 << (n - 1))) << (10 - n)) | ~0x3FFu;
    return ~v;
}

/* Coins 1-4 in bits 0-3 and SERVICE bits 0-3 (test, service coin) in bits
 * 4-7, active high. */
u32 ZnSystemRead(void) {
    u32 v = (*SYSTEM >> 4) | (*SERVICE << 4) | ~0xFFu;
    return ~v;
}

static void EepromLoad(void) {
    const char *env = getenv("TGM_EEPROM");
    FILE *f;

    eeprom_ready = 1;
    memset(eeprom, 0xFF, sizeof(eeprom));
    if (env != NULL && strcmp(env, "none") == 0) {
        return;
    }
    if (env != NULL && *env) {
        eeprom_path = SDL_strdup(env);
    } else {
        char *pref = SDL_GetPrefPath("", "tgm");
        if (pref != NULL) {
            SDL_asprintf(&eeprom_path, "%seeprom.bin", pref);
            SDL_free(pref);
        }
    }
    if (eeprom_path != NULL && (f = fopen(eeprom_path, "rb")) != NULL) {
        fread(eeprom, 1, sizeof(eeprom), f);
        fclose(f);
    }
}

static void EepromSave(void) {
    FILE *f;
    if (eeprom_path == NULL || PortRunAheadActive()) {
        return;
    }
    f = fopen(eeprom_path, "wb");
    if (f == NULL) {
        static int warned;
        if (!warned) {
            warned = 1;
            fprintf(stderr, "[zn] cannot write %s\n", eeprom_path);
        }
        return;
    }
    fwrite(eeprom, 1, sizeof(eeprom), f);
    fclose(f);
}

/* Both stop at the end of the chip and return the bytes they moved. */
s32 ZnEepromRead(void *buf, s32 size, s32 addr) {
    s32 n = 0;
    if (!eeprom_ready) {
        EepromLoad();
    }
    while (n < size && addr + n >= 0 && addr + n < EEPROM_SIZE) {
        ((u8 *)buf)[n] = eeprom[addr + n];
        n++;
    }
    return n;
}

s32 ZnEepromWrite(void *buf, s32 size, s32 addr) {
    s32 n = 0;
    if (!eeprom_ready) {
        EepromLoad();
    }
    while (n < size && addr + n >= 0 && addr + n < EEPROM_SIZE) {
        eeprom[addr + n] = ((u8 *)buf)[n];
        n++;
    }
    if (n != 0) {
        EepromSave();
    }
    return n;
}

void ZnCoinOutSet(u8 bits) { coin_out |= bits; }
void ZnCoinOutClear(u8 bits) { coin_out &= ~bits; }
void ZnCoinOutSet2(s32 bits) { coin_out2 |= bits; }
void ZnCoinOutClear2(s32 bits) { coin_out2 &= ~bits; }

s32 ZnBusRegGet(s32 reg) { return reg >= 0 && reg < 4 ? (s32)bus_reg[reg] : 0; }

s32 ZnBusRegSet(s32 reg, s32 value) {
    if (reg >= 0 && reg < 4) {
        bus_reg[reg] = value;
    }
    return 0;
}

void ZnBiosB60(void) {}

typedef struct {
    u8 eeprom[EEPROM_SIZE];
    int eeprom_ready;
    u32 bus_reg[4];
    u8 coin_out;
    u8 coin_out2;
} PortZnState;

size_t PortZnStateSize(void) { return sizeof(PortZnState); }

void PortZnSaveState(void* dst) {
    PortZnState* s = (PortZnState*)dst;
    memcpy(s->eeprom, eeprom, sizeof(eeprom));
    s->eeprom_ready = eeprom_ready;
    memcpy(s->bus_reg, bus_reg, sizeof(bus_reg));
    s->coin_out = coin_out;
    s->coin_out2 = coin_out2;
}

void PortZnLoadState(const void* src) {
    const PortZnState* s = (const PortZnState*)src;
    memcpy(eeprom, s->eeprom, sizeof(eeprom));
    eeprom_ready = s->eeprom_ready;
    memcpy(bus_reg, s->bus_reg, sizeof(bus_reg));
    coin_out = s->coin_out;
    coin_out2 = s->coin_out2;
}
