/* Places where the arcade code relies on PlayStation memory behaving in a way
 * a PC's does not. */
#include "game.h"

/* The attract-mode demo starts a player (func_8001026C) before any real game
 * has given that player a ranking record, and clears unk_594->unk_13 through
 * the still-NULL pointer. On the board that writes a zero byte to address
 * 0x13, in the BIOS's low RAM. Here it gets a record of its own until the
 * game assigns the real one. */
static Unk594 unassigned_record[2];

void PortQuirksInit(void) {
    D_80176938[0].unk_594 = &unassigned_record[0];
    D_80176938[1].unk_594 = &unassigned_record[1];
}

#include <string.h>

size_t PortQuirksStateSize(void) { return sizeof(unassigned_record); }

void PortQuirksSaveState(void* dst) {
    memcpy(dst, unassigned_record, sizeof(unassigned_record));
}

void PortQuirksLoadState(const void* src) {
    memcpy(unassigned_record, src, sizeof(unassigned_record));
}
