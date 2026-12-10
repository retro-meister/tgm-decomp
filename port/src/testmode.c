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
 *   TGM_STATE_OUT=n:file  write a save state to file at frame n
 *   TGM_STATE_IN=n:file   load a save state file at frame n
 *   TGM_SAVE_AT, TGM_LOAD_AT  save in memory at one frame, go back to it at
 *                      a later one and check that the replay ends in the
 *                      same state
 *
 * On macOS the game still needs a window: the offscreen video driver has
 * no GPU backend there. */
#ifdef __linux__
#define _GNU_SOURCE
#endif
#ifndef _WIN32
#include <dlfcn.h>
#endif
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "game.h"
#include "port.h"
#include "miniz.h"

#include <SDL3/SDL.h>

#undef DrawOTag

#define MAX_SHOTS 1024

static long frame;
static long pictures;
static long dump_at;
static long exit_at;
static long shots[MAX_SHOTS];
static long shots_orig[MAX_SHOTS];
static int shot_count;
static const char *shot_dir = ".";

static long save_at;
static long load_at;
static long state_bench;
static PortStateVramMode state_vram_mode = PORT_STATE_VRAM_CPU;
static int state_include_audio = 1;
static int state_include_spu_ram = 1;
static PortSaveState *saved_state;
static int state_saved;
static int state_replaying;
static int state_verified;
static PortStateHashes pre_load_hashes;
static long file_out_at, file_in_at;
static const char *file_out, *file_in;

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
            shots[shot_count] = n;
            shots_orig[shot_count] = n;
            shot_count++;
        }
        s = *end == ',' ? end + 1 : end;
    }

    if ((s = getenv("TGM_STATE_OUT")) != NULL && strchr(s, ':') != NULL) {
        file_out_at = atol(s);
        file_out = strchr(s, ':') + 1;
    }
    if ((s = getenv("TGM_STATE_IN")) != NULL && strchr(s, ':') != NULL) {
        file_in_at = atol(s);
        file_in = strchr(s, ':') + 1;
    }
    save_at = EnvLong("TGM_SAVE_AT");
    load_at = EnvLong("TGM_LOAD_AT");
    state_bench = EnvLong("TGM_STATE_BENCH");
    if ((s = getenv("TGM_STATE_VRAM")) != NULL && strcmp(s, "gpu") == 0) {
        state_vram_mode = PORT_STATE_VRAM_GPU;
    }
    if ((s = getenv("TGM_STATE_AUDIO")) != NULL && strcmp(s, "0") == 0) {
        state_include_audio = 0;
    }
    if ((s = getenv("TGM_STATE_SPU_RAM")) != NULL && strcmp(s, "0") == 0) {
        state_include_spu_ram = 0;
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
    RECT r = g_db->disp.disp;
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
    if (state_replaying) {
        snprintf(path, sizeof(path), "%s/shot_%ld_replay.png", shot_dir, frame);
    } else {
        snprintf(path, sizeof(path), "%s/shot_%ld.png", shot_dir, frame);
    }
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

    if (PortRunAheadActive()) {
        DrawOTag(ot);
        return;
    }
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
    if (exit_at != 0 && now >= exit_at && (!load_at || state_verified)) {
        fprintf(stderr, "[test] exiting at frame %ld (%ld pictures drawn)\n",
                now, pictures);
        exit(0);
    }
}

static int CmpDouble(const void *a, const void *b) {
    double da = *(const double *)a;
    double db = *(const double *)b;
    return (da > db) - (da < db);
}

static void RunStateBench(PortSaveState *st, long iters) {
    double *save_t = malloc((size_t)iters * sizeof(double));
    double *load_t = malloc((size_t)iters * sizeof(double));
    double save_sum = 0, load_sum = 0;
    PortStateTiming last_s, last_l;
    long i;

    if (save_t == NULL || load_t == NULL) {
        free(save_t);
        free(load_t);
        return;
    }
    /* Warmup */
    PortStateSave(st, &last_s);
    PortStateLoad(st, &last_l);
    for (i = 0; i < iters; i++) {
        PortStateSave(st, &last_s);
        PortStateLoad(st, &last_l);
        save_t[i] = last_s.total_us;
        load_t[i] = last_l.total_us;
        save_sum += last_s.total_us;
        load_sum += last_l.total_us;
    }
    qsort(save_t, (size_t)iters, sizeof(double), CmpDouble);
    qsort(load_t, (size_t)iters, sizeof(double), CmpDouble);
    fprintf(stderr,
            "[savestate] BENCH %ld iters (vram=%s audio=%d spu_ram=%d):\n"
            "  save: min=%.1f us  median=%.1f us  mean=%.1f us  max=%.1f us\n"
            "  load: min=%.1f us  median=%.1f us  mean=%.1f us  max=%.1f us\n"
            "  pair: median=%.1f us (%.3f ms)  mean=%.1f us (%.3f ms)\n",
            iters,
            state_vram_mode == PORT_STATE_VRAM_GPU ? "gpu" : "cpu",
            state_include_audio, state_include_spu_ram, save_t[0],
            save_t[iters / 2], save_sum / iters, save_t[iters - 1], load_t[0],
            load_t[iters / 2], load_sum / iters, load_t[iters - 1],
            save_t[iters / 2] + load_t[iters / 2],
            (save_t[iters / 2] + load_t[iters / 2]) / 1000.0,
            (save_sum + load_sum) / iters,
            (save_sum + load_sum) / iters / 1000.0);
    PortStatePrintTiming("bench-last-save", &last_s);
    PortStatePrintTiming("bench-last-load", &last_l);
    free(save_t);
    free(load_t);
}

