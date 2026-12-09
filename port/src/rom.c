/* Finds and loads the user's ROM set. The port ships no game data.
 *
 * The set is a folder, a .zip or a .7z. It is taken from the command line,
 * else from the settings file written by an earlier run, else from a dialog.
 * A path that loads is remembered; a remembered path that stops working is
 * asked for again.
 *
 * The board BIOS (its kanji font draws the Japanese demo text) is looked for
 * in the set, then, as MAME keeps it, in coh3002c.zip, coh3002c.7z or a
 * coh3002c folder next to the set. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <SDL3/SDL.h>

#include "port.h"

#define ROM_SIZE 0x400000
#define BIOS_SIZE 0x80000

static const char* const FIXED_ROM = "ate-05m.3h";
static const char* const BANK_ROM = "ate-06m.4h";
static const char* const COUNTRY_ROM = "atej_04.2h";
static const char* const BIOS_ROM = "m534002c-59.ic353";
static const char* const BIOS_SETS[] = {
    "coh3002c.zip",
    "coh3002c.7z",
    "coh3002c",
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

static unsigned char* read_bios(const char* set) {
    char parent[2048];
    char path[2048];
    size_t size = 0, n;
    unsigned char* bios = read_file(set, BIOS_ROM, &size);
    int i;

    if (bios && size == BIOS_SIZE) {
        return bios;
    }
    free(bios);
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
    for (i = 0; i < (int)(sizeof(BIOS_SETS) / sizeof(BIOS_SETS[0])); i++) {
        snprintf(path, sizeof(path), "%s%s", parent, BIOS_SETS[i]);
        size = 0;
        bios = read_file(path, BIOS_ROM, &size);
        if (bios && size == BIOS_SIZE) {
            return bios;
        }
        free(bios);
    }
    return NULL;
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
    PortHwInit(fixed, bank, 1, country, country_size);
    PortKanjiSetBios(bios);
    PortSoundLoad(fixed);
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
