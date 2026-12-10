#ifndef PORT_CORO_H
#define PORT_CORO_H

#include <SDL3/SDL.h>

/* Coroutines: separate host stacks that run one at a time on the main OS
 * thread and switch only when asked. The BIOS threads (thread.c) and the
 * game's own task scheduler (sched.c) are both built on this. */
typedef struct PortCoro PortCoro;

/* The coroutine that is running now. The program's original stack counts as
 * one, so this never returns NULL. */
PortCoro* PortCoroCurrent(void);

/* Creates a coroutine that starts in entry(arg) the first time it is switched
 * to. entry must not return: it leaves by switching to another coroutine. */
PortCoro* PortCoroCreate(void (*entry)(void*), void* arg);

/* Suspends the current coroutine and resumes `to`. Returns when something
 * switches back. */
void PortCoroSwitch(PortCoro* to);

/* Frees a coroutine that is not running. */
void PortCoroDestroy(PortCoro* co);

/* Save-state snapshot of all non-main coroutines (must be called on main). */
typedef struct PortCoroSnapshot PortCoroSnapshot;
PortCoroSnapshot* PortCoroSnapshotCreate(void);
void PortCoroSnapshotDestroy(PortCoroSnapshot* snap);
int PortCoroSaveState(PortCoroSnapshot* snap, size_t* out_stack_bytes,
                      int* out_active_count);
int PortCoroLoadState(const PortCoroSnapshot* snap);
int PortCoroSnapshotWriteIO(const PortCoroSnapshot* snap, SDL_IOStream* io);
int PortCoroSnapshotReadIO(PortCoroSnapshot* snap, SDL_IOStream* io);
/* Moves the pointers in a snapshot read from a file that was saved with the
 * executable loaded at another address (savestate.c): every aligned 64-bit
 * word in [lo, hi) gets delta added. */
void PortCoroSnapshotRelocate(PortCoroSnapshot* snap, uint64_t lo, uint64_t hi,
                              uint64_t delta);
unsigned long long PortCoroHashState(void);

#endif
