#ifndef GAME_H
#define GAME_H

#include "common.h"
#include "psyq.h"

/* Core per-player gameplay state (fields filled in as functions are matched). */
typedef struct {
    u8 pad_00[0xBC];
    s16 field[22][12]; /* +0xBC: 10x20 playfield with 1-cell border */
} PlayerState;

/* Matched game functions */
s32 rng_step(s32 *seed, s32 advance);

#endif
