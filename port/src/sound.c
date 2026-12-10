/* Sound effects: the PlayStation sound chip side of the board.
 *
 * The game's effects are one sample bank (VAB) linked into MAIN.BIN and
 * played with libsnd, which PsyZ has, on PsyZ's SPU emulation. The port
 * builds the game from source without that blob, so the bank is copied out
 * of the user's own ROM: MAIN.BIN is a file in the fixed ROM's directory,
 * and the bank sits at the same place in it as in the build
 * (0x8007A820, header then body).
 *
 * TGM_AUDIO=none runs without an audio device. TGM_WAV=file writes the
 * mix to a WAV file instead, a vertical blank's worth of samples per blank,
 * so a recording lines up with the input scripts' frame numbers whatever
 * speed the game runs at. The music (music.c) is mixed into it. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <psyz.h>
#include <psyz/audio.h>
#include <psyz/spu.h>

#include "port.h"

#define EXE_BASE 0x80010000u
#define VAB_HEAD 0x8007A820u
#define VAB_BODY 0x8007B844u
#define VAB_END 0x800E0E30u
#define ROM_DIR 0x3F8000
#define ROM_DIR_ENTRIES 0x200
#define ROM_BASE 0x1F000000u
#define ROM_SIZE 0x400000u
#define BLANK_RATE 59.8260978565

/* The board mixes the SPU at 0.35 of the QSound music's level, as MAME has
 * it (zn.cpp). PsyZ's SPU and the QSound port each come out at MAME's
 * level (measured on the attract mode), so the same factor gives MAME's
 * balance. */
#define SPU_GAIN 0.35f

unsigned char g_vab_header[VAB_BODY - VAB_HEAD];
/* The SPU upload rounds the body up to 16 bytes and reads a few bytes past
 * it, into whatever follows (the SDK's data in MAIN.BIN). */
unsigned char g_vab_body[VAB_END - VAB_BODY + 16];

static FILE* wav;
static long wav_frames;
static double wav_due;

static unsigned Le32(const unsigned char* p) {
    return p[0] | p[1] << 8 | p[2] << 16 | (unsigned)p[3] << 24;
}

int PortSoundLoad(const unsigned char* fixed) {
    int i;

    for (i = 0; i < ROM_DIR_ENTRIES; i++) {
        const unsigned char* e = fixed + ROM_DIR + i * 32;
        unsigned addr = Le32(e + 24);
        unsigned size = Le32(e + 28);
        const unsigned char* exe;

        if (memcmp(e, "MAIN.BIN", 9) != 0) {
            continue;
        }
        if (addr < ROM_BASE || addr - ROM_BASE + size > ROM_SIZE ||
            size < VAB_END - EXE_BASE) {
            break;
        }
        exe = fixed + (addr - ROM_BASE);
        if (memcmp(exe + (VAB_HEAD - EXE_BASE), "pBAV", 4) != 0 ||
            Le32(exe + (VAB_HEAD - EXE_BASE) + 12) != VAB_END - VAB_HEAD) {
            break;
        }
        memcpy(g_vab_header, exe + (VAB_HEAD - EXE_BASE), sizeof(g_vab_header));
        memcpy(g_vab_body, exe + (VAB_BODY - EXE_BASE), VAB_END - VAB_BODY);
        return 0;
    }
    fprintf(stderr, "[sound] no sample bank in the ROM's MAIN.BIN\n");
    return -1;
}

static void WavHeader(void) {
    unsigned data = (unsigned)wav_frames * 4;
    unsigned char h[44];

    memcpy(h, "RIFF", 4);
    h[4] = (36 + data) & 0xFF;
    h[5] = (36 + data) >> 8 & 0xFF;
    h[6] = (36 + data) >> 16 & 0xFF;
    h[7] = (36 + data) >> 24;
    memcpy(h + 8, "WAVEfmt ", 8);
    memcpy(h + 16, "\x10\0\0\0\x01\0\x02\0", 8);
    h[24] = PSYZ_SPU_SAMPLE_RATE & 0xFF;
    h[25] = PSYZ_SPU_SAMPLE_RATE >> 8 & 0xFF;
    h[26] = PSYZ_SPU_SAMPLE_RATE >> 16;
    h[27] = 0;
    h[28] = (PSYZ_SPU_SAMPLE_RATE * 4) & 0xFF;
    h[29] = (PSYZ_SPU_SAMPLE_RATE * 4) >> 8 & 0xFF;
    h[30] = (PSYZ_SPU_SAMPLE_RATE * 4) >> 16;
    h[31] = 0;
    memcpy(h + 32, "\x04\0\x10\0data", 8);
    h[40] = data & 0xFF;
    h[41] = data >> 8 & 0xFF;
    h[42] = data >> 16 & 0xFF;
    h[43] = data >> 24;
    fseek(wav, 0, SEEK_SET);
    fwrite(h, 1, sizeof(h), wav);
    fseek(wav, 0, SEEK_END);
}

static void WavClose(void) {
    if (wav != NULL) {
        WavHeader();
        fclose(wav);
        wav = NULL;
    }
}

void PortSoundInit(void) {
    const char* s = getenv("TGM_WAV");

    Psyz_SpuSetOutputGain(SPU_GAIN);
    if (s != NULL && *s) {
        wav = fopen(s, "wb");
        if (wav == NULL) {
            fprintf(stderr, "[sound] cannot write %s\n", s);
            return;
        }
        Psyz_SpuInit();
        WavHeader();
        atexit(WavClose);
        PortMusicInit(MUSIC_WAV);
        return;
    }
    s = getenv("TGM_AUDIO");
    if (s != NULL && strcmp(s, "none") == 0) {
        PortMusicInit(MUSIC_SILENT);
        return;
    }
    if (Psyz_AudioInit() != 0) {
        fprintf(stderr, "[sound] no audio device; running silent\n");
    }
    PortMusicInit(MUSIC_DEVICE);
}

void PortSoundVBlank(void) {
    short buf[2048 * 2];
    int n;

    if (wav == NULL) {
        return;
    }
    wav_due += PSYZ_SPU_SAMPLE_RATE / BLANK_RATE;
    n = (int)wav_due;
    wav_due -= n;
    while (n > 0) {
        int batch = n < 2048 ? n : 2048;

        Psyz_SpuPullSamples(buf, batch);
        PortMusicMix(buf, batch);
        fwrite(buf, 4, batch, wav);
        wav_frames += batch;
        n -= batch;
    }
}
