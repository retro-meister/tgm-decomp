/* Complete in-memory save-state capture and restore for the PC port.
 *
 * Captures:
 *  1. Game globals (the tgm data and bss sections, see game_sections.h)
 *     plus g_cur_thread (stubs.c).
 *  2. Mutable hardware page (scratchpad, inputs, board regs, rom_bank_now,
 *     BIOS TCB) and active port_ram_mem range (0x801C9000..0x80240000).
 *  3. Coroutine pool (ucontext + used stack slices), BIOS thread table
 *     (thread.c), and cooperative task scheduler (sched.c).
 *  4. Port subsystems: model primitive arena (used prefix only), kanji print
 *     streams, ZN EEPROM/regs, quirks unassigned records, frame.c DrawSync
 *     state, and input.c frame/script state.
 *  5. PsyZ CPU state: libc2 rand() LCG, GTE registers, libgs, libgpu sys/status,
 *     sdl3_gpu video registers, kernel events/IRQs/callbacks, video mode.
 *  6. Optional audio state: PsyZ SPU (with or without 512 KB sample RAM),
 *     libsnd voice manager, and Z80/QSound music board.
 *  7. VRAM: either CPU readback/upload (2 MB RGBA8888, serializable) or
 *     GPU-to-GPU texture copy (no CPU-GPU stall, run-ahead fast path). */
#ifdef __linux__
#define _GNU_SOURCE
#endif
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef __APPLE__
#include <mach-o/getsect.h>
#include <mach-o/ldsyms.h>
#include <mach-o/loader.h>
#endif
#ifdef _WIN32
#include <windows.h>
#endif
#ifdef __linux__
#include <link.h>

/* The linker defines these for sections named like C identifiers. */
extern unsigned char __start_tgm_data[], __stop_tgm_data[];
extern unsigned char __start_tgm_bss[], __stop_tgm_bss[];
#endif

#include <SDL3/SDL.h>
#include <psyz.h>
#include <libetc.h>
#include <psyz/savestate.h>

#include "coro.h"
#include "port.h"

extern void* g_cur_thread;

#ifdef _WIN32
/* The executable's section called `name`, from its PE headers. Grouped
 * sections such as ".tgmdata$m" are merged by the linker into ".tgmdata". */
static unsigned char* FindPeSection(const char* name, size_t* size) {
    unsigned char* base = (unsigned char*)GetModuleHandleW(NULL);
    IMAGE_DOS_HEADER* dos = (IMAGE_DOS_HEADER*)base;
    IMAGE_NT_HEADERS* nt = (IMAGE_NT_HEADERS*)(base + dos->e_lfanew);
    IMAGE_SECTION_HEADER* sec = IMAGE_FIRST_SECTION(nt);
    int i;
    for (i = 0; i < nt->FileHeader.NumberOfSections; i++) {
        if (strncmp((const char*)sec[i].Name, name, IMAGE_SIZEOF_SHORT_NAME) ==
            0) {
            *size = sec[i].Misc.VirtualSize;
            return base + sec[i].VirtualAddress;
        }
    }
    *size = 0;
    return NULL;
}
#endif

static int FindGameSections(unsigned char** out_data, size_t* out_data_size,
                            unsigned char** out_bss, size_t* out_bss_size) {
    unsigned char* dp = NULL;
    unsigned char* bp = NULL;
    size_t dsz = 0, bsz = 0;
#ifdef __APPLE__
    unsigned long d = 0, b = 0;
    dp = getsectiondata(&_mh_execute_header, "__DATA", "__tgm_data", &d);
    bp = getsectiondata(&_mh_execute_header, "__DATA", "__tgm_bss", &b);
    dsz = d;
    bsz = b;
#elif defined(_WIN32)
    dp = FindPeSection(".tgmdata", &dsz);
    bp = FindPeSection(".tgmbss", &bsz);
#elif defined(__linux__)
    dp = __start_tgm_data;
    dsz = (size_t)(__stop_tgm_data - __start_tgm_data);
    bp = __start_tgm_bss;
    bsz = (size_t)(__stop_tgm_bss - __start_tgm_bss);
#endif
    if (dp == NULL || bp == NULL || dsz == 0 || bsz == 0) {
        fprintf(stderr, "[savestate] the game's data sections are missing\n");
        return -1;
    }
    *out_data = dp;
    *out_data_size = dsz;
    *out_bss = bp;
    *out_bss_size = bsz;
    return 0;
}

#ifdef __linux__
typedef struct {
    const unsigned char* p;
    size_t n;
} CodeRange;

/* The executable's code segment. The first object listed is the
 * executable itself. */
