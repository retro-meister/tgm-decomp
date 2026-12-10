/* Capcom QSound DL-1425, high-level emulation.
 *
 * A C port of MAME's src/devices/sound/qsoundhle.cpp ("Driver by superctr
 * with thanks to Valley Bell. Based on disassembled DSP code."), kept close
 * to the original so the two can be compared line by line. The arithmetic
 * wraps where the DSP's does; the left shifts of signed values that the C++
 * relies on are done on unsigned values here.
 *
 * Copyright (c) superctr, Valley Bell
 * All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions are
 * met:
 *
 * 1. Redistributions of source code must retain the above copyright notice,
 *    this list of conditions and the following disclaimer.
 * 2. Redistributions in binary form must reproduce the above copyright
 *    notice, this list of conditions and the following disclaimer in the
 *    documentation and/or other materials provided with the distribution.
 * 3. Neither the name of the copyright holder nor the names of its
 *    contributors may be used to endorse or promote products derived from
 *    this software without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS
 * IS" AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO,
 * THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR
 * PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT HOLDER OR
 * CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL,
 * EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO,
 * PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR
 * PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF
 * LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING
 * NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS
 * SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE. */
#include "qsound.h"

#include <stdlib.h>
#include <string.h>

/* DSP ROM sample map */
enum {
    DATA_PAN_TAB = 0x110,
    DATA_ADPCM_TAB = 0x9dc,
    DATA_FILTER_TAB = 0xd53, /* dual filter mode, 5 tables * 95 taps each */
    DATA_FILTER_TAB2 = 0xf2e, /* overlapping data (95+15+95) */

    STATE_BOOT = 0x000,
    STATE_INIT1 = 0x288,
    STATE_INIT2 = 0x61a,
    STATE_REFRESH1 = 0x039,
    STATE_REFRESH2 = 0x04f,
    STATE_NORMAL1 = 0x314,
    STATE_NORMAL2 = 0x6b2
};

enum {
    PAN_TABLE_DRY = 0,
    PAN_TABLE_WET = 98,
    PAN_TABLE_CH_OFFSET = 196,
    FILTER_ENTRY_SIZE = 95,
    DELAY_BASE_OFFSET = 0x554,
    DELAY_BASE_OFFSET2 = 0x53c
};

static int32_t Shl(int32_t x, int n) { return (int32_t)((uint32_t)x << n); }

static int32_t Clamp(int32_t x, int32_t lo, int32_t hi) {
    return x < lo ? lo : x > hi ? hi : x;
}

static uint16_t ReadDspRom(const QSound* q, uint16_t addr) {
    return q->dsp_rom[addr & 0xfff];
}

static int16_t ReadSample(const QSound* q, uint16_t bank, uint16_t address) {
    uint32_t rom_addr;

    bank &= 0x7fff;
    rom_addr = ((uint32_t)bank << 16) | address;
    /* bit0-7 is tied to ground */
    return (int16_t)(q->samples[rom_addr & q->samples_mask] << 8);
}

