#ifndef GAME_H
#define GAME_H

#include "common.h"
#include "psyq.h"

/* Core per-player gameplay state (fields filled in as functions are matched). */
typedef struct {
    u8 pad_00[0x24];
    u8 unk_24;
    u8 unk_25;
    u8 pad_26[0x0A];
    u32 flags;
    u8 unk_34;
    u8 pad_35[0x2D];
    u16 unk_62;
    u8 pad_64[0x02];
    u16 unk_66;
    u8 pad_68[0x12];
    s16 unk_7A;
    u8 pad_7C[0x1E];
    u16 unk_9A;
    u16 unk_9C;
    u16 unk_9E;
    u8 pad_A0[0x02];
    s16 unk_A2;
    u8 pad_A4[0x02];
    s16 unk_A6;
    u8 pad_A8[0x14];
    s16 field[22][12]; /* +0xBC: 10x20 playfield with 1-cell border */
} PlayerState;

typedef struct {
    u8 active;
    u8 step;
    u8 type;
    u8 arg;
    u8 unk_04[4];
    s16 unk_08[4];
} EffectState;

/* Confirmed globals */
extern MATRIX *D_801C1218;
extern MATRIX *D_80170298;
extern MATRIX *D_801C1200;
extern MATRIX *D_801C2148;
extern EffectState D_801C0158;
extern s32 g_grade_score_table[18];
extern s16 D_80073CC4[10];
extern s32 D_800747F8;
extern u8 D_800747FC[4];
extern u8 D_80074800[4];
extern u16 D_801C1204;
extern s32 D_801C1208;
extern u32 D_801C005C;
extern u8 D_801C0068;
extern u8 D_80172301;
extern u16 D_801859F0;
extern s16 D_801859B4;
extern s16 D_801859B6;
extern s16 D_801C120C;
extern s16 D_801C5CA0;

/* Matched game functions */
s32 rng_step(s32 *seed, s32 advance);

#endif