static int FindCode(struct dl_phdr_info* info, size_t size, void* data) {
    CodeRange* code = data;
    int i;
    (void)size;
    for (i = 0; i < info->dlpi_phnum; i++) {
        const ElfW(Phdr)* ph = &info->dlpi_phdr[i];
        if (ph->p_type == PT_LOAD && (ph->p_flags & PF_X)) {
            code->p = (const unsigned char*)(info->dlpi_addr + ph->p_vaddr);
            code->n = ph->p_filesz;
            break;
        }
    }
    return 1;
}

typedef struct {
    uintptr_t lo, hi;
} ImageBounds;

static int FindBounds(struct dl_phdr_info* info, size_t size, void* data) {
    ImageBounds* b = data;
    int i;
    (void)size;
    for (i = 0; i < info->dlpi_phnum; i++) {
        const ElfW(Phdr)* ph = &info->dlpi_phdr[i];
        if (ph->p_type == PT_LOAD) {
            uintptr_t a = info->dlpi_addr + ph->p_vaddr;
            b->lo = a < b->lo ? a : b->lo;
            b->hi = a + ph->p_memsz > b->hi ? a + ph->p_memsz : b->hi;
        }
    }
    return 1;
}
#endif

/* Where the executable is loaded: its first byte and the end of its last
 * segment, bss included. */
static void ImageRange(uintptr_t* start, uintptr_t* end) {
    uintptr_t lo = UINTPTR_MAX, hi = 0;
#ifdef __APPLE__
    const struct mach_header_64* mh = &_mh_execute_header;
    const struct load_command* lc = (const struct load_command*)(mh + 1);
    uintptr_t slide = 0;
    uint32_t i;
    for (i = 0; i < mh->ncmds; i++) {
        if (lc->cmd == LC_SEGMENT_64) {
            const struct segment_command_64* seg =
                (const struct segment_command_64*)lc;
            if (strcmp(seg->segname, "__TEXT") == 0) {
                slide = (uintptr_t)mh - (uintptr_t)seg->vmaddr;
            }
        }
        lc = (const struct load_command*)((const char*)lc + lc->cmdsize);
    }
    lc = (const struct load_command*)(mh + 1);
    for (i = 0; i < mh->ncmds; i++) {
        if (lc->cmd == LC_SEGMENT_64) {
            const struct segment_command_64* seg =
                (const struct segment_command_64*)lc;
            if (seg->initprot != 0 && seg->vmsize != 0) {
                uintptr_t a = (uintptr_t)seg->vmaddr + slide;
                lo = a < lo ? a : lo;
                hi = a + seg->vmsize > hi ? a + seg->vmsize : hi;
            }
        }
        lc = (const struct load_command*)((const char*)lc + lc->cmdsize);
    }
#elif defined(_WIN32)
    unsigned char* base = (unsigned char*)GetModuleHandleW(NULL);
    IMAGE_NT_HEADERS* nt =
        (IMAGE_NT_HEADERS*)(base + ((IMAGE_DOS_HEADER*)base)->e_lfanew);
    lo = (uintptr_t)base;
    hi = lo + nt->OptionalHeader.SizeOfImage;
#elif defined(__linux__)
    ImageBounds b = {UINTPTR_MAX, 0};
    dl_iterate_phdr(FindBounds, &b);
    lo = b.lo;
    hi = b.hi;
#endif
    *start = lo;
    *end = hi;
}

/* The executable's code, to tell whether a state file came from this build. */
static unsigned long long BuildId(void) {
    static unsigned long long id;
    const unsigned char* p = NULL;
    size_t n = 0, i;
    if (id != 0) {
        return id;
    }
#ifdef __APPLE__
    {
        unsigned long sz = 0;
        p = getsectiondata(&_mh_execute_header, "__TEXT", "__text", &sz);
        n = sz;
    }
#elif defined(_WIN32)
    p = FindPeSection(".text", &n);
#elif defined(__linux__)
    {
        CodeRange code = {NULL, 0};
        dl_iterate_phdr(FindCode, &code);
        p = code.p;
        n = code.n;
    }
#endif
    id = 14695981039346656037ULL;
    for (i = 0; p != NULL && i < n; i++) {
        id ^= p[i];
        id *= 1099511628211ULL;
    }
    return id;
}

static double NowUs(void) {
    static Uint64 freq;
    if (freq == 0) {
        freq = SDL_GetPerformanceFrequency();
    }
    return (double)SDL_GetPerformanceCounter() * 1e6 / (double)freq;
}

static unsigned long long Fnv1aUpdate(unsigned long long h, const void* data,
                                      size_t len) {
    const unsigned char* p = (const unsigned char*)data;
    size_t i;
    for (i = 0; i < len; i++) {
        h ^= (unsigned long long)p[i];
        h *= 1099511628211ULL;
    }
    return h;
}

