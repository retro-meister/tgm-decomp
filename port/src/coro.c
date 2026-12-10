/* See coro.h. ucontext on macOS and Linux, fibers on Windows. */
#ifdef _WIN32

#include <stdio.h>
#include <stdlib.h>
#include <windows.h>

#include "coro.h"

#define STACK_SIZE (512 * 1024)

struct PortCoro {
    void* fiber;
    void (*entry)(void*);
    void* arg;
};

static PortCoro main_coro;
static PortCoro* current;

static void CALLBACK Start(void* param) {
    PortCoro* co = param;
    co->entry(co->arg);
    fprintf(stderr, "coroutine entry returned\n");
    abort();
}

PortCoro* PortCoroCurrent(void) {
    if (current == NULL) {
        main_coro.fiber = ConvertThreadToFiber(NULL);
        current = &main_coro;
    }
    return current;
}

PortCoro* PortCoroCreate(void (*entry)(void*), void* arg) {
    PortCoro* co = calloc(1, sizeof(*co));
    PortCoroCurrent();
    co->entry = entry;
    co->arg = arg;
    co->fiber = CreateFiber(STACK_SIZE, Start, co);
    return co;
}

void PortCoroSwitch(PortCoro* to) {
    if (to == PortCoroCurrent()) {
        return;
    }
    current = to;
    SwitchToFiber(to->fiber);
}

void PortCoroDestroy(PortCoro* co) {
    if (co == NULL || co == current || co == &main_coro) {
        return;
    }
    DeleteFiber(co->fiber);
    free(co);
}

PortCoroSnapshot* PortCoroSnapshotCreate(void) { return NULL; }
void PortCoroSnapshotDestroy(PortCoroSnapshot* snap) { (void)snap; }
int PortCoroSaveState(PortCoroSnapshot* snap, size_t* out_stack_bytes,
                      int* out_active_count) {
    (void)snap;
    (void)out_stack_bytes;
    (void)out_active_count;
    return -1;
}
int PortCoroLoadState(const PortCoroSnapshot* snap) {
    (void)snap;
    return -1;
}
unsigned long long PortCoroHashState(void) { return 0; }

#else

#define _XOPEN_SOURCE 700
#define _DARWIN_C_SOURCE
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ucontext.h>

#include "coro.h"

#define STACK_SIZE (512 * 1024)
#define MAX_COROS 68
#define STACK_REDZONE 512

struct PortCoro {
    ucontext_t ctx;
    void* stack;
    void (*entry)(void*);
    void* arg;
    int in_use;
};

static PortCoro main_coro;
static PortCoro* current = &main_coro;
static PortCoro pool[MAX_COROS];
static unsigned char pool_stacks[MAX_COROS][STACK_SIZE]
    __attribute__((aligned(16)));

static void Start(void) {
    PortCoro* co = current;
    co->entry(co->arg);
    fprintf(stderr, "coroutine entry returned\n");
    abort();
}

PortCoro* PortCoroCurrent(void) { return current; }

