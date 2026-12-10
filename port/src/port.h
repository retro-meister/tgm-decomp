#ifndef PORT_H
#define PORT_H

#include <stddef.h>

void PortHwInit(unsigned char* fixed, unsigned char* banks, int bank_count,
                unsigned char* country, size_t country_size);

/* Loads the ROM set (a folder, a .zip or a .7z), asking for it on first use
 * and remembering it.
 * Returns 0 on success. */
int PortRomLoad(const char* path_from_command_line);

/* 1 for a .zip path, 2 for a .7z path, 0 for anything else. */
int PortArchiveKind(const char* path);

/* Returns a malloc'd copy of one file from an archive, or NULL. */
unsigned char* PortArchiveRead(const char* archive, const char* name,
                               size_t* size);

/* Points the kanji ROM font at the board BIOS, which stays allocated
 * (kanji.c). */
void PortKanjiSetBios(const unsigned char* bios);

/* Copies the effects sample bank out of the ROM's MAIN.BIN (sound.c). */
int PortSoundLoad(const unsigned char* fixed_rom);

/* Opens the audio device, or the TGM_WAV recording (sound.c). */
void PortSoundInit(void);

/* Writes one vertical blank of samples to the TGM_WAV recording. */
void PortSoundVBlank(void);

/* Takes the sound board's ROMs (malloc'd; music.c keeps or frees them):
 * the Z80 program, the QSound sample ROM as dumped (word-swapped) and the
 * QSound DSP's ROM. */
void PortMusicLoad(unsigned char* program, unsigned char* samples,
                   unsigned char* dsp);

enum { MUSIC_DEVICE, MUSIC_WAV, MUSIC_SILENT };

/* Starts the music output: its own audio stream, the TGM_WAV mix, or none. */
void PortMusicInit(int output);

/* Runs the sound board for one vertical blank. */
void PortMusicVBlank(void);

/* Time spent running the sound board so far, for TGM_STATS. */
double PortMusicSeconds(void);

/* Prints the live music output's queue health, for TGM_STATS. */
void PortMusicPrintStats(void);
void PortInputPrintStats(void);

/* Adds the music to frames of effects samples for TGM_WAV. */
void PortMusicMix(short* buf, int frames);

/* Times one vertical blank for TGM_STATS (frame.c). */
void PortStatsVBlank(void);

/* Sets PsyZ's frame limiter to the arcade board's refresh rate. */
void PortFrameInit(void);

/* Test switches from the environment: TGM_FAST, TGM_SHOT, TGM_EXIT, ...
 * (testmode.c). */
void PortTestInit(void);

/* The board's input ports, from the keyboard, gamepads and input scripts
 * (input.c). */
void PortInputInit(void);
unsigned int PortInputControlButton(const char* name);
void PortInputSetControlButtons(unsigned int buttons);

/* Optional localhost lockstep control (control.c). */
int PortControlInit(void);
int PortControlEnabled(void);
void PortControlBeforeBlank(void);

/* Vertical blanks since the start: the test mode's frame numbers. */
long PortVBlanks(void);

/* Works around arcade code that depends on PlayStation memory (quirks.c). */
void PortQuirksInit(void);

/* Save-state subsystem helpers (implemented in each module, coordinated by
 * savestate.c). */
size_t PortThreadStateSize(void);
void PortThreadSaveState(void* dst);
void PortThreadLoadState(const void* src);

size_t PortSchedStateSize(void);
void PortSchedSaveState(void* dst);
void PortSchedLoadState(const void* src);

size_t PortHwStateSize(void);
size_t PortHwRamSaveSize(void);
const unsigned char* PortHwRamSavePtr(void);
void PortHwSaveState(void* dst);
void PortHwLoadState(const void* src);
void PortHwScanRamBounds(size_t* out_min, size_t* out_max,
                         size_t* out_outside_count);

size_t PortModelMaxStateSize(void);
size_t PortModelSaveState(void* dst);
void PortModelLoadState(const void* src);

size_t PortKanjiStateSize(void);
void PortKanjiSaveState(void* dst);
void PortKanjiLoadState(const void* src);

size_t PortMusicStateSize(void);
void PortMusicSaveState(void* dst);
void PortMusicLoadState(const void* src);

size_t PortZnStateSize(void);
void PortZnSaveState(void* dst);
void PortZnLoadState(const void* src);

size_t PortQuirksStateSize(void);
void PortQuirksSaveState(void* dst);
void PortQuirksLoadState(const void* src);

size_t PortInputStateSize(void);
void PortInputSaveState(void* dst);
void PortInputLoadState(const void* src);

size_t PortFrameStateSize(void);
void PortFrameSaveState(void* dst);
void PortFrameLoadState(const void* src);


/* Save-state API (savestate.c) */
typedef struct PortSaveState PortSaveState;

typedef enum {
    PORT_STATE_VRAM_CPU = 0, /* CPU readback/upload (serializable) */
    PORT_STATE_VRAM_GPU = 1, /* GPU-to-GPU copy (run-ahead fast path) */
} PortStateVramMode;

typedef struct {
    double game_globals_us;
    double hw_ram_us;
    double coros_us;
    double port_misc_us;
    double psyz_cpu_us;
    double audio_us;
    double vram_us;
    double total_us;
    size_t game_data_bytes;
    size_t game_bss_bytes;
    size_t hw_ram_bytes;
    size_t coro_stack_bytes;
    int coro_active_count;
    size_t model_arena_bytes;
    size_t audio_bytes;
    size_t vram_bytes;
} PortStateTiming;

typedef struct {
    unsigned long long game_globals;
    unsigned long long hw_ram;
    unsigned long long coros;
    unsigned long long psyz_core;
    unsigned long long music;
    unsigned long long combined;
} PortStateHashes;

/* include_audio: 0 none, 1 the SPU, libsnd and the music board, 2 the SPU
 * and libsnd only (run-ahead, see runahead.c). */
PortSaveState* PortStateCreate(PortStateVramMode vram_mode, int include_audio,
                               int include_spu_ram);
void PortStateDestroy(PortSaveState* st);
int PortStateSave(PortSaveState* st, PortStateTiming* timing);
int PortStateLoad(const PortSaveState* st, PortStateTiming* timing);
void PortStateComputeHashes(PortStateHashes* out);
/* State files (savestate.c). The state must be CPU VRAM with audio and SPU
 * RAM. Return 0, or -1 with SDL_GetError() saying why. */
int PortStateWriteFile(PortSaveState* st, const char* path);
int PortStateReadFile(PortSaveState* st, const char* path);
void PortStatePrintTiming(const char* label, const PortStateTiming* t);

/* State files (stateslot.c): the default slot's path, and saving or
 * loading one at the frame wait. Return 0, or -1 with SDL_GetError(). */
const char* PortStateSlotPath(void);
int PortStateSlotSave(const char* path);
int PortStateSlotLoad(const char* path);

/* Run-ahead (runahead.c). Active while frames run ahead of the real one. */
void PortRunAheadInit(void);
int PortRunAheadActive(void);
void PortRunAheadBeforeBlank(void);

/* Test-mode hook invoked inside PortDrawSync(1) right before VSync(0). */
void PortTestBeforeBlank(void);

int game_main(void);

#endif
