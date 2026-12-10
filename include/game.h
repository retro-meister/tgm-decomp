#ifndef GAME_H
#define GAME_H

#include "common.h"
#include "psyq.h"

typedef union {
    s32 l;
    struct {
        u16 lo;
        s16 hi;
    } w;
} Fixed;

typedef struct NameEntry {
    u8 state;
    u8 pad_01[0x3];
    s16 timer;
    s16 hold_right;
    s16 hold_left;
    s16 repeat_right;
    s16 repeat_left;
    char name[5];
    u8 active;
    u8 rank;
    u8 pad_15;
    s16 cursor;
    s16 idx;
} NameEntry;

typedef struct {
    s32 unused_00;
    s32 item;
    s32 unused_08;
} ItemSlot;

/* Core per-player gameplay state (fields filled in as functions are matched). */
typedef struct {
    MATRIX mat;
    void *other;
    u8 mode;
    u8 phase;
    u8 unused_26;
    u8 unused_27;
    s16 timer;
    s16 sub_timer;
    u8 pad_2C[0x04];
    u32 flags;
    u8 index;
    u8 bravos;
    u8 item_col;
    u8 item_row;
    s16 item_counter;
    u16 clear_hold_frames;
    s16 lock_delay;
    s16 unused_3E;
    s32 seed;
    u8 history[8];
    s32 clear_rows;
    s32 combo;
    u32 time;
    u32 grade_time;
    u32 score;
    s16 lines;
    u16 level;
    u16 grade;
    u16 section;
    u8 gm_checks;
    u8 pad_69[0x03];
    s32 lock_flash;
    u32 next_grade_score;
    s16 clear_score;
    u16 piece_count;
    s16 field_rot[4];
    s16 field_offset[4];
    s16 field_pivot_rot[4];
    s16 field_pivot[4];
    s16 item;
    s16 next_piece;
    s16 piece;
    s16 rot;
    Fixed x;
    Fixed y;
    u16 danger_blocks;
    u8 garbage_count;
    u8 active_item;
    s32 transform_piece;
    u8 pad_B0[0x0C];
    s16 field[22][12]; /* +0xBC: 10x20 playfield with 1-cell border */
    s16 garbage[8][10];
    u8 pad_36C[0x14];
    u32 item_bag;
    s32 item_bag_count;
    ItemSlot item_slot;
    u8 pad_394[0x200];
    struct NameEntry *name_entry;
    s32 doubles;
    s32 triples;
    s32 tetrises;
    s16 field_scale_x;
    s16 field_scale_y;
} PlayerState;

/* Work area of a task slot: 0x400 bytes on the board, room for the larger host primitives in the port. */
#ifdef __psyz
#include <stddef.h>
#define TASK_WORK_SIZE 0x600
typedef union {
    u8 b[TASK_WORK_SIZE];
    void *align;
} TaskWork;

#define TASK_LAYOUT(T, owner) typedef char T##_layout_check[offsetof(T, owner) == 0x10 + TASK_WORK_SIZE ? 1 : -1]
#else
typedef u8 TaskWork[0x400];
#define TASK_LAYOUT(T, owner) typedef char T##_layout_check[1]
#endif

/* A value the original reads just past the end of a table, where the board finds the next
 * variable. The port stores it after the table. */
#ifdef __psyz
#define OVERREAD(x) , x
#else
#define OVERREAD(x)
#endif

typedef struct {
    u8 active;
    u8 step;
    u8 type;
    u8 arg;
    u8 steps[4];
    s16 timers[4];
} EffectState;

typedef union {
    s16 both;
    u8 p[2];
} CoinPair;

typedef struct {
    u8 flags;
    u8 service_state;
    CoinPair state;
    u8 coins[2];
    u8 credits[2];
    u8 meter_state;
    u8 meter_timer;
    s16 meter_pending;
    CoinPair timer;
    u8 pad_0E[2];
    s32 coin_counter;
    s32 service_counter;
    s32 freeplay_counter;
} CoinState;

typedef struct {
    s16 flags;
    s16 timer;
    s32 id;
    u8 *stack;
    void (*entry)(void);
    s32 stack_size;
    u8 pad_14[0x34];
    u16 state[8];
    s16 work[8];
    u8 saved_seed;
    u8 pad_69[0x17];
} Process;

/* Pooled game object (g_objects, 0x6A entries); fields past the header are per-type work data. */
typedef struct Object {
    u8 active;
    u8 pad_01;
    u8 type;
    u8 arg;
    u8 state;
    u8 pad_05[0x03];
    union {
        struct {
            u16 row;
            u16 col;
            s16 cell;
        } debris;
        struct {
            u16 timer;
        } timed;
        struct {
            u16 timer;
            u16 radius;
        } burst;
        struct {
            u16 radius;
        } item_activate;
        struct {
            u16 timer;
            u16 radius;
            s16 unused_0C;
            s16 angle;
        } firework;
        struct {
            u16 pad_08[3];
            s16 play_flag;
        } secret_grade;
        struct {
            u16 x;
            u16 y;
        } grade_up;
    } u;
    u8 pad_10[0x9A];
    s16 pos_x;
    u8 pad_AC[0x02];
    s16 pos_y;
    u8 pad_B0[0x08];
    PlayerState *owner;
#ifdef __psyz
    u8 pad_BC[0x1800];
#else
    u8 pad_BC[0x810];
#endif
} Object;

