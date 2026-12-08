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
    u8 pad_35[0x01];
    u8 unk_36;
    u8 unk_37;
    u8 pad_38[0x1C];
    u32 unk_54;
    u32 unk_58;
    u32 score;
    u8 pad_60[0x02];
    u16 unk_62;
    u16 grade;
    u16 unk_66;
    u8 unk_68;
    u8 pad_69[0x07];
    u32 unk_70;
    u8 pad_74[0x04];
    s16 unk_78[4];
    s16 unk_80[4];
    s16 unk_88[4];
    s16 unk_90[4];
    u8 unk_98;
    u8 pad_99[0x01];
    u16 unk_9A;
    u16 unk_9C;
    u16 unk_9E;
    u8 pad_A0[0x02];
    s16 unk_A2;
    u8 pad_A4[0x02];
    s16 unk_A6;
    u16 unk_A8;
    u8 pad_AA[0x01];
    u8 unk_AB;
    u8 pad_AC[0x10];
    s16 field[22][12]; /* +0xBC: 10x20 playfield with 1-cell border */
    u8 pad_2CC[0xC0];
    s16 state;
    u8 pad_38E[0x21A];
} PlayerState;

typedef struct {
    u8 active;
    u8 step;
    u8 type;
    u8 arg;
    u8 unk_04[4];
    s16 unk_08[4];
} EffectState;

typedef struct {
    u8 flags;
    u8 unk_01;
    s16 unk_02;
    u8 coins[2];
    u8 credits[2];
    u8 unk_08;
    u8 unk_09;
    s16 unk_0A;
    s16 unk_0C;
    u8 pad_0E[2];
    s32 unk_10;
    s32 unk_14;
    s32 unk_18;
} CoinState;

typedef struct {
    s16 unk_00;
    s16 unk_02;
    s32 unk_04;
    u8 pad_08[0x04];
    s32 unk_0C;
    u8 pad_10[0x38];
    u16 state[8];
    u16 unk_58;
    u16 unk_5A;
} Process;

/* Pooled game object (D_80185BE0, 0x6A entries); fields past the header are per-type work data. */
typedef struct Object {
    u8 active;
    u8 unk_01;
    u8 type;
    u8 arg;
    u8 state;
    u8 pad_05[0x03];
    u16 unk_08;
    u16 unk_0A;
    u8 pad_0C[0x02];
    s16 unk_0E;
    u8 pad_10[0x9A];
    s16 unk_AA;
    u8 pad_AC[0x02];
    s16 unk_AE;
    u8 pad_B0[0x08];
    PlayerState *owner;
    u8 pad_BC[0x810];
} Object;

typedef Object Task;

/* Cooperative thread record; three live at a fixed address. */
typedef struct {
    u16 flags;
    s16 timer;
    s32 id;
    u32 stack;
    u8 pad_0C[0x04];
    s32 stack_size;
    u8 pad_14[0x6C];
} Thread;

#define THREADS ((Thread *)0x801F2000)

typedef struct {
    s16 px;
    s16 py;
    s16 cx;
    s16 cy;
} TimPos;

typedef struct {
    SPRT sprt[2];
    DR_TPAGE tpage[2];
} SprtPair;

typedef struct {
    s16 unk_00;
    s16 sp;
    MATRIX stack[1];
} MatrixStack;

/* Confirmed globals */
extern MatrixStack *D_80185848;
extern PlayerState D_80176938[2];
extern CoinState D_80172378;
extern Process *D_801711D4;
extern MATRIX *D_801C11FC;
extern MATRIX *D_801C1214;
extern s16 D_8012B568[][3];
extern s32 D_80072C78[];
extern u16 D_801C2120[2];
extern u16 D_801C2128[2];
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

extern u16 D_80179474;
extern s32 D_80179770;
extern u8 D_801C007A;
extern void func_8006029C(MATRIX *a, MATRIX *b);

/* Game functions */
void func_80020120(s32 arg0, s32 arg1);
void func_800202C4(s32 arg0, s32 arg1);
void func_8003F028(s32 arg0, s32 arg1, s32 arg2);
s32 func_8003F4F4(void *dst, char *name);
Object *func_8004FDF4(void);
void func_8004FE30();
void func_80055CAC(s32 arg0);
void func_80055CBC(u32 arg0);
void func_80055CCC(void);
void func_80055CDC(void);
void func_8005881C(void *p, s32 abe);
s32 func_8005FA5C(s32 a);
s32 func_8005FB2C(s32 a);

/* Matched game functions */
s32 rng_step(s32 *seed, s32 advance);

#endif
