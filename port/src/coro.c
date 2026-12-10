/* See coro.h.
 *
 * A coroutine is a stack from a fixed pool and a saved stack pointer. The
 * switch (coro_switch.S) pushes the callee-saved registers onto the current
 * stack, stores the stack pointer, loads the other one and pops its
 * registers, so everything a suspended coroutine needs is on its own stack
 * above its saved stack pointer. That makes a snapshot simple: the saved
 * stack pointer and the stack from there to the top. The pool sits at a
 * fixed place in the executable, so a restored stack is valid in place, and
 * in a later run once its pointers are moved to where the executable is
 * loaded then (savestate.c). */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef _WIN32
#include <windows.h>
#endif

#include <SDL3/SDL.h>

#include "coro.h"

#define STACK_SIZE (512 * 1024)
#define MAX_COROS 68

struct PortCoro {
    void* sp;
    void (*entry)(void*);
    void* arg;
    int in_use;
};

/* coro_switch.S: saves the current registers and stack pointer to *save,
 * then resumes the coroutine whose stack pointer is `to`. */
void PortCoroSwitchStacks(void** save, void* to);
/* The first frame of a new coroutine returns here, which calls entry(arg)
 * (held in two callee-saved registers). */
void PortCoroBoot(void);
void PortCoroBootFail(void) {
    fprintf(stderr, "coroutine entry returned\n");
    abort();
}

static PortCoro main_coro = {NULL, NULL, NULL, 1};
static PortCoro* current = &main_coro;
static PortCoro pool[MAX_COROS];
static unsigned char pool_stacks[MAX_COROS][STACK_SIZE]
    __attribute__((aligned(16)));

#ifdef _WIN32
/* Windows keeps the running stack's bounds in the thread block; stack probes
 * and exception handling read them, so they follow the switch. */
static void* main_stack_base;
static void* main_stack_limit;
static void* main_dealloc;
#define TEB_DEALLOCATION_STACK 0x1478

static void SetStackBounds(PortCoro* co) {
    NT_TIB* tib = (NT_TIB*)NtCurrentTeb();
    void** dealloc = (void**)((char*)tib + TEB_DEALLOCATION_STACK);
    if (main_stack_base == NULL) {
        main_stack_base = tib->StackBase;
        main_stack_limit = tib->StackLimit;
        main_dealloc = *dealloc;
    }
    if (co == &main_coro) {
        tib->StackBase = main_stack_base;
        tib->StackLimit = main_stack_limit;
        *dealloc = main_dealloc;
    } else {
        unsigned char* stack = pool_stacks[co - pool];
        tib->StackBase = stack + STACK_SIZE;
        tib->StackLimit = stack;
        *dealloc = stack;
    }
}
#endif

PortCoro* PortCoroCurrent(void) { return current; }

/* The register frame PortCoroSwitchStacks pops, laid out by architecture.
 * Returns the stack pointer to resume a new coroutine at. */
static void* InitialFrame(PortCoro* co) {
    uintptr_t top = (uintptr_t)(pool_stacks[co - pool] + STACK_SIZE);
    uintptr_t* frame;
#if defined(__aarch64__)
    /* x19-x28, x29, x30, d8-d15: 22 slots (176 bytes). */
    frame = (uintptr_t*)(top - 176);
    memset(frame, 0, 176);
    frame[0] = (uintptr_t)co->arg;   /* x19 */
    frame[1] = (uintptr_t)co->entry; /* x20 */
    frame[11] = (uintptr_t)PortCoroBoot; /* x30 */
#elif defined(__x86_64__) && defined(_WIN32)
    /* xmm6-xmm15 (168 bytes with padding), r15 r14 r13 r12 rsi rdi rbx rbp,
     * return address: 33 slots. */
    frame = (uintptr_t*)(top - 272);
    memset(frame, 0, 272);
    frame[21 + 2] = (uintptr_t)co->entry; /* r13 */
    frame[21 + 3] = (uintptr_t)co->arg;   /* r12 */
    frame[21 + 8] = (uintptr_t)PortCoroBoot;
#elif defined(__x86_64__)
    /* r15 r14 r13 r12 rbx rbp, return address: 7 slots. */
    frame = (uintptr_t*)(top - 64);
    memset(frame, 0, 64);
    frame[2] = (uintptr_t)co->entry; /* r13 */
    frame[3] = (uintptr_t)co->arg;   /* r12 */
    frame[6] = (uintptr_t)PortCoroBoot;
#else
#error "no coroutine switch for this architecture"
#endif
    return frame;
}

PortCoro* PortCoroCreate(void (*entry)(void*), void* arg) {
    int i;
    for (i = 0; i < MAX_COROS; i++) {
        PortCoro* co = &pool[i];
        if (!co->in_use) {
            co->in_use = 1;
            co->entry = entry;
            co->arg = arg;
            co->sp = InitialFrame(co);
            return co;
        }
    }
    fprintf(stderr, "PortCoroCreate: coroutine pool exhausted\n");
    abort();
}

void PortCoroSwitch(PortCoro* to) {
    PortCoro* from = current;
    if (to == from) {
        return;
    }
    current = to;
#ifdef _WIN32
    SetStackBounds(to);
#endif
    PortCoroSwitchStacks(&from->sp, to->sp);
}

void PortCoroDestroy(PortCoro* co) {
    if (co == NULL || co == current || co == &main_coro) {
        return;
    }
    co->in_use = 0;
    co->entry = NULL;
    co->arg = NULL;
    co->sp = NULL;
}