typedef Object Task;

/* Cooperative thread record; three live at a fixed address. */
typedef struct {
    u16 flags;
    s16 timer;
    s32 id;
    u8 *stack;
    void (*entry)(void);
    s32 stack_size;
    u8 pad_14[0x6C];
} Thread;

#define THREADS ((Thread *)RAM_PTR(0x801F2000))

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
    s16 pad_00;
    s16 sp;
    MATRIX stack[1];
} MatrixStack;

typedef struct {
    SPRT small[64];
    SPRT big[32];
} TextPrims;

typedef struct {
    RECT rect;
    u32 pad_08;
    u16 clut[16];
    u32 stp_mask;
    s16 r[16];
    s16 dr[16];
    s16 g[16];
    s16 dg[16];
    s16 b[16];
    s16 db[16];
    s16 count;
    s16 frames;
} ClutFade;

typedef struct {
    u8 region;
    u8 allow_slowdown;
    u8 test_mode;
    u8 attract;
    u8 pad_04;
    u8 pad_05;
    u8 hud_hidden;
    u8 pad_07;
    s32 ranking_after_game;
    u8 pad_0C[0x02];
    u8 credit_pool[2];
    u8 pad_10[0x02];
    u8 eeprom_busy;
    u8 demo_index;
} SysConfig;

/* Confirmed globals */
extern ClutFade g_clut_fades[];
extern TextPrims g_status_text[2];
extern MatrixStack *g_matrix_stack;
typedef struct {
    u8 func_index;
    u8 scene;
    u8 state;
    u8 sub;
    s16 timer;
    s16 round_winner;
    u8 pad_08[0x02];
    s16 winner_presses;
    u8 bg;
    u8 round;
    u8 wins[2];
    u8 win_streak;
    u8 bgm_level;
    u8 pad_12[0x02];
    s32 unused_14;
    s32 field_x[2];
    s16 field_y1;
    s16 field_y2;
    u8 pad_24[0x04];
} SceneState;

typedef struct {
    SPRT spr[14][2];
} PlayerHud;

typedef struct {
    PlayerHud hud[2];
    DR_TPAGE tpage[2];
} HudPrims;

extern PlayerState g_players[2];
extern HudPrims g_hud;
#ifdef __psyz
#define HUD_COIN_STATE(h) (&g_coin)
#else
#define HUD_COIN_STATE(h) ((CoinState *)(h) - 1)
#endif
extern CoinState g_coin;
extern Process *g_cur_thread;

typedef struct {
    DISPENV disp;
    DRAWENV draw;
    OT_TYPE ot[0x41A];
} DB;

#define DB_BUF ((DB *)RAM_PTR(0x801E8000))

extern DB *g_db;
void Ot_AddPrim(OT_TYPE *ot, void *prim);
void Model_Draw(void *model, OT_TYPE *ot, s32 idx);

typedef struct {
    s16 count;
    s16 type;
#ifdef __psyz
    s32 host_pad;
#endif
} PrimHeader;

typedef struct {
    POLY_FT4 prim[2];
    SVECTOR v[4];
    u8 pad_70[0x08];
} CellPrim;

typedef struct {
    POLY_F4 prim[2];
    u8 pad_30[0x04];
    SVECTOR v[4];
    u8 pad_54[0x08];
} BarPrim;

typedef struct {
    POLY_G4 prim[2];
    u8 pad_48[0x04];
    SVECTOR v[4];
    u8 pad_6C[0x20];
} FacePrim;

typedef struct {
    PrimHeader hdr;
    CellPrim cells[200];
    u32 end;
} CellList;

typedef struct {
    PrimHeader hdr;
    BarPrim bars[800];
    u32 end;
} BarList;

typedef struct {
    PrimHeader bar_hdr;
    BarPrim bars[8];
    PrimHeader face_hdr;
    FacePrim faces[8];
    u32 end;
    u8 pad_74C[0x41A0];
} WellModel;

typedef struct {
    s32 unused_00;
    DR_TPAGE tpage[2];
    SPRT spr[2][16];
} SprtSet;

extern MATRIX *g_light_color_matrix;
extern MATRIX *g_light_matrix;
extern s16 g_light_colors[][3];
extern s32 g_light_enabled[];
extern u16 g_pad_pressed[2];
typedef struct {
    union {
        u32 raw;
        u16 p[2];
    } u;
    u32 pad;
} PadSlot;

