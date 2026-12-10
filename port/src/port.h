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

/* Vertical blanks since the start: the test mode's frame numbers. */
long PortVBlanks(void);

/* Works around arcade code that depends on PlayStation memory (quirks.c). */
void PortQuirksInit(void);

int game_main(void);

#endif
