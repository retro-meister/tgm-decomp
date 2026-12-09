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

#else

#define _XOPEN_SOURCE 700
#define _DARWIN_C_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <ucontext.h>

#include "coro.h"

#define STACK_SIZE (512 * 1024)

struct PortCoro {
    ucontext_t ctx;
    void* stack;
    void (*entry)(void*);
    void* arg;
};

static PortCoro main_coro;
static PortCoro* current = &main_coro;

static void Start(void) {
    PortCoro* co = current;
    co->entry(co->arg);
    fprintf(stderr, "coroutine entry returned\n");
    abort();
}

PortCoro* PortCoroCurrent(void) { return current; }

PortCoro* PortCoroCreate(void (*entry)(void*), void* arg) {
    PortCoro* co = calloc(1, sizeof(*co));
    co->entry = entry;
    co->arg = arg;
    co->stack = malloc(STACK_SIZE);
    getcontext(&co->ctx);
    co->ctx.uc_stack.ss_sp = co->stack;
    co->ctx.uc_stack.ss_size = STACK_SIZE;
    co->ctx.uc_link = NULL;
    makecontext(&co->ctx, Start, 0);
    return co;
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
    free(co->stack);
    free(co);
}

#endif
