#include <stdio.h>
#include <string.h>

#include <psyz.h>

#include "port.h"

/* tgmj [rom-set] [--check-rom]
 * rom-set is a folder, a .zip or a .7z. --check-rom loads it and exits. */
int main(int argc, char** argv) {
    const char* rom = NULL;
    int check = 0;
    int i;

    for (i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--check-rom") == 0) {
            check = 1;
        } else {
            rom = argv[i];
        }
    }
    if (PortRomLoad(rom) != 0) {
        return 1;
    }
    if (check) {
        printf("ROM set OK\n");
        return 0;
    }
    if (PortControlInit() != 0) {
        return 1;
    }
    PortFrameInit();
    PortQuirksInit();
    PortInputInit();
    PortTestInit();
    PortRunAheadInit();
    PortSoundInit();
    return game_main();
}
