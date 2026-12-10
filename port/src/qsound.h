/* Capcom QSound DL-1425: a C port of MAME's high-level emulation
 * (src/devices/sound/qsoundhle.cpp, by superctr and Valley Bell, BSD-3-Clause;
 * the licence is in qsound.c). */
#ifndef QSOUND_H
#define QSOUND_H

#include <stdint.h>

/* 60 MHz, halved for the DSP core, 1248 DSP cycles per sample. */
#define QSOUND_CLOCK 60000000
#define QSOUND_RATE_NUM QSOUND_CLOCK
#define QSOUND_RATE_DEN (2 * 1248)

typedef struct {
    uint16_t bank;
    int16_t addr;
    uint16_t phase;
    uint16_t rate;
    int16_t loop_len;
    int16_t end_addr;
    int16_t volume;
    int16_t echo;
} QSoundVoice;

typedef struct {
    uint16_t start_addr;
    uint16_t end_addr;
    uint16_t bank;
    int16_t volume;
    uint16_t flag;
    int16_t cur_vol;
    int16_t step_size;
    uint16_t cur_addr;
} QSoundAdpcm;

typedef struct {
    int tap_count;
    int delay_pos;
    uint16_t table_pos;
    int16_t taps[95];
    int16_t delay_line[95];
} QSoundFir;

typedef struct {
    int16_t delay;
    int16_t volume;
    int16_t write_pos;
    int16_t read_pos;
    int16_t delay_line[51];
} QSoundDelay;

typedef struct {
    uint16_t end_pos;
    int16_t feedback;
    int16_t length;
    int16_t last_sample;
    int16_t delay_line[1024];
    int16_t delay_pos;
} QSoundEcho;

typedef struct {
    /* The sample ROM as the chip addresses it, and the DSP's internal ROM
     * (0x1000 words of tables). */
    const uint8_t* samples;
    uint32_t samples_mask;
    const uint16_t* dsp_rom;

    uint16_t data_latch;
    int16_t out[2];

    QSoundVoice voice[16];
    QSoundAdpcm adpcm[3];
    uint16_t voice_pan[16 + 3];
    int16_t voice_output[16 + 3];
    QSoundEcho echo;
    QSoundFir filter[2];
    QSoundFir alt_filter[2];
    QSoundDelay wet[2];
    QSoundDelay dry[2];

    uint16_t state;
    uint16_t next_state;
    uint16_t delay_update;
    int state_counter;
    int ready_flag;

    uint16_t* register_map[256];
} QSound;

/* samples_size must be a power of two. dsp_rom is 0x1000 words. */
void QSoundInit(QSound* q, const uint8_t* samples, uint32_t samples_size,
                const uint16_t* dsp_rom);
void QSoundReset(QSound* q);

/* The Z80's view: offsets 0 and 1 latch the data word's high and low
 * bytes, offset 2 writes it to the register given by the byte written. */
void QSoundWrite(QSound* q, int offset, uint8_t data);

/* 0x80 when the chip is ready for the next register write. */
uint8_t QSoundRead(const QSound* q);

/* Runs the DSP for one output sample. */
void QSoundUpdate(QSound* q, int16_t out[2]);

#endif