static void InitRegisterMap(QSound* q) {
    int i;

    memset(q->register_map, 0, sizeof(q->register_map));

    /* PCM registers */
    for (i = 0; i < 16; i++) {
        /* Bank applies to the next channel */
        q->register_map[(i << 3) + 0] = &q->voice[(i + 1) % 16].bank;
        /* Current sample position and start position. */
        q->register_map[(i << 3) + 1] = (uint16_t*)&q->voice[i].addr;
        /* 4.12 fixed point decimal. */
        q->register_map[(i << 3) + 2] = &q->voice[i].rate;
        q->register_map[(i << 3) + 3] = &q->voice[i].phase;
        q->register_map[(i << 3) + 4] = (uint16_t*)&q->voice[i].loop_len;
        q->register_map[(i << 3) + 5] = (uint16_t*)&q->voice[i].end_addr;
        q->register_map[(i << 3) + 6] = (uint16_t*)&q->voice[i].volume;
        q->register_map[(i << 3) + 7] = NULL; /* unused */
        q->register_map[i + 0x80] = &q->voice_pan[i];
        q->register_map[i + 0xba] = (uint16_t*)&q->voice[i].echo;
    }

    /* ADPCM registers */
    for (i = 0; i < 3; i++) {
        /* ADPCM sample rate is fixed to 8khz. (one channel is updated every
         * third sample) */
        q->register_map[(i << 2) + 0xca] = &q->adpcm[i].start_addr;
        q->register_map[(i << 2) + 0xcb] = &q->adpcm[i].end_addr;
        q->register_map[(i << 2) + 0xcc] = &q->adpcm[i].bank;
        q->register_map[(i << 2) + 0xcd] = (uint16_t*)&q->adpcm[i].volume;
        /* non-zero to start ADPCM playback */
        q->register_map[i + 0xd6] = &q->adpcm[i].flag;
        q->register_map[i + 0x90] = &q->voice_pan[16 + i];
    }

    /* QSound registers */
    q->register_map[0x93] = (uint16_t*)&q->echo.feedback;
    q->register_map[0xd9] = &q->echo.end_pos;
    q->register_map[0xe2] = &q->delay_update; /* non-zero to update delays */
    q->register_map[0xe3] = &q->next_state;
    for (i = 0; i < 2; i++) { /* left, right */
        /* Wet */
        q->register_map[(i << 1) + 0xda] = &q->filter[i].table_pos;
        q->register_map[(i << 1) + 0xde] = (uint16_t*)&q->wet[i].delay;
        q->register_map[(i << 1) + 0xe4] = (uint16_t*)&q->wet[i].volume;
        /* Dry */
        q->register_map[(i << 1) + 0xdb] = &q->alt_filter[i].table_pos;
        q->register_map[(i << 1) + 0xdf] = (uint16_t*)&q->dry[i].delay;
        q->register_map[(i << 1) + 0xe5] = (uint16_t*)&q->dry[i].volume;
    }
}

void QSoundInit(QSound* q, const uint8_t* samples, uint32_t samples_size,
                const uint16_t* dsp_rom) {
    memset(q, 0, sizeof(*q));
    q->samples = samples;
    q->samples_mask = samples_size - 1;
    q->dsp_rom = dsp_rom;
    InitRegisterMap(q);
    QSoundReset(q);
}

void QSoundReset(QSound* q) {
    q->ready_flag = 0;
    q->out[0] = q->out[1] = 0;
    q->state = STATE_BOOT;
    q->state_counter = 0;
}

static void WriteData(QSound* q, uint8_t address, uint16_t data) {
    uint16_t* destination = q->register_map[address];

    if (destination) {
        *destination = data;
    }
    q->ready_flag = 0;
}

void QSoundWrite(QSound* q, int offset, uint8_t data) {
    switch (offset) {
    case 0:
        q->data_latch = (q->data_latch & 0x00ff) | (data << 8);
        break;
    case 1:
        q->data_latch = (q->data_latch & 0xff00) | data;
        break;
    case 2:
        WriteData(q, data, q->data_latch);
        break;
    default:
        break;
    }
}

uint8_t QSoundRead(const QSound* q) {
    /* ready bit (0x00 = busy, 0x80 == ready) */
    return (uint8_t)q->ready_flag;
}