#define FNV1A_INIT 14695981039346656037ULL

struct PortSaveState {
    PortStateVramMode vram_mode;
    int include_audio;
    int include_spu_ram;
    int valid;

    /* Game globals */
    unsigned char* game_data_ptr;
    size_t game_data_size;
    unsigned char* game_bss_ptr;
    size_t game_bss_size;
    unsigned char* game_data_buf;
    unsigned char* game_bss_buf;
    void* saved_D_801711D4;

    /* Hardware page + fixed RAM */
    void* hw_buf;
    size_t hw_size;

    /* Coroutines + thread/sched tables */
    PortCoroSnapshot* coro_snap;
    void* thread_buf;
    size_t thread_size;
    void* sched_buf;
    size_t sched_size;

    /* Port subsystems */
    void* model_buf;
    size_t model_used_bytes;
    void* kanji_buf;
    size_t kanji_size;
    void* zn_buf;
    size_t zn_size;
    void* quirks_buf;
    size_t quirks_size;
    void* frame_buf;
    size_t frame_size;
    void* input_buf;
    size_t input_size;

    /* PsyZ CPU state */
    unsigned int rand_state;
    long video_mode;
    uint32_t gpu_status;
    void* gte_buf;
    size_t gte_size;
    void* gs_buf;
    size_t gs_size;
    void* gpusys_buf;
    size_t gpusys_size;
    void* video_buf;
    size_t video_size;
    void* kernel_buf;
    size_t kernel_size;

    /* Audio state */
    void* spu_buf;
    size_t spu_size;
    void* snd_buf;
    size_t snd_size;
    void* music_buf;
    size_t music_size;

    /* CPU VRAM buffer (used only when vram_mode == PORT_STATE_VRAM_CPU) */
    void* vram_buf;
    size_t vram_size;
};

PortSaveState* PortStateCreate(PortStateVramMode vram_mode, int include_audio,
                               int include_spu_ram) {
    PortSaveState* st = calloc(1, sizeof(*st));
    if (st == NULL) {
        return NULL;
    }
    st->vram_mode = vram_mode;
    st->include_audio = include_audio;
    st->include_spu_ram = include_spu_ram;

    if (FindGameSections(&st->game_data_ptr, &st->game_data_size,
                         &st->game_bss_ptr, &st->game_bss_size) != 0) {
        PortStateDestroy(st);
        return NULL;
    }
    st->game_data_buf = malloc(st->game_data_size);
    st->game_bss_buf = malloc(st->game_bss_size);

    st->hw_size = PortHwStateSize();
    st->hw_buf = malloc(st->hw_size);

    st->coro_snap = PortCoroSnapshotCreate();
    st->thread_size = PortThreadStateSize();
    st->thread_buf = malloc(st->thread_size);
    st->sched_size = PortSchedStateSize();
    st->sched_buf = malloc(st->sched_size);

    st->model_buf = malloc(PortModelMaxStateSize());
    st->kanji_size = PortKanjiStateSize();
    st->kanji_buf = malloc(st->kanji_size);
    st->zn_size = PortZnStateSize();
    st->zn_buf = malloc(st->zn_size);
    st->quirks_size = PortQuirksStateSize();
    st->quirks_buf = malloc(st->quirks_size);
    st->frame_size = PortFrameStateSize();
    st->frame_buf = malloc(st->frame_size);
    st->input_size = PortInputStateSize();
    st->input_buf = malloc(st->input_size);

    st->gte_size = Psyz_GteStateSize();
    st->gte_buf = malloc(st->gte_size);
    st->gs_size = Psyz_GsStateSize();
    st->gs_buf = malloc(st->gs_size);
    st->gpusys_size = Psyz_GpuSysStateSize();
    st->gpusys_buf = malloc(st->gpusys_size);
    st->video_size = Psyz_VideoStateSize();
    st->video_buf = malloc(st->video_size);
    st->kernel_size = Psyz_KernelStateSize();
    st->kernel_buf = malloc(st->kernel_size);

    if (include_audio) {
        st->spu_size = Psyz_SpuStateSize(include_spu_ram);
        st->spu_buf = malloc(st->spu_size);
        st->snd_size = Psyz_SndStateSize();
        st->snd_buf = malloc(st->snd_size);
        st->music_size = PortMusicStateSize();
        st->music_buf = malloc(st->music_size);
    }

    st->vram_size = Psyz_VramByteSize();
    if (vram_mode == PORT_STATE_VRAM_CPU) {
        st->vram_buf = malloc(st->vram_size);
    }

    if (!st->game_data_buf || !st->game_bss_buf || !st->hw_buf ||
        !st->coro_snap || !st->thread_buf || !st->sched_buf || !st->model_buf ||
        !st->kanji_buf || !st->zn_buf || !st->quirks_buf || !st->frame_buf ||
        !st->input_buf || !st->gte_buf || !st->gs_buf || !st->gpusys_buf ||
        !st->video_buf || !st->kernel_buf ||
        (include_audio && (!st->spu_buf || !st->snd_buf || !st->music_buf)) ||
        (vram_mode == PORT_STATE_VRAM_CPU && !st->vram_buf)) {
        PortStateDestroy(st);
        return NULL;
    }
    fprintf(stderr,
            "[savestate] sizes: game_data=%zu game_bss=%zu hw+ram=%zu "
            "thread=%zu sched=%zu kanji=%zu zn=%zu quirks=%zu frame=%zu "
            "input=%zu gte=%zu gs=%zu gpusys=%zu video=%zu kernel=%zu "
            "spu=%zu snd=%zu music=%zu vram=%zu\n",
            st->game_data_size, st->game_bss_size, st->hw_size, st->thread_size,
            st->sched_size, st->kanji_size, st->zn_size, st->quirks_size,
            st->frame_size, st->input_size, st->gte_size, st->gs_size,
            st->gpusys_size, st->video_size, st->kernel_size, st->spu_size,
            st->snd_size, st->music_size, st->vram_size);
    return st;
}

