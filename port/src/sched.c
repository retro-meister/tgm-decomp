/* The game's task scheduler. The original (0x80051578-0x80051A68) is
 * hand-written assembly that saves and restores MIPS registers by hand, so
 * this is a rewrite on host coroutines with the same lists and the same
 * running order.
 *
 * Tasks live on five priority levels. Each level has a fixed number of slots,
 * a list of free slots and a list of running tasks. A new task goes to the
 * front of its level's running list. Once a frame the game calls the run
 * function, which walks the levels in order and resumes every task once; a
 * task runs until it yields or exits. */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#include "coro.h"

#define LEVEL_COUNT 5
#define TASK_COUNT (30 + 10 + 2 + 10 + 10)

typedef struct SchedTask {
    void (*entry)();
    uintptr_t args[4];
    PortCoro* co;
    struct SchedTask* prev; /* in the running list; next free slot otherwise */
    struct SchedTask* next;
    int level;
    int exited;
} SchedTask;

/* Slots per level, from the table at 0x80051A68. */
static const int level_size[LEVEL_COUNT] = {30, 10, 2, 10, 10};

static SchedTask tasks[TASK_COUNT];
static SchedTask* running[LEVEL_COUNT];
static SchedTask* unused[LEVEL_COUNT];
static SchedTask* current;
static PortCoro* runner;

static void Remove(SchedTask* t) {
    if (t->prev != NULL) {
        t->prev->next = t->next;
    } else {
        running[t->level] = t->next;
    }
    if (t->next != NULL) {
        t->next->prev = t->prev;
    }
    /* t->next is left alone so the run loop can still step past a task that
     * just exited, as the original does. */
    t->prev = unused[t->level];
    unused[t->level] = t;
}

static void Start(void* arg) {
    SchedTask* t = arg;
    t->entry(t->args[0], t->args[1], t->args[2], t->args[3]);
    t->exited = 1;
    PortCoroSwitch(runner);
    abort();
}

/* Init: every slot back on its level's free list. */
void func_80051578(void) {
    SchedTask* t = tasks;
    int level;
    int i;
    for (level = 0; level < LEVEL_COUNT; level++) {
        running[level] = NULL;
        unused[level] = NULL;
        for (i = 0; i < level_size[level]; i++, t++) {
            if (t == current) {
                fprintf(stderr, "scheduler reset from inside a task\n");
            } else {
                PortCoroDestroy(t->co);
            }
            t->co = NULL;
            t->level = level;
            t->exited = 0;
            t->next = NULL;
            t->prev = unused[level];
            unused[level] = t;
        }
    }
}

/* Run: resume every task once, level by level. */
void func_80051620(void) {
    int level;
    runner = PortCoroCurrent();
    for (level = 0; level < LEVEL_COUNT; level++) {
        SchedTask* t = running[level];
        while (t != NULL) {
            current = t;
            if (t->co == NULL) {
                t->co = PortCoroCreate(Start, t);
            }
            PortCoroSwitch(t->co);
            current = NULL;
            if (t->exited) {
                t->exited = 0;
                Remove(t);
                PortCoroDestroy(t->co);
                t->co = NULL;
            }
            t = t->next;
        }
    }
}

/* Create: start `entry` as a task on `level`. The four extra arguments are
 * handed to the task as its own arguments. Returns 0 when the level is full. */
uintptr_t func_80051738(void (*entry)(), int level, uintptr_t a, uintptr_t b,
                        uintptr_t c, uintptr_t d) {
    SchedTask* t;
    if (level < 0 || level >= LEVEL_COUNT || unused[level] == NULL) {
        return 0;
    }
    t = unused[level];
    unused[level] = t->prev;
    t->entry = entry;
    t->args[0] = a;
    t->args[1] = b;
    t->args[2] = c;
    t->args[3] = d;
    t->exited = 0;
    t->prev = NULL;
    t->next = running[level];
    if (t->next != NULL) {
        t->next->prev = t;
    }
    running[level] = t;
    return 1;
}

/* Exit: the current task ends. */
void func_80051854(void) {
    if (current == NULL) {
        return;
    }
    current->exited = 1;
    PortCoroSwitch(runner);
}

/* Yield: the current task waits for the next frame. */
void func_8005186C(void) {
    if (current == NULL) {
        return;
    }
    PortCoroSwitch(runner);
}

/* Sleep: yield `frames` times. */
void func_80051890(int frames) {
    while (--frames >= 0) {
        func_8005186C();
    }
}

#include <string.h>

typedef struct {
    SchedTask tasks[TASK_COUNT];
    SchedTask* running[LEVEL_COUNT];
    SchedTask* unused[LEVEL_COUNT];
    SchedTask* current;
    PortCoro* runner;
} PortSchedState;

size_t PortSchedStateSize(void) { return sizeof(PortSchedState); }

void PortSchedSaveState(void* dst) {
    PortSchedState s;
    memset(&s, 0, sizeof(s));
    memcpy(s.tasks, tasks, sizeof(tasks));
    memcpy(s.running, running, sizeof(running));
    memcpy(s.unused, unused, sizeof(unused));
    s.current = current;
    s.runner = runner;
    memcpy(dst, &s, sizeof(s));
}

void PortSchedLoadState(const void* src) {
    PortSchedState s;
    memcpy(&s, src, sizeof(s));
    memcpy(tasks, s.tasks, sizeof(tasks));
    memcpy(running, s.running, sizeof(running));
    memcpy(unused, s.unused, sizeof(unused));
    current = s.current;
    runner = s.runner;
}
