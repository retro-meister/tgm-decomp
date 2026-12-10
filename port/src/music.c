/* Music: the board's QSound side.
 *
 * The music comes from the sound board MAME emulates for the Capcom ZN
 * games (src/mame/sony/zn.cpp, capcom_zn): a Z80 at 8 MHz runs Arika's own
 * sound program (ate_02.2e) and plays the sample ROM (ate-01m.3a) through a
 * Capcom QSound DL-1425 (qsound.c, a port of MAME's high-level emulation).
 * The game only talks to it through one byte latch at 0x1FB60000: a 16-bit
 * command goes out as its high byte, then its low byte, one per frame
 * (func_8003ED18). A latch write raises the Z80's NMI; reading the latch at
 * I/O port 0 clears it. The Z80 also gets a 250 Hz interrupt, held until
 * acknowledged.
 *
 * Z80 memory map: 0000-7FFF program ROM, 8000-BFFF a 16 KB window into the
 * program region (bank from D003), D000-D002 QSound data and register
 * writes, D007 QSound ready flag, F000-FFFF RAM.
 *
 * The board runs on its own clocks; the port runs it a vertical blank at a
 * time, from the same vertical blank hook as the inputs, so it keeps game
 * time whatever speed the game runs at. The game's latch writes are seen
 * by leaving 0xFFFF in the latch word: the game only stores byte values
 * there, so anything else is a new write.
 *
 * Output: a second SDL audio stream at the chip's rate, which SDL resamples
 * and mixes with the effects. Its queue is held near a few vertical blanks
 * by nudging the playback rate, and dropped when TGM_FAST runs ahead. For
 * TGM_WAV the music is resampled to the effects' rate and mixed into the
 * recording instead. TGM_AUDIO=none still runs the board.
 *
 * TGM_MUSIC_GAIN=x scales the music's level (0 mutes it).
 * TGM_MUSIC_LOG=1 prints each byte the game sends, with its vertical blank.
 *
 * The Z80 is floooh's chips z80.h (port/chips, zlib licence). */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <SDL3/SDL.h>
#include <psyz.h>
#include <psyz/spu.h>

#define CHIPS_IMPL
#include "z80.h"

#include "port.h"
#include "qsound.h"

#define HW_BASE 0x1F000000u
#define LATCH_ADDR 0x1FB60000u
#define LATCH_IDLE 0xFFFF

#define Z80_CLOCK 8000000
#define IRQ_PERIOD (Z80_CLOCK / 250)
#define BLANK_RATE 59.8260978565

/* One QSound sample every 8 MHz * 2 * 1248 / 60 MHz = 332.8 Z80 cycles:
 * the phase gains QSOUND_RATE_NUM a cycle and wraps at SAMPLE_PERIOD. */
#define SAMPLE_PERIOD ((long long)Z80_CLOCK * QSOUND_RATE_DEN)
#define QSOUND_RATE ((double)QSOUND_RATE_NUM / QSOUND_RATE_DEN)

/* The program region is 0x40000 bytes (the ROM, then zeros); bank 15's
 * window ends 0x8000 past it. */
#define PROGRAM_REGION 0x48000
#define PROGRAM_ROM 0x20000
#define SAMPLE_ROM 0x400000

/* Music level against the effects. See docs/pc-port-plan.md.
 * TGM_MUSIC_GAIN scales it (0 mutes the music). */
#define MUSIC_GAIN 1.0f

/* Live output: keep about this many frames queued. */
#define QUEUE_TARGET 1200
#define QUEUE_MAX (QUEUE_TARGET * 8)

#define MAX_BLANK_SAMPLES 4096

extern unsigned char port_hw_mem[];

static int loaded;
static unsigned char* program;
static unsigned char* samples;
static uint16_t dsp_rom[0x1000];
static unsigned char ram[0x1000];
static unsigned bank;

static z80_t cpu;
static uint64_t pins;
static int irq_line;
static long irq_count;
static long long sample_phase;
static double ticks_due;

static unsigned char latch;
static int latch_pending;
static int log_latch;

static QSound qs;

static SDL_AudioStream* device_stream;
static SDL_AudioStream* wav_stream;
static float gain = MUSIC_GAIN;
static short blank_out[MAX_BLANK_SAMPLES * 2];
static int blank_count;

static uint16_t* LatchWord(void) {
    return (uint16_t*)(port_hw_mem + (LATCH_ADDR - HW_BASE));
}

void PortMusicLoad(unsigned char* program_rom, unsigned char* sample_rom,
                   unsigned char* dsp) {
    unsigned i;

    program = calloc(1, PROGRAM_REGION);
    if (program == NULL) {
        return;
    }
    memcpy(program, program_rom, PROGRAM_ROM);
    free(program_rom);

    /* MAME loads the sample ROM word-swapped. */
    samples = sample_rom;
    for (i = 0; i < SAMPLE_ROM; i += 2) {
        unsigned char t = samples[i];

        samples[i] = samples[i + 1];
        samples[i + 1] = t;
    }

    /* The DSP's ROM: the first 0x2000 bytes, little-endian words. */
    for (i = 0; i < 0x1000; i++) {
        dsp_rom[i] = (uint16_t)(dsp[i * 2] | dsp[i * 2 + 1] << 8);
    }
    free(dsp);

    QSoundInit(&qs, samples, SAMPLE_ROM, dsp_rom);
    pins = z80_init(&cpu);
    *LatchWord() = LATCH_IDLE;
    log_latch = getenv("TGM_MUSIC_LOG") != NULL;
    loaded = 1;
}

