/* Run-ahead. The game shows the effect of an input two frames after it
 * reads it. After each real frame, at the frame
 * wait, the port saves the state, runs that many frames ahead with the
 * input held, presents the last one's picture and goes back to the saved
 * state. The real frame that follows reads the next input, so a press
 * reaches the screen two frames sooner, as long as the input did not change
 * during the frames run ahead (when it did, the next frame corrects it).
 *
 * Frames run ahead skip the present, the frame limiter, the sound board,
 * the effects' recording and the EEPROM file. The SPU is locked from the
 * audio thread meanwhile, and its state and libsnd's are restored with the
 * rest, so the effects keyed on ahead are not heard.
 *
 *   TGM_RUNAHEAD=n     frames to run ahead (default 2, 0 turns it off)
 *   TGM_PRESENT_LOG=1  print a hash of every picture presented, with the
 *                      frame it was presented after, for latency tests */
#include <stdio.h>
#include <stdlib.h>

#include <psyz.h>
#include <psyz/audio.h>
#include <libgpu.h>

#include "port.h"

static int frames = 2;
static int ahead;
static PortSaveState* state;
static int present_log;

void PortRunAheadInit(void) {
    const char* s = getenv("TGM_RUNAHEAD");
    if (s != NULL && *s) {
        frames = atoi(s);
        if (frames < 0) {
            frames = 0;
        }
    }
    if (PortControlEnabled()) {
        frames = 0;
    }
    s = getenv("TGM_PRESENT_LOG");
    present_log = s != NULL && *s && *s != '0';
}

int PortRunAheadActive(void) { return ahead > 0; }

static unsigned long long PictureHash(void) {
    static u_short pixels[640 * 512];
    unsigned long long h = 0xcbf29ce484222325ull;
    DISPENV d;
    int i, n;

    GetDispEnv(&d);
    n = d.disp.w * d.disp.h;
    if (n <= 0 || n > 640 * 512) {
        return 0;
    }
    StoreImage(&d.disp, (u_long*)pixels);
    DrawSync(0);
    for (i = 0; i < n; i++) {
        h = (h ^ pixels[i]) * 0x100000001b3ull;
    }
    return h;
}

/* Called at every frame wait, just before VSync. */
void PortRunAheadBeforeBlank(void) {
    unsigned long long hash = 0;

    if (ahead > 0) {
        if (--ahead > 0) {
            return;
        }
        if (present_log) {
            hash = PictureHash();
        }
        Psyz_VideoPresent();
        if (PortStateLoad(state, NULL) != 0) {
            fprintf(stderr, "[runahead] restore failed; run-ahead is off\n");
            frames = 0;
        }
        Psyz_AudioUnlock();
        Psyz_VideoSetVSyncSkip(PSYZ_VSYNC_SKIP_PRESENT);
        if (present_log) {
            fprintf(stderr, "[present] %ld %016llx\n", PortVBlanks(), hash);
        }
        return;
    }
    if (frames == 0) {
        if (present_log) {
            fprintf(stderr, "[present] %ld %016llx\n", PortVBlanks(),
                    PictureHash());
        }
        Psyz_VideoSetVSyncSkip(0);
        return;
    }
    if (state == NULL) {
        state = PortStateCreate(PORT_STATE_VRAM_GPU, 2, 0);
        if (state == NULL) {
            fprintf(stderr, "[runahead] no state; run-ahead is off\n");
            frames = 0;
            Psyz_VideoSetVSyncSkip(0);
            return;
        }
    }
    Psyz_AudioLock();
    if (PortStateSave(state, NULL) != 0) {
        Psyz_AudioUnlock();
        fprintf(stderr, "[runahead] save failed; run-ahead is off\n");
        frames = 0;
        Psyz_VideoSetVSyncSkip(0);
        return;
    }
    ahead = frames;
    Psyz_VideoSetVSyncSkip(PSYZ_VSYNC_SKIP_WAIT);
}