/* Initialization routine */
static void StateInit(QSound* q) {
    int mode = (q->state == STATE_INIT2) ? 1 : 0;
    int i;

    /* we're busy for 4 samples, including the filter refresh. */
    if (q->state_counter >= 2) {
        q->state_counter = 0;
        q->state = q->next_state;
        return;
    } else if (q->state_counter == 1) {
        q->state_counter++;
        return;
    }

    memset(q->voice, 0, sizeof(q->voice));
    memset(q->adpcm, 0, sizeof(q->adpcm));
    memset(q->filter, 0, sizeof(q->filter));
    memset(q->alt_filter, 0, sizeof(q->alt_filter));
    memset(q->wet, 0, sizeof(q->wet));
    memset(q->dry, 0, sizeof(q->dry));
    memset(&q->echo, 0, sizeof(q->echo));

    for (i = 0; i < 19; i++) {
        q->voice_pan[i] = DATA_PAN_TAB + 0x10;
        q->voice_output[i] = 0;
    }

    for (i = 0; i < 16; i++) {
        q->voice[i].bank = 0x8000;
    }
    for (i = 0; i < 3; i++) {
        q->adpcm[i].bank = 0x8000;
    }

    if (mode == 0) {
        /* mode 1 */
        q->wet[0].delay = 0;
        q->dry[0].delay = 46;
        q->wet[1].delay = 0;
        q->dry[1].delay = 48;
        q->filter[0].table_pos = DATA_FILTER_TAB + (FILTER_ENTRY_SIZE * 1);
        q->filter[1].table_pos = DATA_FILTER_TAB + (FILTER_ENTRY_SIZE * 2);
        q->echo.end_pos = DELAY_BASE_OFFSET + 6;
        q->next_state = STATE_REFRESH1;
    } else {
        /* mode 2 */
        q->wet[0].delay = 1;
        q->dry[0].delay = 0;
        q->wet[1].delay = 0;
        q->dry[1].delay = 0;
        q->filter[0].table_pos = 0xf73;
        q->filter[1].table_pos = 0xfa4;
        q->alt_filter[0].table_pos = 0xf73;
        q->alt_filter[1].table_pos = 0xfa4;
        q->echo.end_pos = DELAY_BASE_OFFSET2 + 6;
        q->next_state = STATE_REFRESH2;
    }

    q->wet[0].volume = 0x3fff;
    q->dry[0].volume = 0x3fff;
    q->wet[1].volume = 0x3fff;
    q->dry[1].volume = 0x3fff;

    q->delay_update = 1;
    q->ready_flag = 0;
    q->state_counter = 1;
}

/* Updates filter parameters for mode 1 */
static void StateRefreshFilter1(QSound* q) {
    int ch, i;

    for (ch = 0; ch < 2; ch++) {
        q->filter[ch].delay_pos = 0;
        q->filter[ch].tap_count = 95;

        for (i = 0; i < 95; i++) {
            q->filter[ch].taps[i] =
                (int16_t)ReadDspRom(q, q->filter[ch].table_pos + i);
        }
    }

    q->state = q->next_state = STATE_NORMAL1;
}

/* Updates filter parameters for mode 2 */
static void StateRefreshFilter2(QSound* q) {
    int ch, i;

    for (ch = 0; ch < 2; ch++) {
        q->filter[ch].delay_pos = 0;
        q->filter[ch].tap_count = 45;

        for (i = 0; i < 45; i++) {
            q->filter[ch].taps[i] =
                (int16_t)ReadDspRom(q, q->filter[ch].table_pos + i);
        }

        q->alt_filter[ch].delay_pos = 0;
        q->alt_filter[ch].tap_count = 44;

        for (i = 0; i < 44; i++) {
            q->alt_filter[ch].taps[i] =
                (int16_t)ReadDspRom(q, q->alt_filter[ch].table_pos + i);
        }
    }

    q->state = q->next_state = STATE_NORMAL2;
}

/* Updates a PCM voice. There are 16 voices, each are updated every sample
 * with full rate and volume control. */
static int16_t VoiceUpdate(const QSound* q, QSoundVoice* v,
                           int32_t* echo_out) {
    /* Read sample from rom and apply volume */
    const int16_t output =
        (int16_t)((v->volume * ReadSample(q, v->bank, (uint16_t)v->addr)) >>
                  14);
    int32_t new_phase;

    *echo_out = (int32_t)((uint32_t)*echo_out +
                          ((uint32_t)(output * v->echo) << 2));

    /* Add delta to the phase and loop back if required */
    new_phase = (int32_t)((uint32_t)v->rate +
                          (uint32_t)(Shl(v->addr, 12) | (v->phase >> 4)));

    if ((new_phase >> 12) >= v->end_addr) {
        new_phase -= Shl(v->loop_len, 12);
    }

    new_phase = Clamp(new_phase, -0x8000000, 0x7FFFFFF);
    v->addr = (int16_t)(new_phase >> 12);
    v->phase = (uint16_t)(Shl(new_phase, 4) & 0xffff);

    return output;
}