static unsigned char MemRead(uint16_t addr) {
    if (addr < 0x8000) {
        return program[addr];
    }
    if (addr < 0xC000) {
        return program[0x8000 + bank * 0x4000 + (addr - 0x8000)];
    }
    if (addr == 0xD007) {
        return QSoundRead(&qs);
    }
    if (addr >= 0xF000) {
        return ram[addr - 0xF000];
    }
    return 0;
}

static void MemWrite(uint16_t addr, unsigned char data) {
    if (addr >= 0xD000 && addr <= 0xD002) {
        QSoundWrite(&qs, addr - 0xD000, data);
    } else if (addr == 0xD003) {
        bank = data & 0x0F;
    } else if (addr >= 0xF000) {
        ram[addr - 0xF000] = data;
    }
}

static void Run(long ticks) {
    long i;

    for (i = 0; i < ticks; i++) {
        uint16_t addr;

        pins = latch_pending ? pins | Z80_NMI : pins & ~Z80_NMI;
        pins = irq_line ? pins | Z80_INT : pins & ~Z80_INT;
        pins = z80_tick(&cpu, pins);
        addr = Z80_GET_ADDR(pins);
        if (pins & Z80_MREQ) {
            if (pins & Z80_RD) {
                Z80_SET_DATA(pins, MemRead(addr));
            } else if (pins & Z80_WR) {
                MemWrite(addr, Z80_GET_DATA(pins));
            }
        } else if (pins & Z80_IORQ) {
            if (pins & Z80_M1) {
                /* Interrupt acknowledge: the held line drops. */
                irq_line = 0;
                Z80_SET_DATA(pins, 0xFF);
            } else if (pins & Z80_RD) {
                if ((addr & 0xFF) == 0) {
                    Z80_SET_DATA(pins, latch);
                    latch_pending = 0;
                } else {
                    Z80_SET_DATA(pins, 0);
                }
            }
        }
        if (++irq_count >= IRQ_PERIOD) {
            irq_count = 0;
            irq_line = 1;
        }
        sample_phase += QSOUND_RATE_NUM;
        if (sample_phase >= SAMPLE_PERIOD) {
            int16_t out[2];

            sample_phase -= SAMPLE_PERIOD;
            QSoundUpdate(&qs, out);
            if (blank_count < MAX_BLANK_SAMPLES) {
                blank_out[blank_count * 2] = out[0];
                blank_out[blank_count * 2 + 1] = out[1];
                blank_count++;
            }
        }
    }
}

/* Live output health, for TGM_STATS. */
static long feeds;
static long underruns;
static long overflows;
static long refills;
static int queue_min = -1;
static int queue_max;

static void FeedDevice(void) {
    int queued = SDL_GetAudioStreamQueued(device_stream) / 4;
    float ratio;

    /* The first second fills the queue. */
    if (++feeds > 60) {
        if (queued == 0) {
            underruns++;
        }
        if (queue_min < 0 || queued < queue_min) {
            queue_min = queued;
        }
        if (queued > queue_max) {
            queue_max = queued;
        }
    }
    if (queued < QUEUE_TARGET / 4) {
        /* Starting, or the game stalled: put back a full queue of silence
         * so the output does not run dry at every device pull. */
        static const short silence[QUEUE_TARGET * 2];

        SDL_PutAudioStreamData(device_stream, silence,
                               (QUEUE_TARGET - queued) * 4);
        if (feeds > 1) {
            refills++;
        }
    }
    SDL_PutAudioStreamData(device_stream, blank_out, blank_count * 4);
    queued = SDL_GetAudioStreamQueued(device_stream) / 4;
    if (queued > QUEUE_MAX) {
        SDL_ClearAudioStream(device_stream);
        overflows++;
        SDL_PutAudioStreamData(device_stream, blank_out, blank_count * 4);
        queued = blank_count;
    }
    /* Play up to 0.5% faster or slower to hold the queue near its
     * target. */
    ratio = 1.0f + 0.005f * (float)(queued - QUEUE_TARGET) / QUEUE_TARGET;
    if (ratio < 0.995f) {
        ratio = 0.995f;
    } else if (ratio > 1.005f) {
        ratio = 1.005f;
    }
    SDL_SetAudioStreamFrequencyRatio(device_stream, ratio);
}

static Uint64 busy_ticks;

double PortMusicSeconds(void) {
    return (double)busy_ticks / SDL_GetPerformanceFrequency();
}

