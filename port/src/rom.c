/* Finds and loads the user's ROM set. The port ships no game data.
 *
 * The set is a folder, a .zip or a .7z. It is taken from the command line,
 * else from the settings file written by an earlier run, else from a dialog.
 * A path that loads is remembered; a remembered path that stops working is
 * asked for again.
 *
 * The board BIOS (its kanji font draws the Japanese demo text) is looked for
 * in the set, then, as MAME keeps it, in coh3002c.zip, coh3002c.7z or a
 * coh3002c folder next to the set.
 *
 * The sound board's ROMs give the music: the Z80 program and the sample ROM
 * from the set, and the QSound chip's own ROM from the set or MAME's
 * qsound.zip (or .7z, or folder) next to it. Without them the game still
 * runs, with sound effects only. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <SDL3/SDL.h>

#include "port.h"
#include "bindings.h"

#define ROM_SIZE 0x400000
#define BIOS_SIZE 0x80000
#define MUSIC_PROGRAM_SIZE 0x20000
#define MUSIC_SAMPLE_SIZE 0x400000
#define QSOUND_DSP_SIZE 0x2000

static const char* const FIXED_ROM = "ate-05m.3h";
static const char* const BANK_ROM = "ate-06m.4h";
static const char* const COUNTRY_ROM = "atej_04.2h";
static const char* const BIOS_ROM = "m534002c-59.ic353";
static const char* const BIOS_SETS[] = {
    "coh3002c.zip",
    "coh3002c.7z",
    "coh3002c",
};
static const char* const MUSIC_PROGRAM_ROM = "ate_02.2e";
static const char* const MUSIC_SAMPLE_ROM = "ate-01m.3a";
static const char* const QSOUND_DSP_ROM = "dl-1425.bin";
static const char* const QSOUND_SETS[] = {
    "qsound.zip",
    "qsound.7z",
    "qsound",
};

enum { LOADED, NO_GAME, NO_BIOS };

static unsigned char* read_file(const char* src, const char* name,
                                size_t* size) {
    char path[2048];
    size_t n = 0;
    unsigned char* data;
    void* loaded;

    if (PortArchiveKind(src)) {
        return PortArchiveRead(src, name, size);
    }
    snprintf(path, sizeof(path), "%s/%s", src, name);
    loaded = SDL_LoadFile(path, &n);
    if (!loaded) {
        return NULL;
    }
    data = malloc(n ? n : 1);
    if (data) {
        memcpy(data, loaded, n);
        *size = n;
    }
    SDL_free(loaded);
    return data;
}

/* Reads one file from the set, else from the first of the parent sets next
 * to it that has it (MAME keeps BIOS and device ROMs in sets of their own).
 * A file shorter than min_size counts as missing. */
static unsigned char* read_beside(const char* set, const char* const* parents,
                                  int parent_count, const char* name,
                                  size_t min_size, size_t* size) {
    char parent[2048];
    char path[2048];
    size_t n;
    unsigned char* data = read_file(set, name, size);
    int i;

    if (data && *size >= min_size) {
        return data;
    }
    free(data);
    snprintf(parent, sizeof(parent), "%s", set);
    n = strlen(parent);
    while (n > 1 && (parent[n - 1] == '/' || parent[n - 1] == '\\')) {
        parent[--n] = 0;
    }
    while (n > 0 && parent[n - 1] != '/' && parent[n - 1] != '\\') {
        parent[--n] = 0;
    }
    if (n == 0) {
        snprintf(parent, sizeof(parent), "./");
    }
    for (i = 0; i < parent_count; i++) {
        snprintf(path, sizeof(path), "%s%s", parent, parents[i]);
        *size = 0;
        data = read_file(path, name, size);
        if (data && *size >= min_size) {
            return data;
        }
        free(data);
    }
    return NULL;
}

static unsigned char* read_bios(const char* set) {
    size_t size = 0;
    unsigned char* bios =
        read_beside(set, BIOS_SETS, 3, BIOS_ROM, BIOS_SIZE, &size);

    if (bios && size != BIOS_SIZE) {
        free(bios);
        bios = NULL;
    }
    return bios;
}

/* The sound board's ROMs. A missing one is not fatal: the game runs
 * without music and says which file it lacked. */
static void load_music(const char* dir) {
    size_t program_size = 0, samples_size = 0, dsp_size = 0;
    unsigned char* program = read_file(dir, MUSIC_PROGRAM_ROM, &program_size);
    unsigned char* samples = read_file(dir, MUSIC_SAMPLE_ROM, &samples_size);
    unsigned char* dsp = read_beside(dir, QSOUND_SETS, 3, QSOUND_DSP_ROM,
                                     QSOUND_DSP_SIZE, &dsp_size);

    if (program && program_size < MUSIC_PROGRAM_SIZE) {
        free(program);
        program = NULL;
    }
    if (samples && samples_size != MUSIC_SAMPLE_SIZE) {
        free(samples);
        samples = NULL;
    }
    if (!program) {
        fprintf(stderr, "[music] %s is missing from the ROM set; no music\n",
                MUSIC_PROGRAM_ROM);
    }
    if (!samples) {
        fprintf(stderr, "[music] %s is missing from the ROM set; no music\n",
                MUSIC_SAMPLE_ROM);
    }
    if (!dsp) {
        fprintf(stderr,
                "[music] %s is missing (it is in the set or in MAME's "
                "qsound.zip next to it); no music\n",
                QSOUND_DSP_ROM);
    }
    if (!program || !samples || !dsp) {
        free(program);
        free(samples);
        free(dsp);
        return;
    }
    PortMusicLoad(program, samples, dsp);
}

