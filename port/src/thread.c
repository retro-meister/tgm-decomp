/* PSY-Q's OpenTh / ChangeTh / CloseTh on host coroutines. The BIOS keeps a
 * small table of thread control blocks; entry 0 is the program's main flow
 * and a descriptor is 0xFF000000 plus the entry's index. The stack and gp a
 * caller passes are PS1 addresses and are not used: each thread gets a host
 * stack. */
#include <stdio.h>
#include <stdlib.h>

#include "coro.h"

#define THREAD_COUNT 4
#define DESC_BASE 0xFF000000ul

typedef struct {
    PortCoro* co;
    int open;
    unsigned long (*func)();
} HostThread;

static HostThread threads[THREAD_COUNT];
static int current;

long ChangeTh(unsigned long thread);

static void Run(void* arg) {
    HostThread* t = arg;
    t->func();
    /* A PS1 thread that returns from its entry runs off into nothing. Here
     * it ends and the main flow carries on. */
    t->open = 0;
    ChangeTh(DESC_BASE);
    abort();
}

static void Setup(void) {
    if (!threads[0].open) {
        threads[0].open = 1;
        threads[0].co = PortCoroCurrent();
    }
}

unsigned long OpenTh(unsigned long (*func)(), unsigned long sp,
                     unsigned long gp) {
    int i;
    (void)sp;
    (void)gp;
    Setup();
    for (i = 1; i < THREAD_COUNT; i++) {
        HostThread* t = &threads[i];
        if (t->open || i == current) {
            continue;
        }
        /* The entry's last user closed it, possibly from inside it, so its
         * stack is only released now that it can no longer be running. */
        PortCoroDestroy(t->co);
        t->func = func;
        t->co = PortCoroCreate(Run, t);
        t->open = 1;
        return DESC_BASE | i;
    }
    fprintf(stderr, "OpenTh: no free thread\n");
    return -1;
}

void CloseTh(int thread) {
    unsigned i = (unsigned)thread & 0xFFFF;
    if (((unsigned long)(unsigned)thread & DESC_BASE) != DESC_BASE || i == 0 ||
        i >= THREAD_COUNT) {
        return;
    }
    threads[i].open = 0;
}

long ChangeTh(unsigned long thread) {
    unsigned i = thread & 0xFFFF;
    Setup();
    if ((thread & DESC_BASE) != DESC_BASE || i >= THREAD_COUNT ||
        threads[i].co == NULL) {
        fprintf(stderr, "ChangeTh: bad thread %08lx\n", thread);
        return 0;
    }
    if ((int)i != current) {
        current = i;
        PortCoroSwitch(threads[i].co);
    }
    return 1;
}

#include <string.h>

typedef struct {
    HostThread threads[THREAD_COUNT];
    int current;
} PortThreadState;

size_t PortThreadStateSize(void) { return sizeof(PortThreadState); }

void PortThreadSaveState(void* dst) {
    PortThreadState s;
    memset(&s, 0, sizeof(s));
    memcpy(s.threads, threads, sizeof(threads));
    s.current = current;
    memcpy(dst, &s, sizeof(s));
}

void PortThreadLoadState(const void* src) {
    PortThreadState s;
    memcpy(&s, src, sizeof(s));
    memcpy(threads, s.threads, sizeof(threads));
    current = s.current;
}