void PortStateDestroy(PortSaveState* st) {
    if (st == NULL) {
        return;
    }
    free(st->game_data_buf);
    free(st->game_bss_buf);
    free(st->hw_buf);
    PortCoroSnapshotDestroy(st->coro_snap);
    free(st->thread_buf);
    free(st->sched_buf);
    free(st->model_buf);
    free(st->kanji_buf);
    free(st->zn_buf);
    free(st->quirks_buf);
    free(st->frame_buf);
    free(st->input_buf);
    free(st->gte_buf);
    free(st->gs_buf);
    free(st->gpusys_buf);
    free(st->video_buf);
    free(st->kernel_buf);
    free(st->spu_buf);
    free(st->snd_buf);
    free(st->music_buf);
    free(st->vram_buf);
    free(st);
}

int PortStateSave(PortSaveState* st, PortStateTiming* timing) {
    PortStateTiming t;
    double t0, t1, t_start;
    size_t coro_bytes = 0;
    int coro_active = 0;

    if (st == NULL) {
        return -1;
    }
    memset(&t, 0, sizeof(t));
    t_start = NowUs();

    /* 1. Game globals */
    t0 = NowUs();
    memcpy(st->game_data_buf, st->game_data_ptr, st->game_data_size);
    memcpy(st->game_bss_buf, st->game_bss_ptr, st->game_bss_size);
    st->saved_D_801711D4 = g_cur_thread;
    t1 = NowUs();
    t.game_globals_us = t1 - t0;
    t.game_data_bytes = st->game_data_size;
    t.game_bss_bytes = st->game_bss_size;

    /* 2. Hardware page + fixed RAM */
    t0 = t1;
    PortHwSaveState(st->hw_buf);
    t1 = NowUs();
    t.hw_ram_us = t1 - t0;
    t.hw_ram_bytes = st->hw_size;

    /* 3. Coroutines + BIOS threads + task scheduler */
    t0 = t1;
    if (PortCoroSaveState(st->coro_snap, &coro_bytes, &coro_active) != 0) {
        return -1;
    }
    PortThreadSaveState(st->thread_buf);
    PortSchedSaveState(st->sched_buf);
    t1 = NowUs();
    t.coros_us = t1 - t0;
    t.coro_stack_bytes = coro_bytes;
    t.coro_active_count = coro_active;

    /* 4. Port subsystems */
    t0 = t1;
    st->model_used_bytes = PortModelSaveState(st->model_buf);
    PortKanjiSaveState(st->kanji_buf);
    PortZnSaveState(st->zn_buf);
    PortQuirksSaveState(st->quirks_buf);
    PortFrameSaveState(st->frame_buf);
    PortInputSaveState(st->input_buf);
    t1 = NowUs();
    t.port_misc_us = t1 - t0;
    t.model_arena_bytes = st->model_used_bytes;

    /* 5. PsyZ CPU state (flushes GPU queue first via Psyz_GpuGetStatus) */
    t0 = t1;
    st->gpu_status = Psyz_GpuGetStatus();
    st->rand_state = Psyz_RandGetState();
    st->video_mode = GetVideoMode();
    Psyz_GteSaveState(st->gte_buf);
    Psyz_GsSaveState(st->gs_buf);
    Psyz_GpuSysSaveState(st->gpusys_buf);
    Psyz_VideoSaveState(st->video_buf);
    Psyz_KernelSaveState(st->kernel_buf);
    t1 = NowUs();
    t.psyz_cpu_us = t1 - t0;

    /* 6. Audio (SPU + libsnd + Z80/QSound) */
    t0 = t1;
    if (st->include_audio) {
        Psyz_SpuSaveState(st->spu_buf, st->include_spu_ram);
        Psyz_SndSaveState(st->snd_buf);
        if (st->include_audio == 1) {
            PortMusicSaveState(st->music_buf);
        }
        t.audio_bytes = st->spu_size + st->snd_size + st->music_size;
    }
    t1 = NowUs();
    t.audio_us = t1 - t0;

    /* 7. VRAM */
    t0 = t1;
    if (st->vram_mode == PORT_STATE_VRAM_CPU) {
        if (!Psyz_VramSaveCpu(st->vram_buf)) {
            return -1;
        }
        t.vram_bytes = st->vram_size;
    } else {
        if (!Psyz_VramSaveGpu()) {
            return -1;
        }
        t.vram_bytes = st->vram_size;
    }
    t1 = NowUs();
    t.vram_us = t1 - t0;
    t.total_us = t1 - t_start;

    st->valid = 1;
    if (timing != NULL) {
        *timing = t;
    }
    return 0;
}

