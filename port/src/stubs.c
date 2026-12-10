/* Odds and ends the port needs in place of files it leaves out. */
#include <stdio.h>

/* Defined in src/test/rom_writer.c, which the port leaves out. */
void *g_cur_thread;

void PortBreak(int code) {
    fprintf(stderr, "[break] %d\n", code);
}
