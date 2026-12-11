/* Frame pacing. The arcade game never calls VSync: its vertical-blank handler
 * (VBlank_Handler) counts frames in g_vblank_count from an interrupt, and the main
 * loop spins on DrawSync(1) until the count moves, then clears it. Nothing
 * interrupts the port, so a DrawSync(1) poll is where a frame ends: PsyZ's
 * VSync presents the picture, waits for the frame limiter and delivers the
 * vertical-blank event to the handler.
 *
 * A poll is a wait for the next blank when the count is still 0 (the loop
 * cleared it and no blank has come yet) or has not moved since the previous
 * poll (the loop is waiting past a blank it already saw, which the arcade
 * does when drawing ran late). The poll right after one that delivered a
 * blank is never a wait: once the count moves, the loop asks DrawSync(1)
 * whether drawing has finished and only waits for another blank if it has
 * not, which never happens in the port. Treating that check as a wait gave
 * two blanks per update and ran the game at half speed. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <SDL3/SDL.h>

#include <psyz.h>
#include <libetc.h>
#include <libgpu.h>

#include "port.h"
#include "bindings.h"

/* MAME's rate for the PlayStation GPU in NTSC non-interlaced mode with the
 * ZN board's 53.693175 MHz video clock: 53693175 / (3412.5 * 263). */
#define ARCADE_FRAME_RATE 59.8260978565

/* The frame limiter paces the game, never the display: PsyZ would sync to
 * a monitor near 60 Hz instead, which runs the game at the monitor's rate
 * (60.000 rather than 59.826) and queues finished frames behind its blanks.
 * Measured on a 60 Hz display, the time from present to the screen was
 * 66 ms synced and 6 ms with the limiter (and the short drawable queue PsyZ
 * now asks Metal for). A 60 Hz monitor shows one frame twice about every
 * six seconds instead. */

#define TITLE "Tetris: The Grand Master"

extern volatile unsigned short g_vblank_count;

/* TGM_STATS=1 times every vertical blank and prints a summary at exit: the
 * rate reached, the work per frame (from the end of one blank's wait to
 * the start of the next: the sound board, the game's update and its
 * drawing), and the frames that came late. Blanks are counted from the
 * blank hook (input.c), so the ones the game waits for with its own VSync
 * calls count too. A long frame whose work was short was spent in PsyZ's
 * present or wait. It also prints how long after the host's key event each
 * press was read for the game (input.c). */
#define STATS_BUCKETS 8
#define STATS_WARMUP 120

static int stats;
static Uint64 stats_freq;
static Uint64 stats_start;
static Uint64 last_blank;
static long stats_frames;
static long stats_late;
static double work_sum;
static double work_max;
static double interval_max;
static long interval_max_frame;
static Uint64 steady_start;
static long work_hist[STATS_BUCKETS];

static void PrintStats(void) {
    static const char* const names[STATS_BUCKETS] = {
        "<2ms", "2-4ms", "4-8ms", "8-12ms", "12-16.7ms", "16.7-20ms",
        "20-33ms", ">33ms"};
    double total = (double)(SDL_GetPerformanceCounter() - stats_start) /
                   stats_freq;
    int i;

    if (stats_frames == 0) {
        return;
    }
    fprintf(stderr, "[stats] %ld frames in %.2f s: %.3f fps (target %.3f)\n",
            stats_frames, total, stats_frames / total, ARCADE_FRAME_RATE);
    if (stats_frames > STATS_WARMUP * 2) {
        double steady = (double)(last_blank - steady_start) / stats_freq;

        fprintf(stderr, "[stats] after the first %d frames: %.3f fps\n",
                STATS_WARMUP, (stats_frames - STATS_WARMUP) / steady);
    }
    fprintf(stderr,
            "[stats] work per frame: mean %.2f ms, max %.2f ms; longest "
            "frame %.2f ms (frame %ld); %ld frames over 1.5x the frame "
            "time\n",
            work_sum / stats_frames * 1000, work_max * 1000,
            interval_max * 1000, interval_max_frame, stats_late);
    fprintf(stderr, "[stats] work histogram:");
    for (i = 0; i < STATS_BUCKETS; i++) {
        fprintf(stderr, " %s %ld", names[i], work_hist[i]);
    }
    fprintf(stderr, "\n[stats] music emulation: %.2f ms per frame\n",
            PortMusicSeconds() / stats_frames * 1000);
    PortMusicPrintStats();
    PortInputPrintStats();
}

static void StatsBeforeBlank(void) {
    static const double limits[STATS_BUCKETS - 1] = {
        0.002, 0.004, 0.008, 0.012, 1 / 60.0, 0.020, 1 / 30.0};
    Uint64 now = SDL_GetPerformanceCounter();
    double work;
    int i;

    if (last_blank == 0) {
        return;
    }
    work = (double)(now - last_blank) / stats_freq;
    work_sum += work;
    if (work > work_max) {
        work_max = work;
    }
    for (i = 0; i < STATS_BUCKETS - 1 && work >= limits[i]; i++) {
    }
    work_hist[i]++;
}