void PortMusicPrintStats(void) {
    if (device_stream == NULL || feeds <= 60) {
        return;
    }
    fprintf(stderr,
            "[stats] music queue: %d to %d frames before each blank's "
            "samples (target %d), %ld underruns, %ld refills, %ld "
            "overflows dropped\n",
            queue_min, queue_max, QUEUE_TARGET, underruns, refills, overflows);
}

void PortMusicVBlank(void) {
    uint16_t* word;
    long n;
    Uint64 start;

    if (!loaded) {
        return;
    }
    start = SDL_GetPerformanceCounter();
    word = LatchWord();
    if (*word != LATCH_IDLE) {
        latch = (unsigned char)*word;
        latch_pending = 1;
        *word = LATCH_IDLE;
        if (log_latch) {
            fprintf(stderr, "[music] %ld: %02X\n", PortVBlanks(), latch);
        }
    }
    ticks_due += Z80_CLOCK / BLANK_RATE;
    n = (long)ticks_due;
    ticks_due -= n;
    blank_count = 0;
    Run(n);
    if (device_stream != NULL) {
        FeedDevice();
    }
    if (wav_stream != NULL) {
        SDL_PutAudioStreamData(wav_stream, blank_out, blank_count * 4);
    }
    busy_ticks += SDL_GetPerformanceCounter() - start;
}

void PortMusicInit(int output) {
    SDL_AudioSpec src;

    const char* s = getenv("TGM_MUSIC_GAIN");

    if (s != NULL && *s) {
        gain = MUSIC_GAIN * (float)atof(s);
    }
    if (!loaded || output == MUSIC_SILENT) {
        return;
    }
    src.format = SDL_AUDIO_S16;
    src.channels = 2;
    src.freq = (int)(QSOUND_RATE + 0.5);
    if (output == MUSIC_WAV) {
        SDL_AudioSpec dst;

        dst.format = SDL_AUDIO_F32;
        dst.channels = 2;
        dst.freq = PSYZ_SPU_SAMPLE_RATE;
        wav_stream = SDL_CreateAudioStream(&src, &dst);
        if (wav_stream == NULL) {
            fprintf(stderr, "[music] no resampler: %s\n", SDL_GetError());
        }
        return;
    }
    if (!SDL_WasInit(SDL_INIT_AUDIO) && !SDL_InitSubSystem(SDL_INIT_AUDIO)) {
        fprintf(stderr, "[music] no audio: %s\n", SDL_GetError());
        return;
    }
    device_stream = SDL_OpenAudioDeviceStream(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK,
                                              &src, NULL, NULL);
    if (device_stream == NULL) {
        fprintf(stderr, "[music] no audio device: %s\n", SDL_GetError());
        return;
    }
    SDL_SetAudioStreamGain(device_stream, gain);
    SDL_ResumeAudioStreamDevice(device_stream);
}

void PortMusicMix(short* buf, int frames) {
    float music[512 * 2];

    if (wav_stream == NULL) {
        return;
    }
    while (frames > 0) {
        int want = frames < 512 ? frames : 512;
        int got = SDL_GetAudioStreamData(wav_stream, music, want * 8) / 8;
        int i;

        if (got <= 0) {
            return;
        }
        for (i = 0; i < got * 2; i++) {
            float v = buf[i] + music[i] * gain * 32768.0f;

            buf[i] = v > 32767.0f ? 32767 : v < -32768.0f ? -32768 : (short)v;
        }
        buf += got * 2;
        frames -= got;
    }
}

typedef struct {
    unsigned char ram[0x1000];
    unsigned bank;
    z80_t cpu;
    uint64_t pins;
    int irq_line;
    long irq_count;
    long long sample_phase;
    double ticks_due;
    unsigned char latch;
    int latch_pending;
    QSound qs;
} PortMusicState;

size_t PortMusicStateSize(void) { return sizeof(PortMusicState); }

void PortMusicSaveState(void* dst) {
    PortMusicState* s = (PortMusicState*)dst;
    memcpy(s->ram, ram, sizeof(ram));
    s->bank = bank;
    s->cpu = cpu;
    s->pins = pins;
    s->irq_line = irq_line;
    s->irq_count = irq_count;
    s->sample_phase = sample_phase;
    s->ticks_due = ticks_due;
    s->latch = latch;
    s->latch_pending = latch_pending;
    s->qs = qs;
}

void PortMusicLoadState(const void* src) {
    const PortMusicState* s = (const PortMusicState*)src;
    if (!loaded) {
        return;
    }
    memcpy(ram, s->ram, sizeof(ram));
    bank = s->bank;
    cpu = s->cpu;
    pins = s->pins;
    irq_line = s->irq_line;
    irq_count = s->irq_count;
    sample_phase = s->sample_phase;
    ticks_due = s->ticks_due;
    latch = s->latch;
    latch_pending = s->latch_pending;
    {
        const uint8_t* samples = qs.samples;
        const uint16_t* dsp_rom = qs.dsp_rom;
        qs = s->qs;
        qs.samples = samples;
        qs.dsp_rom = dsp_rom;
    }
    if (device_stream != NULL) {
        SDL_ClearAudioStream(device_stream);
    }
}