static int load_from(const char* dir) {
    size_t fixed_size = 0, bank_size = 0, country_size = 0;
    unsigned char* fixed = read_file(dir, FIXED_ROM, &fixed_size);
    unsigned char* bank = read_file(dir, BANK_ROM, &bank_size);
    unsigned char* country = read_file(dir, COUNTRY_ROM, &country_size);
    unsigned char* bios;

    if (!fixed || !bank || !country || fixed_size != ROM_SIZE ||
        bank_size != ROM_SIZE) {
        free(fixed);
        free(bank);
        free(country);
        return NO_GAME;
    }
    bios = read_bios(dir);
    if (!bios) {
        free(fixed);
        free(bank);
        free(country);
        return NO_BIOS;
    }
    BindingsLoadArt(fixed, bank, bank_size);
    PortHwInit(fixed, bank, 1, country, country_size);
    PortKanjiSetBios(bios);
    PortSoundLoad(fixed);
    load_music(dir);
    free(fixed);
    free(country);
    return LOADED;
}

static const char* const MISSING_BIOS =
    "The board BIOS m534002c-59.ic353 is missing. Put it in the ROM set, "
    "or keep MAME's coh3002c.zip (or .7z, or a coh3002c folder) next to "
    "the set.";

static char* settings_path(void) {
    char* pref = SDL_GetPrefPath("", "tgm");
    char* path = NULL;

    if (pref) {
        SDL_asprintf(&path, "%srom_path.txt", pref);
        SDL_free(pref);
    }
    return path;
}

static char* remembered_dir(void) {
    char* path = settings_path();
    char* text;
    size_t n;

    if (!path) {
        return NULL;
    }
    text = SDL_LoadFile(path, &n);
    SDL_free(path);
    if (text) {
        while (n > 0 && (text[n - 1] == '\n' || text[n - 1] == '\r')) {
            text[--n] = 0;
        }
    }
    return text;
}

static void remember_dir(const char* dir) {
    char* path = settings_path();

    if (path) {
        SDL_SaveFile(path, dir, strlen(dir));
        SDL_free(path);
    }
}

static char* picked_dir;
static int pick_done;

static void SDLCALL on_pick(void* userdata, const char* const* list,
                            int filter) {
    (void)userdata;
    (void)filter;
    if (list && list[0]) {
        picked_dir = SDL_strdup(list[0]);
    }
    pick_done = 1;
}

static const SDL_DialogFileFilter ARCHIVE_FILTERS[] = {
    {"ROM archive (zip, 7z)", "zip;7z"},
};

static char* ask_for_dir(void) {
    static const SDL_MessageBoxButtonData buttons[] = {
        {SDL_MESSAGEBOX_BUTTON_ESCAPEKEY_DEFAULT, 0, "Quit"},
        {0, 2, "Choose folder"},
        {SDL_MESSAGEBOX_BUTTON_RETURNKEY_DEFAULT, 1, "Choose zip or 7z"},
    };
    SDL_MessageBoxData box;
    SDL_Event ev;
    int choice = 0;

    if (!SDL_Init(SDL_INIT_VIDEO)) {
        return NULL;
    }
    SDL_zero(box);
    box.flags = SDL_MESSAGEBOX_INFORMATION;
    box.title = "ROM set needed";
    box.message = "Choose your own dump of the game: a MAME-style .zip or "
                  ".7z, or a folder,\nholding ate-05m.3h, ate-06m.4h and "
                  "atej_04.2h.\nThe board BIOS m534002c-59.ic353 must be in "
                  "it too, or in coh3002c.zip next to it.";
    box.numbuttons = 3;
    box.buttons = buttons;
    if (!SDL_ShowMessageBox(&box, &choice) || choice == 0) {
        return NULL;
    }
    picked_dir = NULL;
    pick_done = 0;
    if (choice == 1) {
        SDL_ShowOpenFileDialog(
            on_pick, NULL, NULL, ARCHIVE_FILTERS, 1, NULL, false);
    } else {
        SDL_ShowOpenFolderDialog(on_pick, NULL, NULL, NULL, false);
    }
    while (!pick_done) {
        while (SDL_PollEvent(&ev)) {
        }
        SDL_Delay(10);
    }
    return picked_dir;
}

int PortRomLoad(const char* arg) {
    char* dir;

    if (arg) {
        switch (load_from(arg)) {
        case LOADED:
            remember_dir(arg);
            return 0;
        case NO_BIOS:
            fprintf(stderr, "%s\n", MISSING_BIOS);
            return -1;
        default:
            fprintf(stderr, "No ROM set in %s (need %s, %s, %s)\n", arg,
                    FIXED_ROM, BANK_ROM, COUNTRY_ROM);
            return -1;
        }
    }
    dir = remembered_dir();
    if (dir && load_from(dir) == LOADED) {
        SDL_free(dir);
        return 0;
    }
    SDL_free(dir);
    for (;;) {
        dir = ask_for_dir();
        if (!dir) {
            return -1;
        }
        switch (load_from(dir)) {
        case LOADED:
            remember_dir(dir);
            SDL_free(dir);
            return 0;
        case NO_BIOS:
            SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "BIOS not found",
                                     MISSING_BIOS, NULL);
            break;
        default:
            SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "ROM set not found",
                                     "The three ROM files are not in there. "
                                     "Choose again.",
                                     NULL);
            break;
        }
        SDL_free(dir);
    }
}