void PortStatsVBlank(void) {
    Uint64 now = SDL_GetPerformanceCounter();

    if (!stats) {
        return;
    }
    if (last_blank == 0) {
        stats_start = now;
    } else {
        double interval = (double)(now - last_blank) / stats_freq;

        stats_frames++;
        if (interval > interval_max) {
            interval_max = interval;
            interval_max_frame = stats_frames;
        }
        if (stats_frames == STATS_WARMUP) {
            steady_start = now;
        }
        if (interval > 1.5 / ARCADE_FRAME_RATE) {
            stats_late++;
        }
    }
    last_blank = now;
}

void PortFrameInit(void) {
    const char* s = getenv("TGM_STATS");

    Psyz_VideoSetFrameRate(ARCADE_FRAME_RATE);
    Psyz_VideoSetVsyncMode(PSYZ_VSYNC_OFF);
    Psyz_SetTitle(TITLE);
    if (s != NULL && *s && *s != '0') {
        stats = 1;
        stats_freq = SDL_GetPerformanceFrequency();
        atexit(PrintStats);
    }
}

static int fast;
static int message_frames;

static void ShowMessage(const char* text) {
    char* title = NULL;
    if (SDL_asprintf(&title, TITLE " - %s", text) > 0) {
        Psyz_SetTitle(title);
    }
    SDL_free(title);
    fprintf(stderr, "[state] %s\n", text);
    message_frames = 180;
}

void PortRefreshTitle(void) {
    SDL_Scancode key = bindings[TOGGLE_CONTROLS].key[0];
    char title[256];
    SDL_snprintf(title, sizeof title, TITLE "%s   |   %s Controls",
                 fast ? " (fast forward)" : "", key ? SDL_GetScancodeName(key) : "Right-click");
    Psyz_SetTitle(title);
}

/* F5 saves the running state to a file, F7 loads it (stateslot.c). Both
 * act at the frame wait, where a state can be taken. The window title says
 * what happened for a few seconds. */
static void CheckStateKeys(void) {
    static int was_down[2];
    const bool* keys = SDL_GetKeyboardState(NULL);
    int down[2];
    char text[256];

    down[0] = BindingDown(SAVE_STATE, keys);
    down[1] = BindingDown(LOAD_STATE, keys);
    if (down[0] && !was_down[0]) {
        if (PortStateSlotSave(PortStateSlotPath()) == 0) {
            ShowMessage("state saved");
        } else {
            SDL_snprintf(text, sizeof(text), "state not saved: %s",
                         SDL_GetError());
            ShowMessage(text);
        }
    } else if (down[1] && !was_down[1]) {
        if (PortStateSlotLoad(PortStateSlotPath()) == 0) {
            ShowMessage("state loaded");
        } else {
            SDL_snprintf(text, sizeof(text), "state not loaded: %s",
                         SDL_GetError());
            ShowMessage(text);
        }
    }
    was_down[0] = down[0];
    was_down[1] = down[1];
    if (message_frames > 0 && --message_frames == 0) {
        PortRefreshTitle();
    }
}

/* Tab toggles fast-forward: the frame limiter is switched off, so the game
 * runs as fast as the host can draw. */
static void CheckFastForward(void) {
    static int was_down;
    static PsyzVsyncMode normal_mode;
    const bool* keys = SDL_GetKeyboardState(NULL);
    int down = BindingDown(FAST_FORWARD, keys);
    if (down && !was_down) {
        fast = !fast;
        if (fast) {
            normal_mode = Psyz_VideoGetVsyncMode();
            Psyz_VideoSetVsyncMode(PSYZ_VSYNC_LIMITLESS);
        } else {
            Psyz_VideoSetVsyncMode(normal_mode);
        }
        if (message_frames == 0) {
            PortRefreshTitle();
        }
    }
    was_down = down;
}

static int drawsync_last = -1;
static int drawsync_after_blank;

size_t PortFrameStateSize(void) { return sizeof(int) * 2; }

void PortFrameSaveState(void* dst) {
    int vals[2] = {drawsync_last, drawsync_after_blank};
    memcpy(dst, vals, sizeof(vals));
}

void PortFrameLoadState(const void* src) {
    int vals[2];
    memcpy(vals, src, sizeof(vals));
    drawsync_last = vals[0];
    drawsync_after_blank = vals[1];
}

int PortDrawSync(int mode) {
    int count;
    if (mode == 0) {
        return DrawSync(0);
    }
    count = g_vblank_count;
    if (drawsync_after_blank) {
        drawsync_after_blank = 0;
    } else if (count == 0 || count == drawsync_last) {
        if (count == 0) {
            if (!PortRunAheadActive()) {
                if (!PortControlEnabled()) {
                    CheckStateKeys();
                }
                PortTestBeforeBlank();
                PortControlBeforeBlank();
            }
            PortRunAheadBeforeBlank();
        }
        drawsync_after_blank = 1;
        if (stats && !PortRunAheadActive()) {
            StatsBeforeBlank();
        }
        VSync(0);
        if (Psyz_QuitRequested()) {
            exit(0);
        }
        if (!PortRunAheadActive()) {
            CheckFastForward();
        }
    }
    drawsync_last = g_vblank_count;
    return DrawSync(mode);
}
