#ifndef GAME_H
#define GAME_H

#include "common.h"
#include "psyq.h"

/* Core per-player gameplay state (fields filled in as functions are matched). */
typedef struct {
    u8 pad_00[0x24];
    u8 unk_24;
    u8 pad_25[0x0B];
    u32 flags;
    u8 pad_34[0x66];
    u16 unk_9A;
    u16 unk_9C;
    u8 pad_9E[0x1E];
    s16 field[22][12]; /* +0xBC: 10x20 playfield with 1-cell border */
} PlayerState;

/* Confirmed globals */
extern MATRIX *D_801C1218;
extern s32 D_800747F8;
extern u8 D_800747FC[4];
extern u8 D_80074800[4];
extern u16 D_801C1204;
extern u32 D_801C005C;
extern u8 D_801C0068;
extern u8 D_80172301;
extern s16 D_801859B4;
extern s16 D_801859B6;
extern s16 D_801C120C;
extern s16 D_801C5CA0;

/* Matched game functions */
s32 rng_step(s32 *seed, s32 advance);

#endif