int PortStateLoad(const PortSaveState* st, PortStateTiming* timing) {
    PortStateTiming t;
    double t0, t1, t_start;

    if (st == NULL || !st->valid) {
        return -1;
    }
    memset(&t, 0, sizeof(t));
    t_start = NowUs();

    /* 1. Game globals */
    t0 = NowUs();
    memcpy(st->game_data_ptr, st->game_data_buf, st->game_data_size);
    memcpy(st->game_bss_ptr, st->game_bss_buf, st->game_bss_size);
    g_cur_thread = st->saved_D_801711D4;
    t1 = NowUs();
    t.game_globals_us = t1 - t0;
    t.game_data_bytes = st->game_data_size;
    t.game_bss_bytes = st->game_bss_size;

    /* 2. Hardware page + fixed RAM */
    t0 = t1;
    PortHwLoadState(st->hw_buf);
    t1 = NowUs();
    t.hw_ram_us = t1 - t0;
    t.hw_ram_bytes = st->hw_size;

    /* 3. Coroutines + BIOS threads + task scheduler */
    t0 = t1;
    if (PortCoroLoadState(st->coro_snap) != 0) {
        return -1;
    }
    PortThreadLoadState(st->thread_buf);
    PortSchedLoadState(st->sched_buf);
    t1 = NowUs();
    t.coros_us = t1 - t0;

    /* 4. Port subsystems */
    t0 = t1;
    PortModelLoadState(st->model_buf);
    PortKanjiLoadState(st->kanji_buf);
    PortZnLoadState(st->zn_buf);
    PortQuirksLoadState(st->quirks_buf);
    PortFrameLoadState(st->frame_buf);
    PortInputLoadState(st->input_buf);
    t1 = NowUs();
    t.port_misc_us = t1 - t0;
    t.model_arena_bytes = st->model_used_bytes;

    /* 5. PsyZ CPU state */
    t0 = t1;
    Psyz_GpuSetStatus(st->gpu_status);
    Psyz_RandSetState(st->rand_state);
    SetVideoMode(st->video_mode);
    Psyz_GteLoadState(st->gte_buf);
    Psyz_GsLoadState(st->gs_buf);
    Psyz_GpuSysLoadState(st->gpusys_buf);
    Psyz_VideoLoadState(st->video_buf);
    Psyz_KernelLoadState(st->kernel_buf);
    t1 = NowUs();
    t.psyz_cpu_us = t1 - t0;

    /* 6. Audio */
    t0 = t1;
    if (st->include_audio) {
        Psyz_SpuLoadState(st->spu_buf, st->include_spu_ram);
        Psyz_SndLoadState(st->snd_buf);
        if (st->include_audio == 1) {
            PortMusicLoadState(st->music_buf);
        }
        t.audio_bytes = st->spu_size + st->snd_size + st->music_size;
    }
    t1 = NowUs();
    t.audio_us = t1 - t0;

    /* 7. VRAM */
    t0 = t1;
    if (st->vram_mode == PORT_STATE_VRAM_CPU) {
        if (!Psyz_VramLoadCpu(st->vram_buf)) {
            return -1;
        }
        t.vram_bytes = st->vram_size;
    } else {
        if (!Psyz_VramLoadGpu()) {
            return -1;
        }
        t.vram_bytes = st->vram_size;
    }
    t1 = NowUs();
    t.vram_us = t1 - t0;
    t.total_us = t1 - t_start;

    if (timing != NULL) {
        *timing = t;
    }
    return 0;
}

