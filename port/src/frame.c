/* Frame pacing. The arcade game never calls VSync: its vertical-blank handler
 * (func_80041A68) counts frames in D_80172358 from an interrupt, and the main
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
#include <stdlib.h>

#include <SDL3/SDL.h>

#include <psyz.h>
#include <libetc.h>
#include <libgpu.h>

/* MAME's rate for the PlayStation GPU in NTSC non-interlaced mode with the
 * ZN board's 53.693175 MHz video clock: 53693175 / (3412.5 * 263). */
#define ARCADE_FRAME_RATE 59.8260978565

#define TITLE "Tetris: The Grand Master"

extern volatile unsigned short D_80172358;

void PortFrameInit(void) {
    Psyz_VideoSetFrameRate(ARCADE_FRAME_RATE);
    Psyz_SetTitle(TITLE);
}

/* Tab toggles fast-forward: the frame limiter is switched off, so the game
 * runs as fast as the host can draw. */
static void CheckFastForward(void) {
    static int was_down;
    static int fast;
    static PsyzVsyncMode normal_mode;
    const bool* keys = SDL_GetKeyboardState(NULL);
    int down = keys != NULL && keys[SDL_SCANCODE_TAB];
    if (down && !was_down) {
        fast = !fast;
        if (fast) {
            normal_mode = Psyz_VideoGetVsyncMode();
            Psyz_VideoSetVsyncMode(PSYZ_VSYNC_LIMITLESS);
            Psyz_SetTitle(TITLE " (fast forward)");
        } else {
            Psyz_VideoSetVsyncMode(normal_mode);
            Psyz_SetTitle(TITLE);
        }
    }
    was_down = down;
}

int PortDrawSync(int mode) {
    static int last = -1;
    static int after_blank;
    int count;
    if (mode == 0) {
        return DrawSync(0);
    }
    count = D_80172358;
    if (after_blank) {
        after_blank = 0;
    } else if (count == 0 || count == last) {
        after_blank = 1;
        VSync(0);
        if (Psyz_QuitRequested()) {
            exit(0);
        }
        CheckFastForward();
    }
    last = D_80172358;
    return DrawSync(mode);
}