/* Updates an ADPCM voice. There are 3 voices, one is updated every sample
 * (effectively making the ADPCM rate 1/3 of the master sample rate), and
 * volume is set when starting samples only.
 * The ADPCM algorithm is supposedly similar to Yamaha ADPCM. It also seems
 * like Capcom never used it, so this was not emulated in the earlier QSound
 * emulators. */
static int16_t AdpcmUpdate(const QSound* q, QSoundAdpcm* a,
                           int16_t curr_sample, int nibble) {
    int8_t step;
    int32_t delta;

    if (!nibble) {
        /* Mute voice when it reaches the end address. */
        if (a->cur_addr == a->end_addr) {
            a->cur_vol = 0;
        }

        /* Playback start flag */
        if (a->flag) {
            curr_sample = 0;
            a->flag = 0;
            a->step_size = 10;
            a->cur_vol = a->volume;
            a->cur_addr = a->start_addr;
        }

        /* get top nibble */
        step = (int8_t)(ReadSample(q, a->bank, a->cur_addr) >> 8);
    } else {
        /* get bottom nibble */
        step = (int8_t)(ReadSample(q, a->bank, a->cur_addr++) >> 4);
    }

    /* shift with sign extend */
    step >>= 4;

    /* delta = (0.5 + abs(step)) * m_step_size */
    delta = ((1 + abs(step << 1)) * a->step_size) >> 1;
    if (step <= 0) {
        delta = -delta;
    }
    delta += curr_sample;
    delta = Clamp(delta, -32768, 32767);

    a->step_size = (int16_t)(
        (ReadDspRom(q, (uint16_t)(DATA_ADPCM_TAB + 8 + step)) * a->step_size) >>
        6);
    a->step_size = (int16_t)Clamp(a->step_size, 1, 2000);

    return (int16_t)((delta * a->cur_vol) >> 16);
}

/* The echo effect is pretty simple. A moving average filter is used on
 * the output from the delay line to smooth samples over time. */
static int16_t EchoApply(QSoundEcho* e, int32_t input) {
    /* get average of last 2 samples from the delay line */
    int32_t old_sample = e->delay_line[e->delay_pos];
    const int32_t last_sample = e->last_sample;
    int32_t new_sample;

    e->last_sample = (int16_t)old_sample;
    old_sample = (old_sample + last_sample) >> 1;

    /* add current sample to the delay line */
    new_sample = (int32_t)((uint32_t)input +
                           ((uint32_t)(old_sample * e->feedback) << 2));
    e->delay_line[e->delay_pos++] = (int16_t)(new_sample >> 16);

    if (e->delay_pos >= e->length) {
        e->delay_pos = 0;
    }

    return (int16_t)old_sample;
}

/* Apply the FIR filter used as the Q1 transfer function */
static int32_t FirApply(QSoundFir* f, int16_t input) {
    uint32_t output = 0;
    int tap = 0;

    for (; tap < (f->tap_count - 1); tap++) {
        output -= (uint32_t)(f->taps[tap] * f->delay_line[f->delay_pos++]) << 2;

        if (f->delay_pos >= f->tap_count - 1) {
            f->delay_pos = 0;
        }
    }

    output -= (uint32_t)(f->taps[tap] * input) << 2;

    f->delay_line[f->delay_pos++] = input;
    if (f->delay_pos >= f->tap_count - 1) {
        f->delay_pos = 0;
    }

    return (int32_t)output;
}

/* Apply delay line and component volume */
static int32_t DelayApply(QSoundDelay* d, const int32_t input) {
    int32_t output;

    d->delay_line[d->write_pos++] = (int16_t)(input >> 16);
    if (d->write_pos >= 51) {
        d->write_pos = 0;
    }

    output = d->delay_line[d->read_pos++] * d->volume;
    if (d->read_pos >= 51) {
        d->read_pos = 0;
    }

    return output;
}

/* Update the delay read position to match new delay length */
static void DelayUpdate(QSoundDelay* d) {
    const int16_t new_read_pos = (int16_t)((d->write_pos - d->delay) % 51);

    if (new_read_pos < 0) {
        d->read_pos = new_read_pos + 51;
    } else {
        d->read_pos = new_read_pos;
    }
}