void PortStateComputeHashes(PortStateHashes* out) {
    unsigned char* dp = NULL;
    unsigned char* bp = NULL;
    size_t dsz = 0, bsz = 0;
    void* tmp;
    size_t sz;
    unsigned long long h;

    memset(out, 0, sizeof(*out));
    if (FindGameSections(&dp, &dsz, &bp, &bsz) == 0) {
        h = FNV1A_INIT;
        h = Fnv1aUpdate(h, dp, dsz);
        h = Fnv1aUpdate(h, bp, bsz);
        h = Fnv1aUpdate(h, &g_cur_thread, sizeof(g_cur_thread));
        out->game_globals = h;
    }

    sz = PortHwStateSize();
    tmp = calloc(1, sz);
    if (tmp != NULL) {
        PortHwSaveState(tmp);
        out->hw_ram = Fnv1aUpdate(FNV1A_INIT, tmp, sz);
        free(tmp);
    }

    h = PortCoroHashState();
    sz = PortThreadStateSize();
    tmp = calloc(1, sz);
    if (tmp != NULL) {
        PortThreadSaveState(tmp);
        h = Fnv1aUpdate(h, tmp, sz);
        free(tmp);
    }
    sz = PortSchedStateSize();
    tmp = calloc(1, sz);
    if (tmp != NULL) {
        PortSchedSaveState(tmp);
        h = Fnv1aUpdate(h, tmp, sz);
        free(tmp);
    }
    out->coros = h;

    h = FNV1A_INIT;
    {
        unsigned int rs = Psyz_RandGetState();
        uint32_t gs = Psyz_GpuGetStatus();
        long vm = GetVideoMode();
        h = Fnv1aUpdate(h, &rs, sizeof(rs));
        h = Fnv1aUpdate(h, &gs, sizeof(gs));
        h = Fnv1aUpdate(h, &vm, sizeof(vm));
    }
    {
        size_t sizes[5] = {Psyz_GteStateSize(), Psyz_GsStateSize(),
                           Psyz_GpuSysStateSize(), Psyz_VideoStateSize(),
                           Psyz_KernelStateSize()};
        size_t max_sz = 0;
        int i;
        for (i = 0; i < 5; i++) {
            if (sizes[i] > max_sz) {
                max_sz = sizes[i];
            }
        }
        tmp = calloc(1, max_sz);
        if (tmp != NULL) {
            Psyz_GteSaveState(tmp);
            h = Fnv1aUpdate(h, tmp, sizes[0]);
            Psyz_GsSaveState(tmp);
            h = Fnv1aUpdate(h, tmp, sizes[1]);
            Psyz_GpuSysSaveState(tmp);
            h = Fnv1aUpdate(h, tmp, sizes[2]);
            Psyz_VideoSaveState(tmp);
            h = Fnv1aUpdate(h, tmp, sizes[3]);
            Psyz_KernelSaveState(tmp);
            h = Fnv1aUpdate(h, tmp, sizes[4]);
            free(tmp);
        }
    }
    out->psyz_core = h;

    sz = PortMusicStateSize();
    tmp = calloc(1, sz);
    if (tmp != NULL) {
        PortMusicSaveState(tmp);
        out->music = Fnv1aUpdate(FNV1A_INIT, tmp, sz);
        free(tmp);
    }

    h = FNV1A_INIT;
    h = Fnv1aUpdate(h, &out->game_globals, sizeof(out->game_globals));
    h = Fnv1aUpdate(h, &out->hw_ram, sizeof(out->hw_ram));
    h = Fnv1aUpdate(h, &out->coros, sizeof(out->coros));
    h = Fnv1aUpdate(h, &out->psyz_core, sizeof(out->psyz_core));
    h = Fnv1aUpdate(h, &out->music, sizeof(out->music));
    out->combined = h;
}

void PortStatePrintTiming(const char* label, const PortStateTiming* t) {
    fprintf(stderr,
            "[savestate] %s total=%.1f us (%.3f ms) | "
            "globals=%.1f us (%zu+%zu B), hw+ram=%.1f us (%zu B), "
            "coros=%.1f us (%d active, %zu B), port=%.1f us (model=%zu B), "
            "psyz=%.1f us, audio=%.1f us (%zu B), vram=%.1f us (%zu B)\n",
            label, t->total_us, t->total_us / 1000.0, t->game_globals_us,
            t->game_data_bytes, t->game_bss_bytes, t->hw_ram_us,
            t->hw_ram_bytes, t->coros_us, t->coro_active_count,
            t->coro_stack_bytes, t->port_misc_us, t->model_arena_bytes,
            t->psyz_cpu_us, t->audio_us, t->audio_bytes, t->vram_us,
            t->vram_bytes);
}

