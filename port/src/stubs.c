/* Odds and ends the port needs in place of files it leaves out. */
#include <stdio.h>

/* Defined in rom_writer.c, which the port leaves out. */
void *D_801711D4;

void PortBreak(int code) {
    fprintf(stderr, "[break] %d\n", code);
}
