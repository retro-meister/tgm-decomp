/* Run at a fixed address, so state files can be restored in a later run
 * (savestate.c): a state holds the game's memory as it is, return addresses
 * and pointers into the executable included.
 *
 * Windows: the executable is linked without a relocation table
 * (CMakeLists.txt), so it always loads at its preferred base.
 *
 * macOS: executables must be position independent, but a process can be
 * started without address randomization, as debuggers do. On a randomized
 * start, the program replaces itself (same process) with a copy started that
 * way. If that fails it carries on: states then only load in the run that
 * saved them, and loading says why.
 *
 * Linux: the same, with the process's personality: it runs itself again
 * with address randomization off. */
#include "port.h"

#ifdef __APPLE__
#include <crt_externs.h>
#include <mach-o/dyld.h>
#include <spawn.h>
#include <stdio.h>
#include <stdlib.h>

#ifndef _POSIX_SPAWN_DISABLE_ASLR
#define _POSIX_SPAWN_DISABLE_ASLR 0x0100
#endif

void PortFixedAddress(char** argv) {
    posix_spawnattr_t attr;
    char path[4096];
    uint32_t size = sizeof(path);
    int err;

    if (_dyld_get_image_vmaddr_slide(0) == 0 ||
        getenv("TGM_RELAUNCHED") != NULL) {
        return;
    }
    if (_NSGetExecutablePath(path, &size) != 0 ||
        posix_spawnattr_init(&attr) != 0) {
        return;
    }
    posix_spawnattr_setflags(&attr,
                             POSIX_SPAWN_SETEXEC | _POSIX_SPAWN_DISABLE_ASLR);
    setenv("TGM_RELAUNCHED", "1", 1);
    err = posix_spawn(NULL, path, NULL, &attr, argv, *_NSGetEnviron());
    posix_spawnattr_destroy(&attr);
    fprintf(stderr, "[state] could not restart at a fixed address (%d)\n",
            err);
}
#elif defined(__linux__)
#include <stdio.h>
#include <stdlib.h>
#include <sys/personality.h>
#include <unistd.h>

void PortFixedAddress(char** argv) {
    int persona = personality(0xffffffff);

    if (persona == -1 || (persona & ADDR_NO_RANDOMIZE) ||
        getenv("TGM_RELAUNCHED") != NULL) {
        return;
    }
    if (personality((unsigned long)persona | ADDR_NO_RANDOMIZE) == -1) {
        fprintf(stderr, "[state] could not turn off address randomization\n");
        return;
    }
    setenv("TGM_RELAUNCHED", "1", 1);
    execv("/proc/self/exe", argv);
    fprintf(stderr, "[state] could not restart at a fixed address\n");
}
#else
void PortFixedAddress(char** argv) { (void)argv; }
#endif