/* State files.
 *
 * A state holds the game's memory as it is, pointers included: links
 * between game objects, ordering tables, return addresses on the coroutine
 * stacks. Everything it holds lives in the executable's own sections, so
 * every pointer in it points into the executable, which the OS loads at a
 * different address each run. The header records where it was loaded, and
 * loading a state saved at another address moves every pointer by the
 * difference: each aligned 64-bit word that falls inside the executable as
 * it was loaded then (RelocateWords). Pointers into memory allocated at
 * run time (the music board's sample ROM) are kept from the running process
 * instead of the file.
 *
 * Layout: magic, format version, build id, image address, payload length,
 * CRC-32 of the payload, then the payload: each part as a 64-bit length
 * and its bytes, in a fixed order. The file is written to a temporary name
 * and renamed, so a failed save never leaves half a file. */
static const char state_magic[8] = {'T', 'G', 'M', 'S', 'T', 'A', 'T', 'E'};
#define STATE_VERSION 2
#define STATE_HEADER_SIZE 40

static uint64_t ImageAddress(void) {
    uintptr_t start, end;
    ImageRange(&start, &end);
    return start;
}

/* Moves every pointer into the executable as it was loaded at `old_start`
 * to where it is loaded now. Pointers are 64-bit and aligned, so each part
 * is scanned a word at a time; a game value would have to fill all 64 bits
 * with an address inside the executable to be taken for one. */
static void RelocateWords(void* p, size_t n, uint64_t old_lo, uint64_t old_hi,
                          uint64_t delta) {
    unsigned char* b = p;
    size_t i;
    for (i = 0; i + 8 <= n; i += 8) {
        uint64_t w;
        memcpy(&w, b + i, 8);
        if (w >= old_lo && w < old_hi) {
            w += delta;
            memcpy(b + i, &w, 8);
        }
    }
}

typedef struct {
    void* p;
    size_t n;
} Part;

static int Parts(PortSaveState* st, Part* parts) {
    int k = 0;
#define PART(ptr, size) (parts[k].p = (ptr), parts[k].n = (size), k++)
    PART(st->game_data_buf, st->game_data_size);
    PART(st->game_bss_buf, st->game_bss_size);
    PART(&st->saved_D_801711D4, sizeof(st->saved_D_801711D4));
    PART(st->hw_buf, st->hw_size);
    PART(st->thread_buf, st->thread_size);
    PART(st->sched_buf, st->sched_size);
    PART(&st->model_used_bytes, sizeof(st->model_used_bytes));
    PART(st->model_buf, PortModelMaxStateSize());
    PART(st->kanji_buf, st->kanji_size);
    PART(st->zn_buf, st->zn_size);
    PART(st->quirks_buf, st->quirks_size);
    PART(st->frame_buf, st->frame_size);
    PART(st->input_buf, st->input_size);
    PART(&st->rand_state, sizeof(st->rand_state));
    PART(&st->video_mode, sizeof(st->video_mode));
    PART(&st->gpu_status, sizeof(st->gpu_status));
    PART(st->gte_buf, st->gte_size);
    PART(st->gs_buf, st->gs_size);
    PART(st->gpusys_buf, st->gpusys_size);
    PART(st->video_buf, st->video_size);
    PART(st->kernel_buf, st->kernel_size);
    PART(st->spu_buf, st->spu_size);
    PART(st->snd_buf, st->snd_size);
    PART(st->music_buf, st->music_size);
    PART(st->vram_buf, st->vram_size);
#undef PART
    return k;
}

#define MAX_PARTS 32

static int WriteU64(SDL_IOStream* io, uint64_t v) {
    return SDL_WriteU64LE(io, v) ? 0 : -1;
}

