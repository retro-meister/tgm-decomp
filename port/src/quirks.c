/* Places where the arcade code relies on PlayStation memory behaving in a way
 * a PC's does not. */
#include "game.h"

/* The attract-mode demo starts a player (Player_Reset) before any real game
 * has given that player a ranking record, and clears name_entry->active through
 * the still-NULL pointer. On the board that writes a zero byte to address
 * 0x13, in the BIOS's low RAM. Here it gets a record of its own until the
 * game assigns the real one. */
static NameEntry unassigned_record[2];

void PortQuirksInit(void) {
    g_players[0].name_entry = &unassigned_record[0];
    g_players[1].name_entry = &unassigned_record[1];
}

#include <string.h>

size_t PortQuirksStateSize(void) { return sizeof(unassigned_record); }

void PortQuirksSaveState(void* dst) {
    memcpy(dst, unassigned_record, sizeof(unassigned_record));
}

void PortQuirksLoadState(const void* src) {
    memcpy(unassigned_record, src, sizeof(unassigned_record));
}