PortCoro* PortCoroCreate(void (*entry)(void*), void* arg) {
    int i;
    for (i = 0; i < MAX_COROS; i++) {
        if (!pool[i].in_use) {
            PortCoro* co = &pool[i];
            memset(co, 0, sizeof(*co));
            co->in_use = 1;
            co->entry = entry;
            co->arg = arg;
            co->stack = pool_stacks[i];
            getcontext(&co->ctx);
            co->ctx.uc_stack.ss_sp = co->stack;
            co->ctx.uc_stack.ss_size = STACK_SIZE;
            co->ctx.uc_link = NULL;
            makecontext(&co->ctx, Start, 0);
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
    swapcontext(&from->ctx, &to->ctx);
}

void PortCoroDestroy(PortCoro* co) {
    if (co == NULL || co == current || co == &main_coro) {
        return;
    }
    co->in_use = 0;
    co->entry = NULL;
    co->arg = NULL;
}

struct PortCoroSnapshot {
    ucontext_t ctx[MAX_COROS];
    void (*entry[MAX_COROS])(void*);
    void* arg[MAX_COROS];
    int in_use[MAX_COROS];
    size_t stack_used[MAX_COROS];
    size_t stack_off[MAX_COROS];
    unsigned char* stack_blob;
    size_t stack_blob_cap;
    size_t stack_blob_used;
};

static size_t CoroStackUsedBytes(const PortCoro* co, int idx) {
    uintptr_t base = (uintptr_t)pool_stacks[idx];
    uintptr_t top = base + STACK_SIZE;
    uintptr_t sp = 0;
#if defined(__APPLE__) && defined(__aarch64__)
    if (co->ctx.uc_mcontext != NULL) {
        sp = (uintptr_t)co->ctx.uc_mcontext->__ss.__sp;
    }
#elif defined(__APPLE__) && defined(__x86_64__)
    if (co->ctx.uc_mcontext != NULL) {
        sp = (uintptr_t)co->ctx.uc_mcontext->__ss.__rsp;
    }
#endif
    if (sp >= base && sp <= top) {
        uintptr_t low = (sp > base + STACK_REDZONE) ? (sp - STACK_REDZONE) : base;
        return (size_t)(top - low);
    }
    return STACK_SIZE;
}

PortCoroSnapshot* PortCoroSnapshotCreate(void) {
    PortCoroSnapshot* snap = calloc(1, sizeof(*snap));
    if (snap != NULL) {
        snap->stack_blob_cap = 256 * 1024;
        snap->stack_blob = malloc(snap->stack_blob_cap);
        if (snap->stack_blob == NULL) {
            free(snap);
            return NULL;
        }
    }
    return snap;
}

void PortCoroSnapshotDestroy(PortCoroSnapshot* snap) {
    if (snap != NULL) {
        free(snap->stack_blob);
        free(snap);
    }
}

int PortCoroSaveState(PortCoroSnapshot* snap, size_t* out_stack_bytes,
                      int* out_active_count) {
    int i;
    int active = 0;
    size_t total_stack = 0;

    if (snap == NULL || current != &main_coro) {
        return -1;
    }
    snap->stack_blob_used = 0;
    for (i = 0; i < MAX_COROS; i++) {
        snap->in_use[i] = pool[i].in_use;
        if (!pool[i].in_use) {
            snap->stack_used[i] = 0;
            snap->stack_off[i] = 0;
            continue;
        }
        active++;
        snap->ctx[i] = pool[i].ctx;
        snap->entry[i] = pool[i].entry;
        snap->arg[i] = pool[i].arg;
        {
            size_t used = CoroStackUsedBytes(&pool[i], i);
            uintptr_t top = (uintptr_t)pool_stacks[i] + STACK_SIZE;
            if (snap->stack_blob_used + used > snap->stack_blob_cap) {
                size_t new_cap = snap->stack_blob_cap * 2;
                while (new_cap < snap->stack_blob_used + used) {
                    new_cap *= 2;
                }
                unsigned char* nb = realloc(snap->stack_blob, new_cap);
                if (nb == NULL) {
                    return -1;
                }
                snap->stack_blob = nb;
                snap->stack_blob_cap = new_cap;
            }
            snap->stack_off[i] = snap->stack_blob_used;
            snap->stack_used[i] = used;
            memcpy(snap->stack_blob + snap->stack_blob_used,
                   (const void*)(top - used), used);
            snap->stack_blob_used += used;
            total_stack += used;
        }
    }
    if (out_stack_bytes != NULL) {
        *out_stack_bytes = total_stack;
    }
    if (out_active_count != NULL) {
        *out_active_count = active;
    }
    return 0;
}

int PortCoroLoadState(const PortCoroSnapshot* snap) {
    int i;
    if (snap == NULL || current != &main_coro) {
        return -1;
    }
    for (i = 0; i < MAX_COROS; i++) {
        pool[i].in_use = snap->in_use[i];
        pool[i].stack = pool_stacks[i];
        if (!snap->in_use[i]) {
            pool[i].entry = NULL;
            pool[i].arg = NULL;
            continue;
        }
        pool[i].entry = snap->entry[i];
        pool[i].arg = snap->arg[i];
        pool[i].ctx = snap->ctx[i];
#ifdef __APPLE__
        pool[i].ctx.uc_mcontext = &pool[i].ctx.__mcontext_data;
#endif
        {
            uintptr_t top = (uintptr_t)pool_stacks[i] + STACK_SIZE;
            memcpy((void*)(top - snap->stack_used[i]),
                   snap->stack_blob + snap->stack_off[i], snap->stack_used[i]);
        }
    }
    return 0;
}

unsigned long long PortCoroHashState(void) {
    unsigned long long h = 14695981039346656037ULL;
    int i;
    for (i = 0; i < MAX_COROS; i++) {
        h ^= (unsigned long long)pool[i].in_use;
        h *= 1099511628211ULL;
        if (!pool[i].in_use) {
            continue;
        }
        uintptr_t base = (uintptr_t)pool_stacks[i];
        uintptr_t top = base + STACK_SIZE;
        uintptr_t sp = base;
#if defined(__APPLE__) && defined(__aarch64__)
        if (pool[i].ctx.uc_mcontext != NULL) {
            sp = (uintptr_t)pool[i].ctx.uc_mcontext->__ss.__sp;
        }
#elif defined(__APPLE__) && defined(__x86_64__)
        if (pool[i].ctx.uc_mcontext != NULL) {
            sp = (uintptr_t)pool[i].ctx.uc_mcontext->__ss.__rsp;
        }
#endif
        if (sp < base || sp > top) {
            sp = base;
        }
        size_t live = (size_t)(top - sp);
        const unsigned char* p = (const unsigned char*)sp;
        size_t k;
        for (k = 0; k < live; k++) {
            h ^= p[k];
            h *= 1099511628211ULL;
        }
    }
    return h;
}

#endif
