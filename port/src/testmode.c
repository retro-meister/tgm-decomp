/* Switches for testing the port without watching it, read from the
 * environment. Frames are vertical blanks, counted from 1, the same numbers
 * the input scripts use (input.c); a frame's picture is the first one the
 * game puts on screen at or after that blank.
 *
 *   TGM_FAST=1         run without the frame limiter from the start
 *   TGM_SHOT=n,m,...   save those frames as PNG (the displayed area, read
 *                      back from VRAM when the game flips buffers, so it
 *                      includes what libgpu's print streams drew on top of
 *                      the ordering table) to shot_<n>.png; a-b/s takes
 *                      every s-th frame from a to b
 *   TGM_SHOT_DIR=dir   where to put them (default: current directory)
 *   TGM_OTDUMP=n       print every primitive of frame n to stderr, in
 *                      drawing order, with the ordering table slot
 *   TGM_EXIT=n         quit after frame n
 *   TGM_INPUT, TGM_RECORD  input scripts, see input.c
 *   TGM_EEPROM         settings file, see zn.c ("none" for a fresh board)
 *   TGM_STATS=1        print frame timing at exit, see frame.c
 *
 * On macOS the game still needs a window: the offscreen video driver has
 * no GPU backend there. */
#ifndef _WIN32
#include <dlfcn.h>
#endif
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "game.h"
#include "port.h"
#include "miniz.h"

#undef DrawOTag

#define MAX_SHOTS 1024

static long frame;
static long pictures;
static long dump_at;
static long exit_at;
static long shots[MAX_SHOTS];
static int shot_count;
static const char *shot_dir = ".";

static long EnvLong(const char *name) {
    const char *s = getenv(name);
    return s ? atol(s) : 0;
}

void PortTestInit(void) {
    const char *s;

    if (EnvLong("TGM_FAST")) {
        Psyz_VideoSetVsyncMode(PSYZ_VSYNC_LIMITLESS);
    }
    dump_at = EnvLong("TGM_OTDUMP");
    exit_at = EnvLong("TGM_EXIT");
    if ((s = getenv("TGM_SHOT_DIR")) != NULL) {
        shot_dir = s;
    }
    for (s = getenv("TGM_SHOT"); s != NULL && *s && shot_count < MAX_SHOTS;) {
        char *end;
        long n = strtol(s, &end, 10);
        long last = n;
        long step = 1;
        if (end == s) {
            break;
        }
        if (*end == '-') {
            s = end + 1;
            last = strtol(s, &end, 10);
            if (*end == '/') {
                s = end + 1;
                step = strtol(s, &end, 10);
                if (step <= 0) {
                    step = 1;
                }
            }
        }
        for (; n <= last && shot_count < MAX_SHOTS; n += step) {
            shots[shot_count++] = n;
        }
        s = *end == ',' ? end + 1 : end;
    }
}

static void Dump(OT_TYPE *start) {
    P_TAG *p = (P_TAG *)start;
    int slot = -1;
    int n;

    fprintf(stderr, "[otdump] frame %ld\n", frame);
    for (n = 0; n < 50000; n++) {
        int i;
        for (i = 0; i < 2; i++) {
            OT_TYPE *ot = DB_BUF[i].ot;
            if ((OT_TYPE *)p >= ot && (OT_TYPE *)p < ot + 0x41A) {
                slot = (int)((OT_TYPE *)p - ot);
            }
        }
        if (p->len != 0) {
            u32 *w = (u32 *)&p->r0;
            int k;
            const char *sym = "?";
            long off = 0;
#ifndef _WIN32
            Dl_info info;
            if (dladdr(p, &info) && info.dli_sname != NULL) {
                sym = info.dli_sname;
                off = (long)((char *)p - (char *)info.dli_saddr);
            }
#endif
            fprintf(stderr, "  ot[%03x] %s+0x%lx len %2lu code %02x rgb %02x%02x%02x :",
                    slot, sym, off, (unsigned long)p->len, p->code, p->r0,
                    p->g0, p->b0);
            for (k = 1; k <= (int)p->len && k < 12; k++) {
                fprintf(stderr, " %08x", w[k]);
            }
            fprintf(stderr, "\n");
        }
        if (p->addr == 0xFFFFFF || p->addr == 0) {
            break;
        }
        p = (P_TAG *)p->addr;
    }
}

static void Shot(void) {
    RECT r = D_80179768->disp.disp;
    u16 *vram;
    u8 *rgb;
    void *png;
    size_t len;
    char path[1024];
    FILE *f;
    int i;

    if (r.w <= 0 || r.h <= 0) {
        return;
    }
    vram = malloc((size_t)r.w * r.h * 2);
    rgb = malloc((size_t)r.w * r.h * 3);
    if (vram == NULL || rgb == NULL) {
        free(vram);
        free(rgb);
        return;
    }
    StoreImage(&r, (u_long *)vram);
    DrawSync(0);
    for (i = 0; i < r.w * r.h; i++) {
        rgb[i * 3 + 0] = (vram[i] & 0x1F) << 3;
        rgb[i * 3 + 1] = ((vram[i] >> 5) & 0x1F) << 3;
        rgb[i * 3 + 2] = ((vram[i] >> 10) & 0x1F) << 3;
    }
    png = tdefl_write_image_to_png_file_in_memory(rgb, r.w, r.h, 3, &len);
    snprintf(path, sizeof(path), "%s/shot_%ld.png", shot_dir, frame);
    if (png != NULL && (f = fopen(path, "wb")) != NULL) {
        fwrite(png, 1, len, f);
        fclose(f);
        fprintf(stderr, "[test] frame %ld saved to %s\n", frame, path);
    }
    mz_free(png);
    free(vram);
    free(rgb);
}

void PortDrawOTag(OT_TYPE *ot) {
    long now = PortVBlanks();
    int i;

    pictures++;

    if (dump_at != 0 && now >= dump_at) {
        frame = dump_at;
        dump_at = 0;
        Dump(ot);
    }
    for (i = 0; i < shot_count; i++) {
        if (shots[i] != 0 && shots[i] <= now) {
            frame = shots[i];
            shots[i] = 0;
            Shot();
        }
    }
    DrawOTag(ot);
    if (exit_at != 0 && now >= exit_at) {
        fprintf(stderr, "[test] exiting at frame %ld (%ld pictures drawn)\n",
                now, pictures);
        exit(0);
    }
}
