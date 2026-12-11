/* Save and load a state to a file: the save/load hotkeys (frame.c) and the test
 * switches (testmode.c). Both run at the frame wait, where the game is
 * always suspended at the same point (savestate.c). */
#include <stdio.h>

#include <SDL3/SDL.h>

#include "port.h"

static PortSaveState* file_state;
static PortSaveState* backup;

const char* PortStateSlotPath(void) {
    static char* path;
    if (path == NULL) {
        char* pref = SDL_GetPrefPath("", "tgm");
        if (pref == NULL || SDL_asprintf(&path, "%sstate1.tgmstate", pref) < 0) {
            path = NULL;
        }
        SDL_free(pref);
    }
    return path;
}

static PortSaveState* FileState(void) {
    if (file_state == NULL) {
        file_state = PortStateCreate(PORT_STATE_VRAM_CPU, 1, 1);
    }
    return file_state;
}

int PortStateSlotSave(const char* path) {
    PortSaveState* st = FileState();
    if (st == NULL || path == NULL) {
        SDL_SetError("no state file");
        return -1;
    }
    if (PortStateSave(st, NULL) != 0) {
        SDL_SetError("the state could not be captured");
        return -1;
    }
    return PortStateWriteFile(st, path);
}

int PortStateSlotLoad(const char* path) {
    PortSaveState* st = FileState();
    if (st == NULL || path == NULL) {
        SDL_SetError("no state file");
        return -1;
    }
    if (PortStateReadFile(st, path) != 0) {
        return -1;
    }
    if (backup == NULL) {
        backup = PortStateCreate(PORT_STATE_VRAM_GPU, 1, 1);
    }
    if (backup == NULL || PortStateSave(backup, NULL) != 0) {
        SDL_SetError("the running state could not be kept");
        return -1;
    }
    if (PortStateLoad(st, NULL) != 0) {
        PortStateLoad(backup, NULL);
        SDL_SetError("the state could not be restored");
        return -1;
    }
    return 0;
}