/* Process a sample update */
static void StateNormalUpdate(QSound* q) {
    int32_t echo_input = 0;
    int16_t echo_output;
    int adpcm_voice;
    int ch, i;

    q->ready_flag = 0x80;

    /* recalculate echo length */
    if (q->state == STATE_NORMAL2) {
        q->echo.length = (int16_t)(q->echo.end_pos - DELAY_BASE_OFFSET2);
    } else {
        q->echo.length = (int16_t)(q->echo.end_pos - DELAY_BASE_OFFSET);
    }

    q->echo.length = (int16_t)Clamp(q->echo.length, 0, 1024);

    /* update PCM voices */
    for (i = 0; i < 16; i++) {
        q->voice_output[i] = VoiceUpdate(q, &q->voice[i], &echo_input);
    }

    /* update ADPCM voices (one every third sample) */
    adpcm_voice = q->state_counter % 3;
    q->voice_output[16 + adpcm_voice] =
        AdpcmUpdate(q, &q->adpcm[adpcm_voice], q->voice_output[16 + adpcm_voice],
                    q->state_counter / 3);

    echo_output = EchoApply(&q->echo, echo_input);

    /* now, we do the magic stuff */
    for (ch = 0; ch < 2; ch++) {
        /* Echo is output on the unfiltered component of the left channel and
         * the filtered component of the right channel. */
        uint32_t wet_sum = (ch == 1) ? (uint32_t)Shl(echo_output, 14) : 0;
        uint32_t dry_sum = (ch == 0) ? (uint32_t)Shl(echo_output, 14) : 0;
        int32_t wet, dry, output;

        for (i = 0; i < 19; i++) {
            uint16_t pan_index =
                (uint16_t)(q->voice_pan[i] + (ch * PAN_TABLE_CH_OFFSET));

            /* Apply different volume tables on the dry and wet inputs. */
            dry_sum -= (uint32_t)(q->voice_output[i] *
                                  (int16_t)ReadDspRom(
                                      q, (uint16_t)(pan_index + PAN_TABLE_DRY)));
            wet_sum -= (uint32_t)(q->voice_output[i] *
                                  (int16_t)ReadDspRom(
                                      q, (uint16_t)(pan_index + PAN_TABLE_WET)));
        }
        /* Saturate accumulated voices */
        dry = Shl(Clamp((int32_t)dry_sum, -0x1fffffff, 0x1fffffff), 2);
        wet = Shl(Clamp((int32_t)wet_sum, -0x1fffffff, 0x1fffffff), 2);

        /* Apply FIR filter on 'wet' input */
        wet = FirApply(&q->filter[ch], (int16_t)(wet >> 16));

        /* in mode 2, we do this on the 'dry' input too */
        if (q->state == STATE_NORMAL2) {
            dry = FirApply(&q->alt_filter[ch], (int16_t)(dry >> 16));
        }

        /* output goes through a delay line and attenuation */
        output = (int32_t)((uint32_t)DelayApply(&q->wet[ch], wet) +
                           (uint32_t)DelayApply(&q->dry[ch], dry));

        /* DSP round function */
        output = (int32_t)(((uint32_t)output + 0x2000) & ~0x3fffu);
        q->out[ch] = (int16_t)Clamp(output >> 14, -0x7fff, 0x7fff);

        if (q->delay_update) {
            DelayUpdate(&q->wet[ch]);
            DelayUpdate(&q->dry[ch]);
        }
    }

    q->delay_update = 0;

    /* after 6 samples, the next state is executed. */
    q->state_counter++;
    if (q->state_counter > 5) {
        q->state_counter = 0;
        q->state = q->next_state;
    }
}

void QSoundUpdate(QSound* q, int16_t out[2]) {
    switch (q->state) {
    default:
    case STATE_INIT1:
    case STATE_INIT2:
        StateInit(q);
        break;
    case STATE_REFRESH1:
        StateRefreshFilter1(q);
        break;
    case STATE_REFRESH2:
        StateRefreshFilter2(q);
        break;
    case STATE_NORMAL1:
    case STATE_NORMAL2:
        StateNormalUpdate(q);
        break;
    }
    out[0] = q->out[0];
    out[1] = q->out[1];
}