static void FileSwitches(void) {
    long now = PortVBlanks();
    if (file_out != NULL && now >= file_out_at) {
        if (PortStateSlotSave(file_out) != 0) {
            fprintf(stderr, "[savestate] file save failed: %s\n", SDL_GetError());
            exit(1);
        }
        fprintf(stderr, "[savestate] wrote %s at frame %ld\n", file_out, now);
        file_out = NULL;
    }
    if (file_in != NULL && now >= file_in_at) {
        if (PortStateSlotLoad(file_in) != 0) {
            fprintf(stderr, "[savestate] file load failed: %s\n", SDL_GetError());
            exit(1);
        }
        fprintf(stderr, "[savestate] read %s at frame %ld, now frame %ld\n",
                file_in, now, PortVBlanks());
        file_in = NULL;
    }
}

void PortTestBeforeBlank(void) {
    long now;
    FileSwitches();
    if (save_at == 0) {
        return;
    }
    now = PortVBlanks();
    if (!state_saved && now >= save_at) {
        PortStateTiming t;
        size_t ram_min = 0, ram_max = 0, ram_out = 0;

        saved_state = PortStateCreate(state_vram_mode, state_include_audio,
                                      state_include_spu_ram);
        if (saved_state == NULL || PortStateSave(saved_state, &t) != 0) {
            fprintf(stderr, "[savestate] FAILED to save at frame %ld\n", now);
            exit(1);
        }
        state_saved = 1;
        PortHwScanRamBounds(&ram_min, &ram_max, &ram_out);
        fprintf(stderr,
                "[savestate] saved at frame %ld (ram_nz=0x%zx..0x%zx outside=%zu)\n",
                now, ram_min, ram_max, ram_out);
        PortStatePrintTiming("save", &t);
        if (state_bench > 0) {
            RunStateBench(saved_state, state_bench);
        }
        return;
    }
    if (state_saved && !state_replaying && load_at != 0 && now >= load_at) {
        PortStateTiming t;
        size_t ram_min = 0, ram_max = 0, ram_out = 0;
        int i;

        PortStateComputeHashes(&pre_load_hashes);
        PortHwScanRamBounds(&ram_min, &ram_max, &ram_out);
        fprintf(stderr,
                "[savestate] pre-restore frame %ld hashes: "
                "globals=%016llx hw_ram=%016llx coros=%016llx psyz=%016llx "
                "music=%016llx combined=%016llx (ram_nz=0x%zx..0x%zx outside=%zu)\n",
                now, pre_load_hashes.game_globals, pre_load_hashes.hw_ram,
                pre_load_hashes.coros, pre_load_hashes.psyz_core,
                pre_load_hashes.music, pre_load_hashes.combined, ram_min,
                ram_max, ram_out);
        if (PortStateLoad(saved_state, &t) != 0) {
            fprintf(stderr, "[savestate] FAILED to restore at frame %ld\n", now);
            exit(1);
        }
        PortStatePrintTiming("load", &t);
        state_replaying = 1;
        /* Re-arm all shots after the saved frame for the replay pass. */
        for (i = 0; i < shot_count; i++) {
            if (shots_orig[i] > PortVBlanks()) {
                shots[i] = shots_orig[i];
            }
        }
        fprintf(stderr, "[savestate] restored to frame %ld; replaying to %ld\n",
                PortVBlanks(), load_at);
        return;
    }
    if (state_replaying && !state_verified && load_at != 0 && now >= load_at) {
        PortStateHashes post;
        int ok;

        PortStateComputeHashes(&post);
        ok = (post.game_globals == pre_load_hashes.game_globals &&
              post.hw_ram == pre_load_hashes.hw_ram &&
              post.coros == pre_load_hashes.coros &&
              post.psyz_core == pre_load_hashes.psyz_core &&
              post.music == pre_load_hashes.music);
        fprintf(stderr,
                "[savestate] post-replay frame %ld hashes: "
                "globals=%016llx hw_ram=%016llx coros=%016llx psyz=%016llx "
                "music=%016llx combined=%016llx\n",
                now, post.game_globals, post.hw_ram, post.coros,
                post.psyz_core, post.music, post.combined);
        fprintf(stderr, "[savestate] DETERMINISM %s (globals=%s hw_ram=%s "
                        "coros=%s psyz=%s music=%s)\n",
                ok ? "OK" : "MISMATCH",
                post.game_globals == pre_load_hashes.game_globals ? "OK" : "DIFF",
                post.hw_ram == pre_load_hashes.hw_ram ? "OK" : "DIFF",
                post.coros == pre_load_hashes.coros ? "OK" : "DIFF",
                post.psyz_core == pre_load_hashes.psyz_core ? "OK" : "DIFF",
                post.music == pre_load_hashes.music ? "OK" : "DIFF");
        state_verified = 1;
    }
}