int PortStateWriteFile(PortSaveState* st, const char* path) {
    Part parts[MAX_PARTS];
    SDL_IOStream* mem;
    SDL_IOStream* file = NULL;
    char* tmp = NULL;
    unsigned char* payload;
    Sint64 len;
    int n, i, ok;

    if (st == NULL || !st->valid || st->vram_mode != PORT_STATE_VRAM_CPU ||
        st->include_audio != 1 || !st->include_spu_ram) {
        return SDL_SetError("this state cannot be written to a file"), -1;
    }
    mem = SDL_IOFromDynamicMem();
    if (mem == NULL) {
        return -1;
    }
    n = Parts(st, parts);
    ok = 1;
    for (i = 0; i < n && ok; i++) {
        ok = WriteU64(mem, parts[i].n) == 0 &&
             SDL_WriteIO(mem, parts[i].p, parts[i].n) == parts[i].n;
    }
    ok = ok && PortCoroSnapshotWriteIO(st->coro_snap, mem) == 0;
    len = SDL_GetIOSize(mem);
    payload = SDL_GetPointerProperty(SDL_GetIOProperties(mem),
                                     SDL_PROP_IOSTREAM_DYNAMIC_MEMORY_POINTER,
                                     NULL);
    ok = ok && payload != NULL && len > 0 &&
         SDL_asprintf(&tmp, "%s.tmp", path) > 0 &&
         (file = SDL_IOFromFile(tmp, "wb")) != NULL &&
         SDL_WriteIO(file, state_magic, 8) == 8 &&
         SDL_WriteU32LE(file, STATE_VERSION) && SDL_WriteU32LE(file, 0) &&
         SDL_WriteU64LE(file, BuildId()) &&
         SDL_WriteU64LE(file, ImageAddress()) &&
         SDL_WriteU32LE(file, (Uint32)len) &&
         SDL_WriteU32LE(file, SDL_crc32(0, payload, (size_t)len)) &&
         SDL_WriteIO(file, payload, (size_t)len) == (size_t)len;
    if (file != NULL && !SDL_CloseIO(file)) {
        ok = 0;
    }
    if (ok) {
        ok = SDL_RenamePath(tmp, path);
    } else if (tmp != NULL) {
        SDL_RemovePath(tmp);
    }
    SDL_free(tmp);
    SDL_CloseIO(mem);
    return ok ? 0 : -1;
}

int PortStateReadFile(PortSaveState* st, const char* path) {
    Part parts[MAX_PARTS];
    size_t size = 0;
    unsigned char* data;
    SDL_IOStream* io = NULL;
    Uint32 version, len, crc;
    Uint64 build, image;
    int n, i, ok = 0;

    if (st == NULL || st->vram_mode != PORT_STATE_VRAM_CPU ||
        st->include_audio != 1 || !st->include_spu_ram) {
        return SDL_SetError("this state cannot be read from a file"), -1;
    }
    data = SDL_LoadFile(path, &size);
    if (data == NULL) {
        return -1;
    }
    if (size < STATE_HEADER_SIZE || memcmp(data, state_magic, 8) != 0) {
        SDL_SetError("not a state file");
        goto done;
    }
    memcpy(&version, data + 8, 4);
    memcpy(&build, data + 16, 8);
    memcpy(&image, data + 24, 8);
    memcpy(&len, data + 32, 4);
    memcpy(&crc, data + 36, 4);
    version = SDL_Swap32LE(version);
    build = SDL_Swap64LE(build);
    image = SDL_Swap64LE(image);
    len = SDL_Swap32LE(len);
    crc = SDL_Swap32LE(crc);
    if (version != STATE_VERSION || build != BuildId()) {
        SDL_SetError("the state was saved by a different build");
        goto done;
    }
    if ((size_t)len != size - STATE_HEADER_SIZE ||
        SDL_crc32(0, data + STATE_HEADER_SIZE, len) != crc) {
        SDL_SetError("the state file is damaged");
        goto done;
    }
    io = SDL_IOFromConstMem(data + STATE_HEADER_SIZE, len);
    if (io == NULL) {
        goto done;
    }
    n = Parts(st, parts);
    ok = 1;
    for (i = 0; i < n && ok; i++) {
        Uint64 got = 0;
        ok = SDL_ReadU64LE(io, &got) && got == parts[i].n &&
             SDL_ReadIO(io, parts[i].p, parts[i].n) == parts[i].n;
    }
    ok = ok && PortCoroSnapshotReadIO(st->coro_snap, io) == 0 &&
         SDL_TellIO(io) == (Sint64)len;
    if (!ok) {
        SDL_SetError("the state file does not match this build's layout");
    } else if (image != ImageAddress()) {
        uintptr_t start, end;
        uint64_t delta;
        ImageRange(&start, &end);
        delta = (uint64_t)start - image;
        for (i = 0; i < n; i++) {
            RelocateWords(parts[i].p, parts[i].n, image, image + (end - start),
                          delta);
        }
        PortCoroSnapshotRelocate(st->coro_snap, image, image + (end - start),
                                 delta);
    }
done:
    if (io != NULL) {
        SDL_CloseIO(io);
    }
    SDL_free(data);
    st->valid = ok;
    return ok ? 0 : -1;
}