/* Snapshots. Slot records, then the live part of each stack in slot order. */
typedef struct {
    PortCoro coro;
    uint64_t used;
} SlotRecord;

struct PortCoroSnapshot {
    SlotRecord slots[MAX_COROS];
    unsigned char* blob;
    size_t blob_used;
};

static size_t LiveBytes(int i) {
    uintptr_t base = (uintptr_t)pool_stacks[i];
    uintptr_t top = base + STACK_SIZE;
    uintptr_t sp = (uintptr_t)pool[i].sp;
    return sp >= base && sp <= top ? (size_t)(top - sp) : STACK_SIZE;
}

PortCoroSnapshot* PortCoroSnapshotCreate(void) {
    PortCoroSnapshot* snap = calloc(1, sizeof(*snap));
    if (snap != NULL) {
        snap->blob = malloc((size_t)MAX_COROS * STACK_SIZE);
        if (snap->blob == NULL) {
            free(snap);
            return NULL;
        }
    }
    return snap;
}

void PortCoroSnapshotDestroy(PortCoroSnapshot* snap) {
    if (snap != NULL) {
        free(snap->blob);
        free(snap);
    }
}

int PortCoroSaveState(PortCoroSnapshot* snap, size_t* out_stack_bytes,
                      int* out_active_count) {
    int i;
    int active = 0;

    if (snap == NULL || current != &main_coro) {
        return -1;
    }
    snap->blob_used = 0;
    for (i = 0; i < MAX_COROS; i++) {
        SlotRecord* r = &snap->slots[i];
        r->coro = pool[i];
        r->used = 0;
        if (!pool[i].in_use) {
            continue;
        }
        active++;
        r->used = LiveBytes(i);
        memcpy(snap->blob + snap->blob_used,
               pool_stacks[i] + STACK_SIZE - r->used, r->used);
        snap->blob_used += r->used;
    }
    if (out_stack_bytes != NULL) {
        *out_stack_bytes = snap->blob_used;
    }
    if (out_active_count != NULL) {
        *out_active_count = active;
    }
    return 0;
}

int PortCoroLoadState(const PortCoroSnapshot* snap) {
    size_t off = 0;
    int i;

    if (snap == NULL || current != &main_coro) {
        return -1;
    }
    for (i = 0; i < MAX_COROS; i++) {
        const SlotRecord* r = &snap->slots[i];
        pool[i] = r->coro;
        if (r->coro.in_use) {
            memcpy(pool_stacks[i] + STACK_SIZE - r->used, snap->blob + off,
                   r->used);
            off += r->used;
        }
    }
    return 0;
}

int PortCoroSnapshotWriteIO(const PortCoroSnapshot* snap, SDL_IOStream* io) {
    return SDL_WriteIO(io, snap->slots, sizeof(snap->slots)) ==
                       sizeof(snap->slots) &&
                   SDL_WriteU64LE(io, snap->blob_used) &&
                   SDL_WriteIO(io, snap->blob, snap->blob_used) ==
                       snap->blob_used
               ? 0
               : -1;
}

int PortCoroSnapshotReadIO(PortCoroSnapshot* snap, SDL_IOStream* io) {
    Uint64 used = 0;
    uint64_t sum = 0;
    int i;

    if (SDL_ReadIO(io, snap->slots, sizeof(snap->slots)) !=
            sizeof(snap->slots) ||
        !SDL_ReadU64LE(io, &used) || used > (uint64_t)MAX_COROS * STACK_SIZE) {
        return -1;
    }
    for (i = 0; i < MAX_COROS; i++) {
        if (snap->slots[i].used > STACK_SIZE) {
            return -1;
        }
        sum += snap->slots[i].used;
    }
    if (sum != used || SDL_ReadIO(io, snap->blob, used) != used) {
        return -1;
    }
    snap->blob_used = used;
    return 0;
}

unsigned long long PortCoroHashState(void) {
    unsigned long long h = 14695981039346656037ULL;
    int i;
    for (i = 0; i < MAX_COROS; i++) {
        const unsigned char* p;
        size_t k, live;
        h ^= (unsigned long long)pool[i].in_use;
        h *= 1099511628211ULL;
        if (!pool[i].in_use) {
            continue;
        }
        live = LiveBytes(i);
        p = pool_stacks[i] + STACK_SIZE - live;
        for (k = 0; k < live; k++) {
            h ^= p[k];
            h *= 1099511628211ULL;
        }
    }
    return h;
}

static void RelocateWord(void* p, uint64_t lo, uint64_t hi, uint64_t delta) {
    uint64_t w;
    memcpy(&w, p, 8);
    if (w >= lo && w < hi) {
        w += delta;
        memcpy(p, &w, 8);
    }
}

void PortCoroSnapshotRelocate(PortCoroSnapshot* snap, uint64_t lo, uint64_t hi,
                              uint64_t delta) {
    size_t i;
    for (i = 0; i < MAX_COROS; i++) {
        RelocateWord(&snap->slots[i].coro.sp, lo, hi, delta);
        RelocateWord(&snap->slots[i].coro.entry, lo, hi, delta);
        RelocateWord(&snap->slots[i].coro.arg, lo, hi, delta);
    }
    for (i = 0; i + 8 <= snap->blob_used; i += 8) {
        RelocateWord(snap->blob + i, lo, hi, delta);
    }
}