extern PadSlot g_pad_history[4];
extern MATRIX *g_matrix;
extern MATRIX *g_matrix_translate;
extern MATRIX *g_matrix_identity;
extern MATRIX *g_matrix_work;
extern s32 g_grade_score_table[18];
extern s16 g_section_levels[10];
extern s32 g_ranking_shaded;
extern u8 g_vs_round_counts[4];
extern u8 g_vs_wins_needed[4];
extern s16 g_game_settings;
extern s32 g_mode_flags_latched;
extern u32 g_mode_flags;
extern SysConfig g_sys;
extern SceneState g_scene;
extern u16 g_system_settings;
extern s16 g_camera_dist;
extern s16 g_camera_fov;
extern s16 g_camera_angle;
extern s16 g_camera_height;

extern u16 g_status_tpage;
extern u16 g_status_clut;
extern u16 g_status_small_count[2];
extern u16 g_status_big_count[2];
extern SVECTOR *g_view_angles;
extern MATRIX *g_view_matrix;
extern s32 g_gravity_table[];
extern u8 g_item_weights[10][19];
extern u8 g_player_unused_flags[];
extern s32 g_code_progress[6][2];
extern u8 g_debug_item_index;
extern u8 g_field_opacity[2];
extern s32 g_bg_dim;
extern u8 g_pause_state;
extern u32 g_debug_flags;
extern u16 g_random_seed;
extern s32 g_db_index;
extern void MulRotMatrix0(MATRIX *a, MATRIX *b);

/* Game functions */
void Coin_ReadSwitch(s32 mask, s32 id);
void Coin_ReadSwitchShared(s32 mask, s32 id);
void Sound_Play(s32 bank, s32 id, s32 voice);
s32 File_Load(void *dst, char *name);
Object *Object_Alloc(void);
void Object_Free();
void CloseTh(s32 thread);
void EnterCriticalSection(void);
void ExitCriticalSection(void);
void SetSemiTrans(void *p, s32 abe);
s32 rsin(s32 a);
s32 rcos(s32 a);
void Task_Yield(void);
s32 ZnSystemRead(void);
void Player_UpdatePlay(PlayerState *p);
void Coin_UseCredit(s32 player, s32 id);
void Coin_AddServiceCreditDefault(s32 both);
void Coin_SaveCounters(void);
void Bg3D_DrawFloaters(void);
void SetDispMask(s32 mask);
void SetPolyF4(POLY_F4 *p);
void SetPolyFT4(POLY_FT4 *p);
void SetPolyG4(POLY_G4 *p);
void SetSprt(SPRT *p);
u16 GetTPage(s32 tp, s32 abr, s32 x, s32 y);
void Debug_PauseLoop(void);
void Sound_CloseVab(s32 i);

/* Matched game functions */
s32 Rng_Next(s32 *seed, s32 advance);

s32 rand(void);

void AddPrim(void *ot, void *p);

void Hud_DrawCredits(s32 pool, s32 split, s32 player);

void Hud_DrawCreditsHispanic(s32 pool, s32 split, s32 player);

void Hud_DrawCreditsBrazil(s32 pool, s32 split, s32 player);

extern u8 g_hud_digit_uv[][2];

extern s32 g_hud_sprite_count;

extern SVECTOR *g_scratch_svec;

typedef struct {
    u32 id;
    u32 flags;
    u32 clut_size;
    u16 clut_x;
    u16 clut_y;
    u16 clut_w;
    u16 clut_h;
    u16 clut_data[1];
} TimHeader;

#ifdef __psyz
u8 Vs_GetWinsNeeded(void);
u16 Tim_Upload(TimHeader *tim, s16 x, s16 y, u16 clut);
#endif

/* Functions called from more than one file. */
void Matrix_Rotate(s32 angle, u8 axis);
void Status_PrintSmall(s32 x, s32 y, u8 *str, PlayerState *ps);
s32 Vs_GetMaxRounds(void);
void Logo_DrawQSound(s32 i);
void Text_PrintLarge(s32 x, s32 y, u8 *str, s32 color);
void Text_Print(s32 x, s32 y, u8 *str, s32 color);
void Thread_Wait(s16 frames);
void Thread_Start(s32 i, void *func);
void Clut_LoadRow(u32 index, s16 x, u32 *data, s32 w);
void Text_PrintTop(s32 x, s32 y, u8 *str, s32 color);
void VsHud_ClearNextItem(s16 player);
void Ranking_Print(u16 x, u16 y, u8 *str, u8 color);
s16 Rng_NextLcg(void);
void Background_Upload(u32 *tim_data);
s32 Background_UpdateVsFade(void);
s32 Background_Load(s32 n);
void Music_Queue(s16 id);
s32 Grade_Update(PlayerState *p);
s32 Item_IsHelperActive(PlayerState *p);
void Ending_Start(PlayerState *p);
void Item_Attach(PlayerState *p);
void Item_ProjectQuad(MATRIX *m, POLY_G4 *p);

#endif
