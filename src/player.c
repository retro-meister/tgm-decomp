#include "game.h"
#include "gtemac.h"
#include "psyq.h"
MATRIX *g_view_matrix;
MATRIX *g_matrix;
u32 g_mode_flags;
u32 g_debug_flags;
u8 g_field_opacity[2];
u16 g_random_seed;
PlayerState g_players[2];
u8 g_debug_item_index;
s32 g_code_progress[6][2];
SceneState g_scene;
u8 g_player_unused_flags[16];

void Player_Reset(PlayerState *p);
u8 g_soft_drop_frames[8];
s32 Grade_RequiredScore(s16 grade);
extern u16 g_code_20g[];
extern u16 g_code_big[];
extern u16 g_code_uki[];
extern u16 g_code_reverse[];
extern u16 g_code_mono[];
extern u16 g_code_tls[];
extern s32 g_play_count;
s32 g_vs_play_count;
s32 Player_NoSecretModes(PlayerState *p);
s32 Player_CheckStart(s32 player);
void Rng_SaveSeed(void);
typedef struct {
    u8 active;
    u8 arg;
    u8 pad_02[0x0A];
    TaskWork work;
    PlayerState *owner;
} Channel;

TASK_LAYOUT(Channel, owner);
typedef struct {
    POLY_FT4 poly[2][2];
    POLY_FT4 poly2[2][2];
} IntroWork;

#define setUVWH(p, _u0, _v0, _w, _h)                       \
    ((p)->u0 = (p)->u2 = (_u0), (p)->v0 = (p)->v1 = (_v0), \
     (p)->u1 = (p)->u3 = (_u0) + (_w), (p)->v2 = (p)->v3 = (_v0) + (_h))
DB *g_db;
u16 g_frame_count;
s32 g_vs_play_time;
s32 g_play_time;
s16 g_field_before_lock[22][12];
POLY_FT4 g_game_over_sprites[2][2];
void Player_ClearSecretModes(PlayerState *p);
void Field_UpdateDanger(PlayerState *p);
void SecretGrade_Show(PlayerState *p);
void SecretGrade_Print(PlayerState *p);
void Item_Activate(PlayerState *p, u8 col, u8 row, u32 lines);
void Stats_Save(void);
void Stats_SaveVs(void);
void Sound_KeyOff(s16 voice);
Channel *ItemTask_Alloc(void);
u16 Tex_GetTPage(s32 id);
NameEntry *NameEntry_Get(s32 player);
u8 Ranking_FindPlaces(PlayerState *p);
s32 NameEntry_Update(NameEntry *e, PlayerState *p);
void Ending_Update(PlayerState *p);
#define SOUND_CLEAR_800() do { g_mode_flags &= ~0x800; } while (0)
typedef struct {
    POLY_FT4 prim[2];
    u8 pad_50[0x28];
} PanelCell;

typedef struct {
    POLY_F4 prim[2];
    u8 pad_30[0x2C];
} PanelBar;

typedef struct {
    s16 cell_w;
    s16 cell_h;
    PanelCell cells[8];
    s16 bar_w;
    s16 bar_h;
    PanelBar bars[16];
    u32 end;
} Panel;

typedef struct {
    u16 x;
    u16 y;
    u16 flags;
    s16 rot;
    s32 pad_08;
    s32 pad_0C;
} Piece;

CellList g_field_cells[2];
BarList g_field_bars[2];
LINE_F2 g_field_lines[2][2][400];
Panel g_piece_active_model[2];
Panel g_piece_next_model[2];
Panel g_piece_ghost_model[2];
void Matrix_Load(MATRIX *m);
void Matrix_Translate(s32 x, s32 y, s32 z);
void Matrix_ScalePercent(s32 x, s32 y, s32 z);
void Matrix_RotateZYX(void *arg);
#define SCRATCH_ROT ((SVECTOR *)HW_PTR(0x1F800020))
WellModel g_well_models[2];
DR_TPAGE g_well_tpages[2][2];
s32 *g_scratch_sxy0;
s32 *g_scratch_sxy1;
s32 *g_scratch_sxy2;
u8 g_drill_color[2];
s32 Item_IsAttackActive(PlayerState *p);
typedef struct {
    PrimHeader hdr;
    CellPrim cells[8];
    PrimHeader bar_hdr;
    BarPrim bars[32];
} PieceModel;

extern u8 g_piece_shapes[][4][4][4];
typedef struct {
    s16 x;
    s16 y;
    u16 piece;
    u16 rot;
} ActivePiece;

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 pad;
} Vec;

#ifdef __psyz
/* The native player layout follows the host pointer size. */
typedef PlayerState RepeatState;
#else
typedef struct {
    u8 pad_00[0x3A];
    s16 clear_hold_frames;
} RepeatState;
#endif

typedef struct {
    u8 active;
    u8 pad_01;
    u8 type;
    u8 arg;
    u8 pad_04[0x04];
    s16 y;
    s16 x;
    s16 kind;
    u8 pad_0E[0xAA];
    PlayerState *owner;
} BlockObj;

typedef struct {
    POLY_F4 poly[2];
    s32 pad_30;
    SVECTOR v[4];
    u8 pad54[8];
} CubeFace;

typedef struct {
    s16 count;
    s16 code;
    CubeFace face[6];
    s32 end;
} CubeModel;

extern u8 g_block_colors[][3];
void Task_Exit(void);
#ifdef __psyz
/* The native player layout follows the host pointer size. */
typedef PlayerState BoardState;
#else
typedef struct {
    u8 pad[0xBC];
    s16 field[22][12];
} BoardState;
#endif

void Player_UpdateGreyOut(PlayerState *p);
void Player_UpdateWaiting(PlayerState *p);
void Player_PrepareGame(PlayerState *obj);
void Player_StartGame(PlayerState *p);
void Field_SetupView(PlayerState *p);
void Field_Draw(PlayerState *p, CellList *cellModel, BarList *barModel, LINE_F2 *line);
void Well_InitPrims(PlayerState *p, PrimHeader *hdr);
void Well_Draw(PlayerState *p, PrimHeader *model);
void Piece_DrawActive(Piece *pc, PieceModel *model, PlayerState *p);
void Piece_DrawNext(Piece *pc, PieceModel *model, PlayerState *p);
void Piece_DrawGhost(Piece *pc, PieceModel *model, PlayerState *p);
void Piece_GetActive(PlayerState *p, ActivePiece *out);
void Piece_GetNext(PlayerState *obj, Vec *v);
void Piece_GetGhost(PlayerState *p, RECT *r);
s32 Piece_Collides(PlayerState *p, s16 x, s16 y, s16 rot);
s32 Piece_CheckRotation(PlayerState *p, s16 x, s16 y, s16 rot);
void Piece_Lock(PlayerState *p);
s32 Player_UpdateDas(RepeatState *s, s32 pad);
void Piece_Shatter(PlayerState *p);
s32 Field_IsEmpty(BoardState *p);

s16 g_well_vertices[][4][3] = {
    { { -80, 304, 5 }, { -70, 304, 5 }, { -80, 4, 5 }, { -70, 4, 5 } },
    { { 70, 304, 5 }, { 80, 304, 5 }, { 70, 4, 5 }, { 80, 4, 5 } },
    { { -70, 14, 5 }, { 70, 14, 5 }, { -70, 4, 5 }, { 70, 4, 5 } },
    { { -70, 304, 5 }, { 70, 304, 5 }, { -70, 294, 5 }, { 70, 294, 5 } },
    { { 80, 304, -5 }, { 70, 304, -5 }, { 80, 4, -5 }, { 70, 4, -5 } },
    { { -70, 304, -5 }, { -80, 304, -5 }, { -70, 4, -5 }, { -80, 4, -5 } },
    { { 70, 14, -5 }, { -70, 14, -5 }, { 70, 4, -5 }, { -70, 4, -5 } },
    { { 70, 304, -5 }, { -70, 304, -5 }, { 70, 294, -5 }, { -70, 294, -5 } },
    { { 80, 304, 5 }, { -80, 304, 5 }, { 80, 304, -5 }, { -80, 304, -5 } },
    { { 70, 14, 5 }, { -70, 14, 5 }, { 70, 14, -5 }, { -70, 14, -5 } },
    { { 70, 294, -5 }, { -70, 294, -5 }, { 70, 294, 5 }, { -70, 294, 5 } },
    { { 80, 4, -5 }, { -80, 4, -5 }, { 80, 4, 5 }, { -80, 4, 5 } },
    { { -80, 304, -5 }, { -80, 304, 5 }, { -80, 4, -5 }, { -80, 4, 5 } },
    { { 70, 294, -5 }, { 70, 294, 5 }, { 70, 14, -5 }, { 70, 14, 5 } },
    { { -70, 294, 5 }, { -70, 294, -5 }, { -70, 14, 5 }, { -70, 14, -5 } },
    { { 80, 304, 5 }, { 80, 304, -5 }, { 80, 4, 5 }, { 80, 4, -5 } },
};

u8 g_item_block_uv[19][2] = {
    { 0, 10 }, { 10, 10 }, { 20, 10 }, { 30, 10 }, { 40, 10 }, { 50, 10 }, { 60, 10 }, { 70, 10 },
    { 0, 20 }, { 10, 20 }, { 20, 20 }, { 30, 20 }, { 40, 20 }, { 50, 20 }, { 60, 20 }, { 70, 20 },
    { 0, 30 }, { 10, 30 }, { 10, 30 },
};

u8 g_item_block_clut[] = { 1, 1, 1, 2, 2, 2, 2, 2, 1, 1, 1, 1, 1, 1, 4, 1, 4, 1, 1 };

u8 g_next_piece_sounds[] = {
    0x18, 0x15, 0x16, 0x13, 0x14, 0x12, 0x17, 0, 0, 0, 0, 0,
    0, 0, 1, 0, 0, 0, 0, 0, 0, 0x74, 0x44, 0x72,
};

void Players_Init(void) {
    PlayerState *p;
    s32 i;
    s32 j;
    s32 n;

    g_debug_item_index = 0;
    for (n = 0; n < 2; n++) {
        p = &g_players[n];
        p->other = &g_players[1 - n];
        p->index = n;
        *(s32 *)&p->mode = 0;
        Player_Reset(p);
        p->field_rot[0] = p->field_rot[1] = p->field_rot[2] = 0;
        p->field_offset[0] = p->field_offset[1] = p->field_offset[2] = 0;
        p->field_pivot_rot[0] = p->field_pivot_rot[1] = p->field_pivot_rot[2] = 0;
        p->field_pivot[0] = p->field_pivot[1] = p->field_pivot[2] = 0;
        for (i = 0; i < 22; i++) {
            for (j = 0; j < 12; j++) {
                if (i == 0 || i == 21 || j == 0 || j == 11) {
                    p->field[i][j] = 1;
                } else if ((i + j) & 1) {
                    p->field[i][j] = 0;
                } else {
                    p->field[i][j] = rand() % 7 + 2;
                }
            }
        }
        g_field_opacity[n] = 60;
        p->flags = 0x10;
    }
}

void Player_Reset(PlayerState *p) {
    s32 i;
    s32 j;

    g_player_unused_flags[p->index] = 0;
    p->grade = 0;
    p->score = 0;
    p->lines = 0;
    p->level = 0;
    p->piece_count = 0;
    p->section = 0;
    p->gm_checks = 0;
    p->next_grade_score = Grade_RequiredScore(p->grade);
    p->combo = 1;
    p->field_scale_x = 100;
    p->field_scale_y = 100;
    p->item_bag = 0xFFFFF;
    p->next_piece &= ~0x100;
    p->lock_flash = 0;
    p->clear_score = 0;
    p->clear_rows = 0;
    p->time = 0;
    p->grade_time = 0;
    p->unused_3E = 0;
    p->danger_blocks = 0;
    p->garbage_count = 0;
    p->item = 0;
    p->active_item = 0;
    p->item_counter = 0;
    p->piece &= ~0x100;
    p->name_entry->active = 0;
    p->seed = g_random_seed;
    i = (u16)Rng_Next(&p->seed, 1) % 7;
    j = 1;
    if (i == 1 || i == 2 || i == 5) {
        do {
            i = (u16)Rng_Next(&p->seed, 1) % 7;
            if (i != 1 && i != 2 && i != 5) {
                j = 0;
            }
        } while (j);
    }
    p->next_piece = i + 2;
    p->history[3] = 1;
    p->history[2] = 1;
    p->history[1] = 1;
    p->history[0] = 1;
    p->history[7] = 2;
    p->history[6] = 2;
    p->history[5] = 2;
    p->history[4] = 2;
    p->history[0] = p->next_piece - 2;
    p->item_slot.unused_00 = 0;
    p->item_slot.item = 0;
    p->item_slot.unused_08 = 0;
    p->bravos = 0;
    g_soft_drop_frames[p->index] = 0;
    p->tetrises = 0;
    p->triples = 0;
    p->doubles = 0;
    VsHud_ClearNextItem(p->index);
    p->field_rot[2] = 0;
    p->field_rot[1] = 0;
    p->field_rot[0] = 0;
    p->field_offset[2] = 0;
    p->field_offset[1] = 0;
    p->field_offset[0] = 0;
    p->field_pivot_rot[2] = 0;
    p->field_pivot_rot[1] = 0;
    p->field_pivot_rot[0] = 0;
    p->field_pivot[2] = 0;
    p->field_pivot[1] = 0;
    p->field_pivot[0] = 0;
    for (i = 0; i < 22; i++) {
        for (j = 0; j < 12; j++) {
            if (i == 0 || j == 0 || j == 11) {
                p->field[i][j] = 1;
            } else {
                p->field[i][j] = 0;
            }
        }
    }
    for (i = 0; i < 12; i++) {
        p->field[0][i] = 0x60;
    }
    for (i = 0; i < 8; i++) {
        for (j = 0; j < 10; j++) {
            p->garbage[i][j] = 0;
        }
    }
    p->flags &= ~0x10;
    p->flags &= ~0x4;
    p->flags &= ~0x800;
    p->flags &= ~0x1000;
    p->flags &= ~0x100;
    p->flags &= ~0x200;
    p->flags &= ~0x4000;
    p->flags &= ~0x2000;
    p->flags &= ~0x8000;
    p->flags &= ~0x10000;
    p->flags &= ~0x20;
    p->flags |= 0x20000;
    p->flags &= ~0x40000;
    p->flags &= ~0x80000;
    p->flags |= 0x400000;
    p->flags &= ~0x2000000;
    p->flags &= ~0x4000000;
    g_mode_flags &= ~0x40;
    g_mode_flags &= ~0x80;
}

void Player_ResetStats(PlayerState *p) {
    s32 i;
    s32 j;

    g_player_unused_flags[p->index] = 0;
    p->grade = 0;
    p->score = 0;
    p->lines = 0;
    p->level = 0;
    p->piece_count = 0;
    p->item_counter = 0;
    p->section = 0;
    p->next_grade_score = Grade_RequiredScore(p->grade);
    p->combo = 1;
    p->field_scale_x = 100;
    p->field_scale_y = 100;
    p->next_piece &= ~0x100;
    p->lock_flash = 0;
    p->clear_score = 0;
    p->clear_rows = 0;
    p->time = 0;
    p->grade_time = 0;
    p->gm_checks = 0;
    p->unused_3E = 0;
    p->danger_blocks = 0;
    p->garbage_count = 0;
    p->active_item = 0;
    p->item = 0;
    p->piece &= ~0x100;
    p->name_entry->active = 0;
    p->item_slot.unused_00 = 0;
    p->item_slot.item = 0;
    p->item_slot.unused_08 = 0;
    p->bravos = 0;
    p->doubles = p->triples = p->tetrises = 0;
    p->field_rot[0] = p->field_rot[1] = p->field_rot[2] = 0;
    p->field_offset[0] = p->field_offset[1] = p->field_offset[2] = 0;
    p->field_pivot_rot[0] = p->field_pivot_rot[1] = p->field_pivot_rot[2] = 0;
    p->field_pivot[0] = p->field_pivot[1] = p->field_pivot[2] = 0;
    for (i = 0; i < 22; i++) {
        for (j = 0; j < 12; j++) {
            if (i == 0 || j == 0 || j == 11) {
                p->field[i][j] = 1;
            } else {
                p->field[i][j] = 0;
            }
        }
    }
    for (i = 0; i < 8; i++) {
        for (j = 9; j >= 0; j--) {
            p->garbage[i][j] = 0;
        }
    }
}

void Player_Update(PlayerState *p) {
    switch (p->mode) {
    case 0:
        Player_UpdateGreyOut(p);
        break;
    case 1:
        Player_UpdateWaiting(p);
        break;
    case 2:
        Player_PrepareGame(p);
        break;
    case 3:
        Player_StartGame(p);
        break;
    case 4:
        Player_UpdatePlay(p);
        break;
    }
}

void Player_CheckCodes(PlayerState *p) {
    s32 id;
    s32 c;
    s32 x;

    id = p->index;
    switch ((g_system_settings >> 8) & 3) {
    case 0:
    case 2:
        c = 0;
        break;
    case 1:
        c = id;
        break;
    }
    if ((g_system_settings & 0x1F) == 0x11 || g_coin.credits[c] != 0) {
        x = g_pad_pressed[id] & 0xF0FA;
        if (x != 0) {
            if (x == g_code_20g[g_code_progress[0][id]]) {
                g_code_progress[0][id]++;
            } else {
                g_code_progress[0][id] = 0;
            }
        }
        if (g_code_20g[g_code_progress[0][id]] == 0xFFFF) {
            g_mode_flags |= 0x10000;
        }
        x = g_pad_pressed[id] & 0xF0FA;
        if (x != 0) {
            if (x == g_code_big[g_code_progress[1][id]]) {
                g_code_progress[1][id]++;
            } else {
                g_code_progress[1][id] = 0;
            }
        }
        if (g_code_big[g_code_progress[1][id]] == 0xFFFF) {
            g_mode_flags |= 0x40000;
        }
        if (g_sys.region != 2) {
            x = g_pad_pressed[id] & 0xF0FA;
            if (x != 0) {
                if (x == g_code_uki[g_code_progress[2][id]]) {
                    g_code_progress[2][id]++;
                } else {
                    g_code_progress[2][id] = 0;
                }
            }
            if (g_code_uki[g_code_progress[2][id]] == 0xFFFF) {
                g_mode_flags |= 0x80000;
            }
        }
        x = g_pad_pressed[id] & 0xF0FA;
        if (x != 0) {
            if (x == g_code_reverse[g_code_progress[3][id]]) {
                g_code_progress[3][id]++;
            } else {
                g_code_progress[3][id] = 0;
            }
        }
        if (g_code_reverse[g_code_progress[3][id]] == 0xFFFF) {
            g_mode_flags |= 0x100000;
        }
        x = g_pad_pressed[id] & 0xF0FA;
        if (x != 0) {
            if (x == g_code_mono[g_code_progress[4][id]]) {
                g_code_progress[4][id]++;
            } else {
                g_code_progress[4][id] = 0;
            }
        }
        if (g_code_mono[g_code_progress[4][id]] == 0xFFFF) {
            g_mode_flags |= 0x200000;
        }
        x = g_pad_pressed[id] & 0xF0FA;
        if (x != 0) {
            if (x == g_code_tls[g_code_progress[5][id]]) {
                g_code_progress[5][id]++;
            } else {
                g_code_progress[5][id] = 0;
            }
        }
        if (g_code_tls[g_code_progress[5][id]] == 0xFFFF) {
            g_mode_flags |= 0x800000;
        }
    }
    x = 0x14;
    if (id != 0) {
        x = 0xE0;
    }
    if (g_mode_flags_latched & 0x10000) {
        Text_Print(x, 0x88, "20G  MODE", 2);
    }
    if (g_mode_flags_latched & 0x40000) {
        Text_Print(x, 0x90, "BIG  MODE", 2);
    }
    if (g_mode_flags_latched & 0x80000) {
        Text_Print(x, 0x98, "UKI  MODE", 2);
    }
    if (g_mode_flags_latched & 0x100000) {
        Text_Print(x, 0xA0, "REV  MODE", 2);
    }
    if (g_mode_flags_latched & 0x200000) {
        Text_Print(x, 0xA8, "MONO MODE", 2);
    }
    if (g_mode_flags_latched & 0x800000) {
        Text_Print(x, 0xB0, "TLS  MODE", 2);
    }
}

void Player_Join(PlayerState *p) {
    PlayerState *o;
    s32 mask;

    o = p->other;
    if (Player_CheckStart(p->index) == 0) {
        return;
    }
    p->mode = 2;
    Player_ResetStats(p);
    if (p->index == 0) {
        g_mode_flags |= 0x200;
    } else {
        g_mode_flags |= 0x400;
    }
    g_mode_flags_latched = g_mode_flags;
    mask = 0x200;
    if (p->index == 0) {
        mask = 0x400;
    }
    if (!(g_mode_flags_latched & 0x100)) {
        if (g_mode_flags_latched & 0x800) {
            if (g_mode_flags_latched & mask) {
                g_sys.hud_hidden = 1;
                g_random_seed = (u16)(g_random_seed + 1) + rand();
                o->flags |= 0x10;
                p->flags |= 4;
                o->flags |= 4;
                p->flags &= ~8;
                g_mode_flags |= 0x14;
                g_mode_flags_latched = g_mode_flags;
                o->flags &= ~8;
                if (o->flags & 0x800000) {
                    p->flags |= 0x800000;
                } else {
                    p->flags &= ~0x800000;
                }
                if (o->flags & 0x1000000) {
                    p->flags |= 0x1000000;
                } else {
                    p->flags &= ~0x1000000;
                }
                if (o->flags & 0x8000000) {
                    p->flags |= 0x8000000;
                } else {
                    p->flags &= ~0x8000000;
                }
                if (o->flags & 0x10000000) {
                    p->flags |= 0x10000000;
                } else {
                    p->flags &= ~0x10000000;
                }
                if (o->flags & 0x20000000) {
                    p->flags |= 0x20000000;
                } else {
                    p->flags &= ~0x20000000;
                }
                if (o->flags & 0x40000000) {
                    p->flags |= 0x40000000;
                } else {
                    p->flags &= ~0x40000000;
                }
                if (Player_NoSecretModes(p) != 0) {
                    g_vs_play_count++;
                }
                return;
            }
            g_scene.win_streak = 0;
        }
    } else {
        if (g_mode_flags_latched & 0x10000) {
            g_mode_flags &= ~0x10000;
            p->flags |= 0x800000;
        } else {
            p->flags &= ~0x800000;
        }
        if (g_mode_flags_latched & 0x40000) {
            g_mode_flags &= ~0x40000;
            p->flags |= 0x1000000;
        } else {
            p->flags &= ~0x1000000;
        }
        if (g_mode_flags_latched & 0x80000) {
            g_mode_flags &= ~0x80000;
            p->flags |= 0x8000000;
        } else {
            p->flags &= ~0x8000000;
        }
        if (g_mode_flags_latched & 0x100000) {
            g_mode_flags &= ~0x100000;
            p->flags |= 0x10000000;
        } else {
            p->flags &= ~0x10000000;
        }
        if (g_mode_flags_latched & 0x200000) {
            g_mode_flags &= ~0x200000;
            p->flags |= 0x20000000;
        } else {
            p->flags &= ~0x20000000;
        }
        if (g_mode_flags_latched & 0x800000) {
            g_mode_flags &= ~0x800000;
            p->flags |= 0x40000000;
        } else {
            p->flags &= ~0x40000000;
        }
    }
    if (Player_NoSecretModes(p) != 0) {
        g_play_count++;
    }
}

void Player_UpdateGreyOut(PlayerState *p) {
    s32 i;
    s32 id;
    s32 r;

    id = p->index;
    switch (p->phase) {
    case 0:
        p->phase = 1;
        p->timer = 1;
        p->sub_timer = 4;
        for (i = 0; i < 6; i++) {
            g_code_progress[i][id] = 0;
        }
    case 1:
        r = p->timer;
        p->phase++;
        for (i = 0; i < 11; i++) {
            if (p->field[r][i] != 0) {
                p->field[r][i] = 1;
            }
        }
        p->sub_timer = 4;
        break;
    case 2:
        if (--p->sub_timer == 0) {
            if (++p->timer >= 22) {
                p->phase = 0;
                p->mode++;
            } else {
                p->phase = 1;
            }
        }
        break;
    }
    if (p->flags & 8) {
        return;
    }
    if (g_mode_flags_latched & 0x100) {
        Player_CheckCodes(p);
    } else if (!(g_mode_flags_latched & 0x800)) {
        return;
    }
    Player_Join(p);
}

void Player_UpdateWaiting(PlayerState *p) {
    if (p->flags & 8) {
        return;
    }
    p->field_rot[1] += 12;
    p->field_rot[1] %= 0x1000;
    if (g_mode_flags_latched & 0x100) {
        Player_CheckCodes(p);
    } else if (!(g_mode_flags_latched & 0x800)) {
        return;
    }
    Player_Join(p);
}

void Player_PrepareGame(PlayerState *p) {
    p->mode = 3;
    p->flags = (p->flags | 0x90) & ~1;
    g_mode_flags |= 0x80;
    Player_ResetStats(p);
    p->piece |= 0x400;
}

void Player_StartGame(PlayerState *p) {
    u32 flags;

    if (!(g_mode_flags_latched & 3)) {
        p->mode = 4;
        p->phase = 0;
        Rng_SaveSeed();
        p->flags |= 1;
        Player_Reset(p);
        flags = p->flags;
        flags &= ~4;
        flags &= ~0x80;
        p->flags = flags;
    }
}

void Player_UpdatePlay(PlayerState *p) {
    IntroWork *w = (IntroWork *)RAM_PTR(0x801E4000);
    PlayerState *other;
    s32 i;
    s32 j;
    s32 k;
    s32 n;
    s32 count;
    s32 piece;
    s32 speed;
    s32 y;
    s32 rot;
    u16 pad;
    u16 move;
    s32 key;
    long lines;
    u8 cleared;
    s32 col;
    s32 bonus;
    s32 row;
    s32 first;
    Object *obj;
    Object *o2;
    Object *o3;
    Object *o4;
    Channel *ch;
    u8 rank;

    if (p->level >= 100 && !(p->flags & 0x40000000)) {
        p->flags &= ~0x400000;
    } else {
        p->flags |= 0x400000;
    }
    if (p->flags & 0x100000) {
        Ending_Update(p);
        if (!(g_mode_flags_latched & 0x100)) {
            SOUND_CLEAR_800();
        }
        Sound_KeyOff(p->index + 6);
    }
    if (p->flags & 0x200000) {
        p->flags &= ~0x200000;
        p->phase = 0x6E;
        p->flags = (p->flags & ~1) | 0x20000;
        if (!(g_mode_flags_latched & 0x100)) {
            SOUND_CLEAR_800();
        }
    }
    other = p->other;
    switch (p->phase) {
    case 0:
        if ((g_mode_flags_latched & 8) || g_sys.attract != 0) {
            p->phase = 10;
            p->flags &= ~0x20000;
        } else {
            p->phase = 0x5A;
            p->timer = 0;
        }
        g_mode_flags &= ~0x20;
        break;
    case 0x5A:
        if (p->flags & 0x10) {
            p->mode = 2;
            break;
        }
        SetPolyFT4(&w->poly[p->index][g_db_index]);
        SetSemiTrans(&w->poly[p->index][g_db_index], 1);
        setUV4(&w->poly[p->index][g_db_index], 0, 0xD3, 0x64, 0xD3, 0, 0xE6, 0x64, 0xE6);
        w->poly[p->index][g_db_index].tpage = Tex_GetTPage(2);
        w->poly[p->index][g_db_index].clut = 0x7A48;
        setRGB0(&w->poly[p->index][g_db_index], p->timer * 5, p->timer * 5, p->timer * 5);
        if (g_mode_flags_latched & 0x100) {
            if (p->index != 0) {
                setXY4(&w->poly[p->index][g_db_index], 0xD3, 0x6E, 0x137, 0x6E, 0xD3, 0x81, 0x137, 0x81);
            } else {
                setXY4(&w->poly[p->index][g_db_index], 6, 0x6E, 0x6A, 0x6E, 6, 0x81, 0x6A, 0x81);
            }
        } else {
            setXY4(&w->poly[p->index][g_db_index], 0x6E, 0x6E, 0xD2, 0x6E, 0x6E, 0x81, 0xD2, 0x81);
        }
        Ot_AddPrim(&g_db->ot[2], &w->poly[p->index][g_db_index]);
        if (!(g_mode_flags_latched & 3)) {
            p->timer++;
        }
        if (p->timer >= 0x1A) {
            p->timer = 0;
            p->phase++;
            Sound_Play(0, 0x20, -1);
            w->poly[p->index][g_db_index ^ 1].y0 = w->poly[p->index][g_db_index].y0;
            w->poly[p->index][g_db_index ^ 1].y1 = w->poly[p->index][g_db_index].y1;
            w->poly[p->index][g_db_index ^ 1].y2 = w->poly[p->index][g_db_index].y2;
            w->poly[p->index][g_db_index ^ 1].y3 = w->poly[p->index][g_db_index].y3;
            w->poly[p->index][g_db_index ^ 1].r0 = w->poly[p->index][g_db_index].r0;
            w->poly[p->index][g_db_index ^ 1].g0 = w->poly[p->index][g_db_index].g0;
            w->poly[p->index][g_db_index ^ 1].b0 = w->poly[p->index][g_db_index].b0;
        }
        break;
    case 0x5B:
        if (p->flags & 0x10) {
            p->mode = 2;
            break;
        }
        SetSemiTrans(&w->poly[p->index][g_db_index], 0);
        setRGB0(&w->poly[p->index][g_db_index], 0x80, 0x80, 0x80);
        if (!(g_mode_flags_latched & 3)) {
            p->timer++;
        }
        SetPolyFT4(&w->poly2[p->index][g_db_index]);
        SetSemiTrans(&w->poly2[p->index][g_db_index], 0);
        setUV4(&w->poly2[p->index][g_db_index], 0, 0xD3, 0x64, 0xD3, 0, 0xE6, 0x64, 0xE6);
        setRGB0(&w->poly2[p->index][g_db_index], 0x80, 0x80, 0x80);
        if (g_mode_flags_latched & 0x100) {
            if (p->index != 0) {
                setXY4(&w->poly2[p->index][g_db_index], 0xD3, 0x6E, 0x137, 0x6E, 0xD3, 0x81, 0x137, 0x81);
            } else {
                setXY4(&w->poly2[p->index][g_db_index], 6, 0x6E, 0x6A, 0x6E, 6, 0x81, 0x6A, 0x81);
            }
        } else {
            setXY4(&w->poly2[p->index][g_db_index], 0x6E, 0x6E, 0xD2, 0x6E, 0x6E, 0x81, 0xD2, 0x81);
        }
        w->poly2[p->index][g_db_index].tpage = Tex_GetTPage(2);
        w->poly2[p->index][g_db_index].clut = 0x7A48;
        Ot_AddPrim(&g_db->ot[2], &w->poly2[p->index][g_db_index]);
        if (p->timer >= 0x1F) {
            p->timer = 0;
            p->phase++;
        }
        break;
    case 0x5C:
        if (p->flags & 0x10) {
            p->mode = 2;
            break;
        }
        SetSemiTrans(&w->poly[p->index][g_db_index], 1);
        setRGB0(&w->poly[p->index][g_db_index], 0x96 - p->timer * 6, 0x7D - p->timer * 5, 0x7D - p->timer * 5);
        if (g_mode_flags_latched & 0x100) {
            if (p->index != 0) {
                setXY4(&w->poly[p->index][g_db_index], 0xD3, 0x6E, 0x137, 0x6E, 0xD3, 0x81, 0x137, 0x81);
            } else {
                setXY4(&w->poly[p->index][g_db_index], 6, 0x6E, 0x6A, 0x6E, 6, 0x81, 0x6A, 0x81);
            }
        } else {
            setXY4(&w->poly[p->index][g_db_index], 0x6E, 0x6E, 0xD2, 0x6E, 0x6E, 0x81, 0xD2, 0x81);
        }
        Ot_AddPrim(&g_db->ot[2], &w->poly[p->index][g_db_index]);
        if (!(g_mode_flags_latched & 3)) {
            p->timer++;
        }
        if (p->timer >= 0x1A) {
            p->timer = 0;
            p->phase++;
        }
        break;
    case 0x5D:
        p->phase++;
        break;
    case 0x5E:
        if (p->flags & 0x10) {
            p->mode = 2;
            break;
        }
        SetPolyFT4(&w->poly[p->index][g_db_index]);
        SetSemiTrans(&w->poly[p->index][g_db_index], 1);
        setUV4(&w->poly[p->index][g_db_index], 0x70, 0xD3, 0x9E, 0xD3, 0x70, 0xE3, 0x9E, 0xE3);
        w->poly[p->index][g_db_index].tpage = Tex_GetTPage(2);
        w->poly[p->index][g_db_index].clut = 0x7A48;
        setRGB0(&w->poly[p->index][g_db_index], p->timer * 5, p->timer * 5, p->timer * 5);
        if (g_mode_flags_latched & 0x100) {
            if (p->index != 0) {
                setXY4(&w->poly[p->index][g_db_index], 0xEE, 0x70, 0x11C, 0x70, 0xEE, 0x80, 0x11C, 0x80);
            } else {
                setXY4(&w->poly[p->index][g_db_index], 0x21, 0x70, 0x4F, 0x70, 0x21, 0x80, 0x4F, 0x80);
            }
        } else {
            setXY4(&w->poly[p->index][g_db_index], 0x89, 0x70, 0xB7, 0x70, 0x89, 0x80, 0xB7, 0x80);
        }
        Ot_AddPrim(&g_db->ot[2], &w->poly[p->index][g_db_index]);
        if (!(g_mode_flags_latched & 3)) {
            p->timer++;
        }
        if (p->timer >= 0x1A) {
            p->timer = 0;
            p->phase++;
            Sound_Play(0, 0x21, -1);
            w->poly[p->index][g_db_index ^ 1].y0 = w->poly[p->index][g_db_index].y0;
            w->poly[p->index][g_db_index ^ 1].y1 = w->poly[p->index][g_db_index].y1;
            w->poly[p->index][g_db_index ^ 1].y2 = w->poly[p->index][g_db_index].y2;
            w->poly[p->index][g_db_index ^ 1].y3 = w->poly[p->index][g_db_index].y3;
            w->poly[p->index][g_db_index ^ 1].r0 = w->poly[p->index][g_db_index].r0;
            w->poly[p->index][g_db_index ^ 1].g0 = w->poly[p->index][g_db_index].g0;
            w->poly[p->index][g_db_index ^ 1].b0 = w->poly[p->index][g_db_index].b0;
        }
        break;
    case 0x5F:
        if (p->flags & 0x10) {
            p->mode = 2;
            break;
        }
        SetSemiTrans(&w->poly[p->index][g_db_index], 0);
        setRGB0(&w->poly[p->index][g_db_index], 0x80, 0x80, 0x80);
        if (!(g_mode_flags_latched & 3)) {
            p->timer++;
        }
        Ot_AddPrim(&g_db->ot[2], &w->poly[p->index][g_db_index]);
        if (p->timer >= 0x1F) {
            p->timer = 0;
            p->phase++;
        }
        break;
    case 0x60:
        if (p->flags & 0x10) {
            p->mode = 2;
            break;
        }
        SetSemiTrans(&w->poly[p->index][g_db_index], 1);
        setRGB0(&w->poly[p->index][g_db_index], 0x7D - p->timer * 5, 0x7D - p->timer * 5, 0x7D - p->timer * 5);
        if (g_mode_flags_latched & 0x100) {
            if (p->index != 0) {
                setXY4(&w->poly[p->index][g_db_index], 0xEE, 0x70, 0x11C, 0x70, 0xEE, 0x80, 0x11C, 0x80);
            } else {
                setXY4(&w->poly[p->index][g_db_index], 0x21, 0x70, 0x4F, 0x70, 0x21, 0x80, 0x4F, 0x80);
            }
        } else {
            setXY4(&w->poly[p->index][g_db_index], 0x89, 0x70, 0xB7, 0x70, 0x89, 0x80, 0xB7, 0x80);
        }
        Ot_AddPrim(&g_db->ot[2], &w->poly[p->index][g_db_index]);
        if (!(g_mode_flags_latched & 3)) {
            p->timer++;
        }
        if (p->timer >= 0x1A) {
            p->phase = 10;
            p->flags &= ~0x20000;
        }
        break;
    case 0x64:
        if (p->flags & 0x10) {
            p->mode = 2;
            break;
        }
        if (!(g_mode_flags_latched & 3) && !(p->flags & 8)) {
            if (p->flags & 0x4000000) {
                if (!(p->flags & 0x2000000)) {
                    p->flags &= ~0x4000000;
                    p->phase = 10;
                }
            } else {
                p->phase = 10;
            }
        }
        break;
    case 10:
        if (p->flags & 0x10) {
            p->mode = 2;
            break;
        }
        if (g_mode_flags_latched & 3) {
            break;
        }
        if (p->flags & 8) {
            break;
        }
        p->flags &= ~0x2000;
        if (p->garbage_count != 0) {
            p->phase = 0x46;
            if (p->flags & 0x8000000) {
                Sound_Play(0, 0x28, -1);
            }
            p->flags |= 0x20;
            break;
        }
        n = 3;
        p->piece_count++;
        p->piece = p->next_piece;
        do {
            piece = (u16)Rng_Next(&p->seed, 1) % 7;
            for (k = 0, count = 0; k < 4; k++) {
                if (p->history[k] == piece) {
                    count++;
                }
            }
            n--;
            if (count > 0) {
                piece = (u16)Rng_Next(&p->seed, 1) % 7;
            } else {
                n = 0;
            }
        } while (n != 0);
        for (k = 7; k > 0; k--) {
            p->history[k] = p->history[k - 1];
        }
        p->next_piece = piece + 2;
        p->history[0] = piece;
        if ((p->flags & 0x1000000) || (g_mode_flags_latched & 0x400000)) {
            p->piece = (p->piece & 0xFF0F) | 0x50;
        }
        if (g_mode_flags_latched & 0x4000) {
            p->next_piece = ((u8 *)RAM_PTR(0x80200000))[p->piece_count];
        }
        p->x.l = 0x40000;
        p->y.l = 0x15FFFF;
        p->rot = 0;
        if (g_pad_history[0].u.p[p->index] & 0x98) {
            if (g_pad_history[0].u.p[p->index] & 0x88) {
                p->flags &= ~0x400;
                rot = (p->rot + 1) % 4;
            } else {
                p->flags |= 0x400;
                rot = (p->rot + 3) % 4;
            }
            if (Piece_Collides(p, p->x.w.hi, p->y.w.hi, rot) == 0) {
                Sound_Play(0, 4, -1);
                if (p->flags & 0x400) {
                    p->rot = (p->rot + 3) % 4;
                } else {
                    p->rot = (p->rot + 1) % 4;
                }
            }
        }
        p->flags &= ~0x200;
        j = g_gravity_table[p->level];
        if (p->flags & 0x800000) {
            j = 0x140000;
        }
        i = j >> 16;
        if (i > 0) {
            y = p->y.l - (j & 0xFFFF);
            if (Piece_Collides(p, p->x.w.hi, y >> 16, p->rot) == 0) {
                do {
                    if (Piece_Collides(p, p->x.w.hi, (y >> 16) - 1, p->rot) != 0) {
                        i = 0;
                    } else {
                        y -= 0x10000;
                    }
                    i--;
                } while (i > 0);
            }
            p->y.l = y;
        }
        if ((g_mode_flags_latched & 0x2008) == 8) {
            if ((u16)p->item_counter >= 0x13) {
                Item_Attach(p);
            } else if (p->active_item == 0) {
                p->item_counter++;
            }
        }
        p->lock_delay = 0x1E;
        if (Piece_Collides(p, p->x.w.hi, p->y.w.hi, p->rot) != 0) {
            p->phase = 0x6E;
            p->flags &= ~1;
            break;
        }
        if (p->piece & 0x100) {
            Sound_Play(0, 0x1F, -1);
        } else {
            Sound_Play(0, g_next_piece_sounds[(p->next_piece & 0xF) - 2], -1);
        }
        g_soft_drop_frames[p->index] = 0;
        p->phase = 0x14;
        break;
    case 0x14:
        pad = p->index;
        if (p->flags & 0x10) {
            p->mode = 2;
            break;
        }
        if (g_mode_flags_latched & 3) {
            break;
        }
        if (p->flags & 0x2000) {
            p->flags &= ~0x2000;
            Piece_Shatter(p);
            p->phase = 0x64;
            break;
        }
        if (!(p->flags & 8)) {
            if (g_debug_flags & 2) {
                if (g_pad_pressed[p->index] & 0x40) {
                    g_debug_item_index++;
                    if (g_debug_item_index >= 0x12) {
                        g_debug_item_index = 0;
                    }
                    p->next_piece = (p->next_piece | 0x100) & 0x7FF;
                    p->next_piece |= (g_debug_item_index + 1) << 11;
                }
                if (g_pad_history[0].u.p[p->index] & 0x20) {
                    p->flags |= 0x2000;
                    break;
                }
            }
            move = Player_UpdateDas(p, pad);
            if (p->lock_delay != 0) {
                if ((g_pad_pressed[pad] & 0x80) || (g_pad_pressed[pad] & 8) || (p->flags & 0x100)) {
                    if (Piece_CheckRotation(p, p->x.w.hi, p->y.w.hi, (p->rot + 1) % 4) == 0) {
                        if ((p->piece & 0xF0) == 0x40) {
                            i = p->piece;
                            p->piece &= 0xFFF0;
                            p->piece |= p->transform_piece;
                            if (Piece_CheckRotation(p, p->x.w.hi, p->y.w.hi, p->rot) != 0) {
                                p->piece = i;
                            }
                            if (Piece_CheckRotation(p, p->x.w.hi, p->y.w.hi, (p->rot + 1) % 4) == 0) {
                                p->rot = (p->rot + 1) % 4;
                            }
                        } else {
                            p->rot = (p->rot + 1) % 4;
                        }
                    }
                }
                p->flags &= ~0x100;
                if (g_pad_pressed[pad] & 0x10) {
                    if (Piece_CheckRotation(p, p->x.w.hi, p->y.w.hi, (p->rot + 3) % 4) == 0) {
                        if ((p->piece & 0xF0) == 0x40) {
                            i = p->piece;
                            p->piece &= 0xFFF0;
                            p->piece |= p->transform_piece;
                            if (Piece_CheckRotation(p, p->x.w.hi, p->y.w.hi, p->rot) != 0) {
                                p->piece = i;
                            }
                            if (Piece_CheckRotation(p, p->x.w.hi, p->y.w.hi, (p->rot + 3) % 4) == 0) {
                                p->rot = (p->rot + 3) % 4;
                            }
                        } else {
                            p->rot = (p->rot + 3) % 4;
                        }
                    }
                }
                key = 0x2000;
                if (p->flags & 0x10000000) {
                    key = 0x8000;
                }
                if (move == key && Piece_Collides(p, p->x.w.hi + 1, p->y.w.hi, p->rot) == 0) {
                    p->x.w.hi++;
                }
                key = 0x8000;
                if (p->flags & 0x10000000) {
                    key = 0x2000;
                }
                if (move == key && Piece_Collides(p, p->x.w.hi - 1, p->y.w.hi, p->rot) == 0) {
                    p->x.w.hi--;
                }
            }
            j = g_gravity_table[p->level];
            if ((g_debug_flags & 2) && (g_pad_history[0].u.p[0] & 0x40)) {
                j = 0x400;
            }
            key = 0x4000;
            if (p->flags & 0x10000000) {
                key = 0x1000;
            }
            if ((g_pad_history[0].u.p[pad] & 0xF000) == key) {
                g_soft_drop_frames[p->index]++;
                if (j < 0x10000) {
                    j = 0x10000;
                }
            }
            if (p->flags & 0x800000) {
                j = 0x140000;
            }
            i = j >> 16;
            if (i <= 0) {
                y = p->y.l - j;
            } else {
                y = p->y.l - (j & 0xFFFF);
                if (Piece_Collides(p, p->x.w.hi, y >> 16, p->rot) == 0) {
                    do {
                        if (Piece_Collides(p, p->x.w.hi, (y >> 16) - 1, p->rot) != 0) {
                            i = 0;
                        } else {
                            y -= 0x10000;
                        }
                        i--;
                    } while (i > 0);
                }
            }
            speed = y >> 16;
            if (Piece_Collides(p, p->x.w.hi, speed, p->rot) == 0) {
                if (speed < p->y.w.hi) {
                    p->lock_delay = 0x1E;
                }
                p->y.l = y;
            }
            if (Piece_Collides(p, p->x.w.hi, p->y.w.hi - 1, p->rot) != 0) {
                if (p->lock_delay == 0x1E) {
                    Sound_Play(0, 1, -1);
                }
                p->y.w.lo = 0xFFFF;
                p->lock_delay--;
                i = 0x4000;
                if (p->flags & 0x10000000) {
                    i = 0x1000;
                }
                if ((g_pad_history[0].u.p[pad] & 0xF000) == i) {
                    p->lock_delay = 0;
                }
            }
            if (p->piece & 0x400) {
                p->lock_delay = 0;
            }
        }
        if (p->lock_delay <= 0) {
            if (p->lock_flash == 0) {
                p->lock_flash = 1;
            }
            p->phase = 0x1E;
        }
        break;
    case 0x1E:
        if (p->flags & 0x10) {
            p->mode = 2;
            break;
        }
        if (p->lock_flash > 0) {
            break;
        }
        if (p->lock_flash == -1) {
            p->lock_flash = 0;
        }
        if (g_mode_flags_latched & 8) {
            for (i = 1; i < 21; i++) {
                for (j = 1; j < 11; j++) {
                    g_field_before_lock[i][j] = p->field[i][j];
                }
            }
        }
        Piece_Lock(p);
        if (g_debug_flags & 2) {
            if (g_pad_history[0].u.p[p->index] & 2) {
                for (i = 1; i < 21; i++) {
                    for (j = 1; j < 11; j++) {
                        p->field[i][j] = 0;
                    }
                }
            }
        }
        lines = 0;
        cleared = 0;
        p->item = 0;
        p->flags &= ~0x40;
        for (i = 1; i < 21; i++) {
            for (j = 1, n = 0; j < 11; j++) {
                if (p->field[i][j] == 0) {
                    n = 1;
                }
            }
            if (n == 0) {
                lines |= 1 << i;
                for (j = 1; j < 11; j++) {
                    if (other->garbage_count + cleared < 8 && (g_mode_flags_latched & 8)) {
                        other->garbage[other->garbage_count + cleared][j - 1] = g_field_before_lock[i][j];
                    }
                    if (p->field[i][j] & 0x100) {
                        p->item = (u16)p->field[i][j] >> 11;
                        col = j;
                        bonus = i;
                    }
                }
                cleared++;
                p->flags |= 0x40;
            }
        }
        if (!(p->flags & 0x100000)) {
            if (cleared >= 4) {
                p->combo += (cleared - 1) * 2;
                p->level += 4;
                p->tetrises++;
            } else if (cleared >= 3) {
                p->combo += (cleared - 1) * 2;
                p->level += 3;
                p->triples++;
                if (p->flags & 0x8000000) {
                    Sound_Play(0, 0x24, -1);
                }
            } else if (cleared >= 2) {
                p->combo += (cleared - 1) * 2;
                p->level += 2;
                p->doubles++;
                if (p->flags & 0x8000000) {
                    Sound_Play(0, 0x23, -1);
                }
            } else if (cleared == 1) {
                p->level += 1;
            } else {
                p->combo = 1;
            }
            i = p->level >> 2;
            if (p->level & 3) {
                i++;
            }
            row = (i + g_soft_drop_frames[p->index]) * cleared * p->combo;
        }
        p->clear_score = (i + g_soft_drop_frames[p->index]) * cleared;
        if (p->flags & 0x40000) {
            if (cleared == 0) {
                p->flags &= ~0x40000;
            } else {
                if (cleared >= 4) {
                    if (p->flags & 0x8000000) {
                        Sound_Play(0, 0x26, -1);
                    } else {
                        Sound_Play(0, 0xC, -1);
                    }
                } else {
                    Sound_Play(0, 9, -1);
                }
            }
        } else if (cleared >= 4) {
            if (p->flags & 0x8000000) {
                Sound_Play(0, 0x25, -1);
            } else {
                Sound_Play(0, 0xB, -1);
            }
            p->flags |= 0x40000;
        }
        if (other->garbage_count + cleared >= 9) {
            cleared = 8 - other->garbage_count;
        }
        if (p->item != 0) {
            Item_Activate(p, col, bonus, lines);
        }
        first = -1;
        for (i = 1; i < 21; i++) {
            n = 0;
            if (lines & (1 << i)) {
                for (j = 1; j < 11; j++) {
                    if ((p->field[i][j] & 0xF0) == 0x30) {
                        lines |= 0x80000000;
                        lines &= ~(1 << i);
                    }
                    if ((p->field[i][j] & 0xF0) == 0x20) {
                        lines |= 0x80000000;
                        lines &= ~(1 << i);
                        p->field[i][j] &= 0xFF0F;
                        n = 1;
                    } else {
                        obj = Object_Alloc();
                        if (obj != NULL) {
                            obj->active = 1;
                            obj->type = 0;
                            obj->arg = 0;
                            obj->u.debris.row = i;
                            obj->u.debris.col = j;
                            if (first == -1) {
                                first = i;
                            }
                            if (p->flags & 0x20000000) {
                                obj->u.debris.cell = 1;
                            } else {
                                obj->u.debris.cell = p->field[i][j];
                            }
                            obj->owner = p;
                        }
                        p->field[i][j] = 0;
                    }
                }
                if (n != 0) {
                    cleared--;
                }
            }
        }
        if ((!(g_debug_flags & 2) || !(g_pad_history[0].u.p[p->index] & 2)) && !(p->flags & 0x100000)) {
            if (g_sys.attract == 0) {
                if (Field_IsEmpty(p) != 0) {
                    if (g_mode_flags_latched & 8) {
                        if (cleared >= 2) {
                            for (i = 0; i < cleared; i++) {
                                for (j = 1; j < 11; j++) {
                                    g_field_before_lock[i][j] = other->garbage[other->garbage_count + i][j - 1];
                                }
                            }
                            for (i = 0; i < cleared; i++) {
                                for (j = 1; j < 11; j++) {
                                    if (other->garbage_count + i < 8) {
                                        other->garbage[other->garbage_count + i][j - 1] = g_field_before_lock[i][j];
                                    }
                                }
                            }
                            for (i = 0; i < cleared; i++) {
                                for (j = 1; j < 11; j++) {
                                    if (other->garbage_count + i + cleared < 8) {
                                        other->garbage[other->garbage_count + i + cleared][j - 1] =
                                            g_field_before_lock[i][j];
                                    }
                                }
                            }
                            cleared *= 2;
                            if (other->garbage_count + cleared >= 9) {
                                cleared = 8 - other->garbage_count;
                            }
                        }
                        o2 = Object_Alloc();
                        if (o2 != NULL) {
                            o2->active = 1;
                            o2->type = 8;
                            o2->arg = 0;
                            o2->owner = p;
                        }
                    } else {
                        p->bravos++;
                        p->score += row * 4;
                        o3 = Object_Alloc();
                        if (o3 != NULL) {
                            o3->active = 1;
                            o3->type = 8;
                            o3->arg = 1;
                            o3->owner = p;
                        }
                    }
                } else {
                    p->score += row;
                }
            } else if (g_sys.demo_index != 1 && g_sys.demo_index != 3) {
                if (Field_IsEmpty(p) != 0) {
                    p->bravos++;
                    p->score += row * 4;
                    o4 = Object_Alloc();
                    if (o4 != NULL) {
                        o4->active = 1;
                        o4->type = 8;
                        o4->arg = 1;
                        o4->owner = p;
                    }
                } else {
                    p->score += row;
                }
            }
        }
        if ((g_mode_flags_latched & 8) && p->item == 0 && cleared >= 2) {
            other->garbage_count += cleared;
        }
        if (lines != 0) {
            p->phase = 0x28;
            p->timer = 0x28;
            if (lines == 4) {
                p->clear_rows = lines;
                Sound_Play(0, 6, -1);
                p->flags |= 0x20;
            } else {
                p->clear_rows = lines;
                Sound_Play(0, 6, -1);
                p->flags |= 0x20;
            }
            break;
        }
        p->phase = 0x3C;
        p->timer = 0x19;
        break;
    case 0x28:
        if (p->flags & 8) {
            break;
        }
        if (p->flags & 0x10) {
            p->mode = 2;
            break;
        }
        if (!(g_mode_flags_latched & 3)) {
            p->timer--;
            if (p->flags & 0x800) {
                p->flags &= ~0x800;
                p->phase = 0x32;
            } else if (p->timer == 0) {
                p->phase = 0x32;
                p->clear_rows &= 0x7FFFFFFF;
            }
        }
        break;
    case 0x32:
        lines = p->clear_rows;
        p->phase = 0x3C;
        p->timer = 0x19;
        p->sub_timer = 0;
        p->clear_hold_frames = 0;
        if (lines != 0) {
            i = 1;
            do {
                if (lines & (1 << i)) {
                    for (j = i; j < 21; j++) {
                        for (n = 1; n < 11; n++) {
                            p->field[j][n] = p->field[j + 1][n];
                        }
                    }
                    for (n = 1; n < 11; n++) {
                        p->field[21][n] = 0;
                    }
                    lines &= ~(1 << i);
                    lines >>= 1;
                    p->lines++;
                } else {
                    i++;
                }
            } while (lines != 0);
            Sound_Play(0, 3, -1);
            p->clear_rows = 0;
        }
        for (i = 1; i < 21; i++) {
            for (j = 1; j < 11; j++) {
                if (p->field[i][j] & 0xF) {
                    break;
                }
            }
            if (j < 11) {
                break;
            }
        }
        if (p->flags & 0x10) {
            p->mode = 2;
            break;
        }
        if ((g_mode_flags_latched & 8) && p->item != 0) {
            ch = ItemTask_Alloc();
            if (ch != NULL) {
                ch->active = 1;
                ch->arg = p->item;
                ch->owner = p;
            }
        }
        break;
    case 0x3C:
        if (!(p->flags & 8)) {
            if (p->flags & 0x10) {
                p->mode = 2;
                break;
            }
            p->timer--;
            if (g_pad_history[0].u.p[p->index] & 0xA000) {
                p->clear_hold_frames++;
            } else {
                p->clear_hold_frames = 0;
            }
        }
        if (p->timer == 0) {
            p->phase = 0x64;
            p->sub_timer = 0;
            p->flags &= ~0x20;
            if (!(p->flags & 0x100000)) {
                if (p->level < g_section_levels[9]) {
                    p->level++;
                }
            }
            if ((g_mode_flags_latched & 8) && p->level >= 200) {
                p->level = 199;
            }
            if (g_sys.attract == 0) {
                Field_UpdateDanger(p);
            }
        }
        break;
    case 0x46:
        if (p->flags & 0x10) {
            p->mode = 2;
            break;
        }
        if (g_mode_flags_latched & 3) {
            break;
        }
        for (j = 20; j >= 2; j--) {
            for (n = 1; n < 11; n++) {
                p->field[j][n] = p->field[j - 1][n];
            }
        }
        for (n = 1; n < 11; n++) {
            p->field[1][n] = p->garbage[0][n - 1] & 0xF;
        }
        for (j = 0; j < 7; j++) {
            for (n = 0; n < 10; n++) {
                p->garbage[j][n] = p->garbage[j + 1][n];
            }
        }
        for (n = 9; n >= 0; n--) {
            p->garbage[7][n] = 0;
        }
        p->phase = 0x50;
        p->timer = 4;
        p->garbage_count--;
        Sound_Play(0, 4, -1);
        break;
    case 0x50:
        if (p->flags & 0x10) {
            p->mode = 2;
            break;
        }
        if (g_mode_flags_latched & 3) {
            break;
        }
        if (!(p->flags & 8)) {
            p->timer--;
            if (p->garbage_count == 0) {
                if (p->timer == 0) {
                    p->phase = 0x51;
                    p->timer = 0xF;
                }
                break;
            }
        }
        if (p->timer == 0) {
            p->phase = 0x46;
        }
        break;
    case 0x51:
        if (p->flags & 0x10) {
            p->mode = 2;
            break;
        }
        if (!(g_mode_flags_latched & 3) && !(p->flags & 8)) {
            p->timer--;
            if (p->timer == 0) {
                p->flags &= ~0x20;
                if (p->timer == 0) {
                    p->phase = 0x64;
                }
            }
        }
        break;
    case 0x6E:
        p->timer = 1;
        p->phase++;
        p->sub_timer = 4;
        if (!(g_mode_flags_latched & 0x100)) {
            SOUND_CLEAR_800();
        }
        Sound_KeyOff(p->index + 6);
    case 0x6F:
        if (p->flags & 0x10) {
            p->mode = 2;
            break;
        }
        if (!(g_mode_flags_latched & 3)) {
            if (!(g_mode_flags_latched & 0x100)) {
                SOUND_CLEAR_800();
            }
            p->phase++;
            Piece_Lock(p);
            i = p->timer;
            for (j = 0; j < 11; j++) {
                if (p->field[i][j] != 0) {
                    p->field[i][j] = 1;
                }
            }
            p->sub_timer = 4;
        }
        break;
    case 0x70:
        if (p->flags & 0x10) {
            p->mode = 2;
            break;
        }
        if (!(g_mode_flags_latched & 3)) {
            if (!(g_mode_flags_latched & 0x100)) {
                SOUND_CLEAR_800();
            }
            if (g_pad_history[0].u.p[p->index] & 0x800) {
                p->sub_timer = 1;
            }
            if (--p->sub_timer == 0) {
                if (++p->timer >= 0x16) {
                    p->phase++;
                    p->timer = 400;
                    if (g_mode_flags_latched & 8) {
                        p->phase = 0x75;
                        g_mode_flags |= 0x80;
                    }
                } else {
                    p->phase = 0x6F;
                }
            }
        }
        break;
    case 0x71:
        if (!(p->flags & 0x100000)) {
            p->phase++;
            p->name_entry = NameEntry_Get(p->index);
            memset(p->name_entry, 0, 0x1A);
            if (Player_NoSecretModes(p) != 0) {
                rank = Ranking_FindPlaces(p);
                p->name_entry->rank = rank;
                if (rank != 0) {
                    p->name_entry->active = 1;
                }
            } else {
                p->name_entry->active = 0;
            }
            if (!(g_mode_flags_latched & 0x100)) {
                SOUND_CLEAR_800();
            }
        }
        break;
    case 0x72:
        if (!(g_mode_flags_latched & 0x100)) {
            SOUND_CLEAR_800();
        }
        if (p->name_entry->active != 0 && NameEntry_Update(p->name_entry, p) != 0) {
            break;
        }
        p->phase++;
    case 0x73:
        if (p->flags & 0x10) {
            p->mode = 2;
            break;
        }
        k = g_mode_flags_latched;
        if (!(k & 3)) {
            if (!(k & 0x100)) {
                SOUND_CLEAR_800();
                if (p->mode & 0x100) {
                    g_mode_flags = 0;
                }
                key = 1;
                p->timer = key;
            } else {
                key = 1;
                p->timer = key;
            }
            if (--p->timer == 0) {
                p->timer = 0xF0;
                i = p->index;
                p->phase++;
                SetPolyFT4(&g_game_over_sprites[i][0]);
                SetSemiTrans(&g_game_over_sprites[i][0], 0);
                if (g_mode_flags_latched & 0x100) {
                    j = 0xB;
                    if (p->index != 0) {
                        j = 0xD8;
                    }
                } else if (g_mode_flags_latched & 8) {
                    j = 0xB;
                    if (p->index != 0) {
                        j = 0xD8;
                    }
                } else {
                    j = 0x72;
                }
                setXY4(&g_game_over_sprites[i][0], j, 0x72, j + 0x5D, 0x72, j, 0x7E, j + 0x5D, 0x7E);
                setUV4(&g_game_over_sprites[i][0], 0x70, 0x6E, 0xCD, 0x6E, 0x70, 0x7A, 0xCD, 0x7A);
                setRGB0(&g_game_over_sprites[i][0], 0x80, 0x80, 0x80);
                g_game_over_sprites[i][0].tpage = Tex_GetTPage(0);
                g_game_over_sprites[i][0].clut = 0x43E;
                g_game_over_sprites[i][1] = g_game_over_sprites[i][0];
                p->flags |= 0x80000;
                SecretGrade_Show(p);
            }
        }
        break;
    case 0x74:
        if (p->flags & 0x10) {
            p->mode = 2;
            break;
        }
        if (g_mode_flags_latched & 3) {
            break;
        }
        if (!(g_mode_flags_latched & 0x100)) {
            SOUND_CLEAR_800();
        }
        SecretGrade_Print(p);
        if (g_pad_history[0].u.p[p->index] & 0x800) {
            p->timer = 1;
        }
        if (!(g_mode_flags_latched & 8)) {
            if (--p->timer == 0) {
                p->mode = 1;
                p->phase = 0;
                for (i = 0; i < 6; i++) {
                    g_code_progress[i][p->index] = 0;
                }
                p->level = 0;
                if (p->index == 0) {
                    i = 0x400;
                    g_mode_flags &= ~0x200;
                } else {
                    i = 0x200;
                    g_mode_flags &= ~0x400;
                }
                if (!(g_mode_flags_latched & 0x100)) {
                    if (g_mode_flags_latched & i) {
                        g_mode_flags |= 0x800;
                    } else {
                        SOUND_CLEAR_800();
                    }
                }
                g_mode_flags |= 0x80;
                p->flags &= ~0x80000;
                if (p->flags & 0x8000) {
                    if (Player_NoSecretModes(p) != 0) {
                        g_vs_play_time += p->time;
                        Stats_SaveVs();
                    }
                } else if (Player_NoSecretModes(p) != 0) {
                    g_play_time += p->time;
                    Stats_Save();
                }
                Player_ClearSecretModes(p);
                VsHud_ClearNextItem(p->index);
                break;
            }
        }
        if (g_frame_count & 2) {
            g_game_over_sprites[p->index][g_db_index].clut = 0x43E;
        } else {
            g_game_over_sprites[p->index][g_db_index].clut = 0x47E;
        }
        Ot_AddPrim(&g_db->ot[4], &g_game_over_sprites[p->index][g_db_index]);
        break;
    case 0x75:
        if (p->flags & 0x10) {
            p->mode = 2;
        }
        break;
    }
}

void Field_DrawAll(void) {
    Piece pc;
    s32 i;
    PlayerState *p;

    if (g_sys.attract != 0) {
        p = &g_players[0];
        Field_SetupView(p);
        if (p->flags & 1) {
            Piece_GetActive(p, &pc);
            Piece_DrawActive(&pc, &g_piece_active_model[0], p);
            Piece_GetNext(p, &pc);
            Piece_DrawNext(&pc, &g_piece_next_model[0], p);
        }
        Field_Draw(p, &g_field_cells[0], &g_field_bars[0], g_field_lines[0][g_db_index]);
    } else if (g_mode_flags_latched & 0x100) {
        for (i = 0; i < 2; i++) {
            p = &g_players[i];
            Field_SetupView(p);
            if (p->flags & 1) {
                Piece_GetActive(p, &pc);
                Piece_DrawActive(&pc, &g_piece_active_model[i], p);
                Piece_GetNext(p, &pc);
                Piece_DrawNext(&pc, &g_piece_next_model[i], p);
                if ((p->flags & 0x410000) == 0x400000) {
                    Piece_GetGhost(p, &pc);
                    Piece_DrawGhost(&pc, &g_piece_ghost_model[i], p);
                }
            }
            Field_Draw(p, &g_field_cells[i], &g_field_bars[i], g_field_lines[i][g_db_index]);
        }
    } else if (g_mode_flags_latched & 8) {
        for (i = 0; i < 2; i++) {
            p = &g_players[i];
            Field_SetupView(p);
            if (p->flags & 1) {
                Piece_GetActive(p, &pc);
                Piece_DrawActive(&pc, &g_piece_active_model[i], p);
                Piece_GetNext(p, &pc);
                Piece_DrawNext(&pc, &g_piece_next_model[i], p);
                if ((p->flags & 0x410000) == 0x400000) {
                    Piece_GetGhost(p, &pc);
                    Piece_DrawGhost(&pc, &g_piece_ghost_model[i], p);
                }
            }
            Field_Draw(p, &g_field_cells[i], &g_field_bars[i], g_field_lines[i][g_db_index]);
        }
    } else if (g_mode_flags_latched & 0x8000) {
        for (i = 0; i < 2; i++) {
            p = &g_players[i];
            Field_SetupView(p);
            if (p->flags & 1) {
                Piece_GetActive(p, &pc);
                Piece_DrawActive(&pc, &g_piece_active_model[i], p);
                Piece_GetNext(p, &pc);
                Piece_DrawNext(&pc, &g_piece_next_model[i], p);
                if ((p->flags & 0x410000) == 0x400000) {
                    Piece_GetGhost(p, &pc);
                    Piece_DrawGhost(&pc, &g_piece_ghost_model[i], p);
                }
            }
            Field_Draw(p, &g_field_cells[i], &g_field_bars[i], g_field_lines[i][g_db_index]);
        }
    } else if (g_mode_flags_latched & 0x400) {
        p = &g_players[1];
        Field_SetupView(p);
        if (p->flags & 1) {
            Piece_GetActive(p, &pc);
            Piece_DrawActive(&pc, &g_piece_active_model[1], p);
            Piece_GetNext(p, &pc);
            Piece_DrawNext(&pc, &g_piece_next_model[1], p);
            if ((p->flags & 0x410000) == 0x400000) {
                Piece_GetGhost(p, &pc);
                Piece_DrawGhost(&pc, &g_piece_ghost_model[1], p);
            }
        }
        Field_Draw(p, &g_field_cells[1], &g_field_bars[1], g_field_lines[1][g_db_index]);
    } else {
        p = &g_players[0];
        Field_SetupView(p);
        if (p->flags & 1) {
            Piece_GetActive(p, &pc);
            Piece_DrawActive(&pc, &g_piece_active_model[0], p);
            Piece_GetNext(p, &pc);
            Piece_DrawNext(&pc, &g_piece_next_model[0], p);
            if ((p->flags & 0x410000) == 0x400000) {
                Piece_GetGhost(p, &pc);
                Piece_DrawGhost(&pc, &g_piece_ghost_model[0], p);
            }
        }
        Field_Draw(p, &g_field_cells[0], &g_field_bars[0], g_field_lines[0][g_db_index]);
    }
}

void Field_SetupView(PlayerState *p) {
    SVECTOR *rot = SCRATCH_ROT;

    Matrix_Load(0);
    if (g_sys.attract != 0) {
        Matrix_Translate(-0xAF, 0, 0);
    } else if (g_mode_flags_latched & 0x8000) {
        if (p->flags & 0x10000000) {
            Matrix_Translate(g_scene.field_x[p->index] >> 12, 0x134, 0);
        } else {
            Matrix_Translate(g_scene.field_x[p->index] >> 12, 0, 0);
        }
    } else if (!(g_mode_flags_latched & 0x108)) {
        if (p->flags & 0x10000000) {
            Matrix_Translate(0, 0x134, 0);
        } else {
            Matrix_Translate(0, 0, 0);
        }
    } else {
        switch (p->index) {
        case 0:
            if (p->flags & 0x10000000) {
                Matrix_Translate(-0xAF, g_scene.field_y1 + 0x134, 0);
            } else {
                Matrix_Translate(-0xAF, g_scene.field_y1, 0);
            }
            break;
        case 1:
            if (p->flags & 0x10000000) {
                Matrix_Translate(0xAF, g_scene.field_y2 + 0x134, 0);
            } else {
                Matrix_Translate(0xAF, g_scene.field_y2, 0);
            }
            break;
        }
    }
    Matrix_Translate(p->field_pivot[0], p->field_pivot[1], p->field_pivot[2]);
    Matrix_RotateZYX(p->field_pivot_rot);
    Matrix_Translate(p->field_offset[0], p->field_offset[1], p->field_offset[2]);
    rot->vx = p->field_rot[0];
    rot->vy = p->field_rot[1];
    rot->vz = p->field_rot[2];
    if (p->flags & 0x10000000) {
        rot->vz += 0x800;
    }
    Matrix_RotateZYX(rot);
    Matrix_ScalePercent(p->field_scale_x, p->field_scale_y, 100);
    CompMatrix(g_view_matrix, g_matrix, &p->mat);
}

void Field_InitPrims(PlayerState *p, CellList *cl, BarList *bl) {
    s32 i;
    s32 j;
    CellPrim *cell;
    BarPrim *bar;
    DR_TPAGE *tp;

    cell = cl->cells;
    cl->hdr.type = 0x2C;
    for (i = 0; i < 200; i++, cell++) {
        for (j = 0; j < 2; j++) {
            POLY_FT4 *prim = &cell->prim[j];

            SetPolyFT4(prim);
            SetSemiTrans(prim, 0);
            SetShadeTex(prim, 0);
            prim->tpage = GetTPage(0, 2, 0x140, 0);
            prim->u0 = 8;
            prim->v0 = 8;
            prim->u1 = 16;
            prim->v1 = 8;
            prim->u2 = 8;
            prim->v2 = 16;
            prim->u3 = 16;
            prim->v3 = 16;
        }
    }
    cell->prim[0].tag = -1;
    bl->hdr.type = 0x28;
    bar = bl->bars;
    for (i = 0; i < 800; i++, bar++) {
        for (j = 0; j < 2; j++) {
            SetPolyF4(&bar->prim[j]);
            SetSemiTrans(&bar->prim[j], 0);
        }
    }
    bar->prim[0].tag = -1;
    Well_InitPrims(p, &g_well_models[p->index].bar_hdr);
    i = p->index;
    tp = g_well_tpages[i];
    SetDrawTPage(tp, 1, 0, 0x40);
    tp[1] = tp[0];
}

void Line_Project(LINE_F2 *prim) {
    s32 sz0;
    s32 sz1;

    gte_ldv0((SVECTOR *)HW_PTR(0x1F800000));
    gte_rtps();
    gte_ldv0((SVECTOR *)HW_PTR(0x1F800008));
    gte_stsz(&sz0);
    gte_stsxy(&prim->x0);
    gte_rtps();
    gte_stsz(&sz1);
    gte_stsxy(&prim->x1);
    sz0 = (sz0 + sz1) >> 4;
    if (sz0 >= 49 && sz0 < 1024) {
        Ot_AddPrim(&g_db->ot[sz0 + 4], prim);
    }
}

void Field_Draw(PlayerState *p, CellList *cellModel, BarList *barModel, LINE_F2 *line) {
    s32 sz0;
    s32 sz1;
    s32 i;
    s32 j;
    PrimHeader *cellHdr;
    PrimHeader *barHdr;
    CellPrim *cell;
    BarPrim *bar;
    POLY_FT4 *ft;
    POLY_F4 *f;
    SVECTOR *sv;
    s32 front;
    s32 left;
    s32 x0;
    s32 x1;
    s32 y0;
    s32 y1;
    s32 c;
    u8 item;
    u8 u;
    u8 v;
    u16 clut;
    u8 pal;
    u8 alpha;

    alpha = g_field_opacity[p->index] * 255 / 100;
    SetRotMatrix(&p->mat);
    SetTransMatrix(&p->mat);
    sv = (SVECTOR *)HW_PTR(0x1F800000);
    g_scratch_svec->vx = 0;
    g_scratch_svec->vy = 100;
    g_scratch_svec->vz = 0;
    gte_ldv0(g_scratch_svec);
    gte_rtps();
    gte_stsxy(g_scratch_sxy0);
    g_scratch_svec->vx = 100;
    gte_ldv0(g_scratch_svec);
    gte_rtps();
    gte_stsxy(g_scratch_sxy1);
    g_scratch_svec->vy = 0;
    gte_ldv0(g_scratch_svec);
    gte_rtps();
    gte_stsxy(g_scratch_sxy2);
    front = NormalClip(*g_scratch_sxy0, *g_scratch_sxy1, *g_scratch_sxy2) >= 0;
    g_scratch_svec->vx = 0;
    g_scratch_svec->vy = 100;
    g_scratch_svec->vz = 0;
    gte_ldv0(g_scratch_svec);
    gte_rtps();
    gte_stsxy(g_scratch_sxy0);
    g_scratch_svec->vz = 100;
    gte_ldv0(g_scratch_svec);
    gte_rtps();
    gte_stsxy(g_scratch_sxy1);
    g_scratch_svec->vy = 0;
    gte_ldv0(g_scratch_svec);
    gte_rtps();
    gte_stsxy(g_scratch_sxy2);
    y0 = 14;
    y1 = 28;
    left = NormalClip(*g_scratch_sxy0, *g_scratch_sxy1, *g_scratch_sxy2) >= 0;
    cell = cellModel->cells;
    cellHdr = &cellModel->hdr;
    bar = barModel->bars;
    barHdr = &barModel->hdr;
    pal = p->index * 3;
    for (i = 1; i < 21; i++) {
        x0 = -70;
        x1 = -56;
        for (j = 1; j < 11; j++) {
            c = p->field[i][j];
            if (c & 0x100) {
                item = g_item_block_clut[((c >> 11) & 0x1F) - 1];
            } else {
                item = 0;
            }
            if (c != 0 && !(c & 0x200)) {
                ft = &cell->prim[g_db_index];
                if (front) {
                    cell->v[0].vx = x0;
                    cell->v[0].vy = y1;
                    cell->v[0].vz = 5;
                    cell->v[1].vx = x1;
                    cell->v[1].vy = y1;
                    cell->v[1].vz = 5;
                    cell->v[2].vx = x0;
                    cell->v[2].vy = y0;
                    cell->v[2].vz = 5;
                    cell->v[3].vx = x1;
                    cell->v[3].vy = y0;
                    cell->v[3].vz = 5;
                    ft->r0 = ft->g0 = ft->b0 = 0x46;
                } else {
                    cell->v[0].vx = x1;
                    cell->v[0].vy = y1;
                    cell->v[0].vz = -5;
                    cell->v[1].vx = x0;
                    cell->v[1].vy = y1;
                    cell->v[1].vz = -5;
                    cell->v[2].vx = x1;
                    cell->v[2].vy = y0;
                    cell->v[2].vz = -5;
                    cell->v[3].vx = x0;
                    cell->v[3].vy = y0;
                    cell->v[3].vz = -5;
                    ft->r0 = ft->g0 = ft->b0 = 0x60;
                }
                v = 10;
                switch (c & 0xF0) {
                case 0x10:
                    u = 10;
                    clut = (((item >> 1) + (pal + 0x1F8)) << 6) | 1;
                    break;
                case 0x20:
                    u = 50;
                    clut = (((item >> 1) + (pal + 0x1F8)) << 6) | 9;
                    break;
                case 0x30:
                    u = 70;
                    clut = (((item >> 1) + (pal + 0x1F8)) << 6) | 10;
                    break;
                default:
                    u = 10;
                    if (p->flags & 0x20000000) {
                        clut = (((item >> 1) + (pal + 0x1F8)) << 6) | 1;
                    } else {
                        clut = (((item >> 1) + (pal + 0x1F8)) << 6) | (c & 0xF);
                    }
                    break;
                }
                if (item != 0) {
                    c = (c >> 11) & 0x1F;
                    c--;
                    u = g_item_block_uv[c][0] + 10;
                    v = g_item_block_uv[c][1] + 10;
                }
                if ((p->flags & 0x1000) && (c & 0xF) == g_drill_color[p->index]) {
                    u = 10;
                    v = 50;
                    clut = ((pal + 0x1F8) << 6) + 1;
                }
                ft->clut = clut;
                if (p->flags & 0x10000000) {
                    if (p->field_pivot_rot[2] != 0x800) {
                        ft->u0 = u - 1;
                        ft->v0 = v - 1;
                        ft->u1 = u + 7;
                        ft->v1 = v - 1;
                        ft->u2 = u - 1;
                        ft->v2 = v + 7;
                        ft->u3 = u + 7;
                        ft->v3 = v + 7;
                    } else {
                        ft->u0 = u;
                        ft->v0 = v;
                        ft->u1 = u + 8;
                        ft->v1 = v;
                        ft->u2 = u;
                        ft->v2 = v + 8;
                        ft->u3 = u + 8;
                        ft->v3 = v + 8;
                    }
                } else {
                    if (p->field_pivot_rot[2] == -0x800) {
                        ft->u0 = u - 1;
                        ft->v0 = v - 1;
                        ft->u1 = u + 7;
                        ft->v1 = v - 1;
                        ft->u2 = u - 1;
                        ft->v2 = v + 7;
                        ft->u3 = u + 7;
                        ft->v3 = v + 7;
                    } else {
                        ft->u0 = u;
                        ft->v0 = v;
                        ft->u1 = u + 8;
                        ft->v1 = v;
                        ft->u2 = u;
                        ft->v2 = v + 8;
                        ft->u3 = u + 8;
                        ft->v3 = v + 8;
                    }
                }
                cell++;
                if (p->field[i + 1][j] == 0) {
                    bar->v[0].vx = x1;
                    bar->v[0].vy = y1;
                    bar->v[0].vz = 5;
                    bar->v[1].vx = x0;
                    bar->v[1].vy = y1;
                    bar->v[1].vz = 5;
                    bar->v[2].vx = x1;
                    bar->v[2].vy = y1;
                    bar->v[2].vz = -5;
                    bar->v[3].vx = x0;
                    bar->v[3].vy = y1;
                    bar->v[3].vz = -5;
                    f = &bar->prim[g_db_index];
                    bar++;
                    f->r0 = f->g0 = f->b0 = 0x40;
                    f->code &= ~2;
                }
                if (p->field[i - 1][j] == 0) {
                    bar->v[0].vx = x1;
                    bar->v[0].vy = y0;
                    bar->v[0].vz = -5;
                    bar->v[1].vx = x0;
                    bar->v[1].vy = y0;
                    bar->v[1].vz = -5;
                    bar->v[2].vx = x1;
                    bar->v[2].vy = y0;
                    bar->v[2].vz = 5;
                    bar->v[3].vx = x0;
                    bar->v[3].vy = y0;
                    bar->v[3].vz = 5;
                    f = &bar->prim[g_db_index];
                    bar++;
                    f->r0 = f->g0 = f->b0 = 8;
                    f->code &= ~2;
                }
                if (left) {
                    if (p->field[i][j - 1] == 0) {
                        bar->v[0].vx = x0;
                        bar->v[0].vy = y1;
                        bar->v[0].vz = -5;
                        bar->v[1].vx = x0;
                        bar->v[1].vy = y1;
                        bar->v[1].vz = 5;
                        bar->v[2].vx = x0;
                        bar->v[2].vy = y0;
                        bar->v[2].vz = -5;
                        bar->v[3].vx = x0;
                        bar->v[3].vy = y0;
                        bar->v[3].vz = 5;
                        f = &bar->prim[g_db_index];
                        bar++;
                        f->r0 = f->g0 = f->b0 = 0x10;
                        f->code &= ~2;
                    }
                } else if (p->field[i][j + 1] == 0) {
                    bar->v[0].vx = x1;
                    bar->v[0].vy = y1;
                    bar->v[0].vz = 5;
                    bar->v[1].vx = x1;
                    bar->v[1].vy = y1;
                    bar->v[1].vz = -5;
                    bar->v[2].vx = x1;
                    bar->v[2].vy = y0;
                    bar->v[2].vz = 5;
                    bar->v[3].vx = x1;
                    bar->v[3].vy = y0;
                    bar->v[3].vz = -5;
                    f = &bar->prim[g_db_index];
                    bar++;
                    f->r0 = f->g0 = f->b0 = 0x20;
                    f->code &= ~2;
                }
            } else if ((((p->index == 0) ? (g_mode_flags_latched & 0x200) : (g_mode_flags_latched & 0x400)) &&
                        (p->flags & 1)) ||
                       g_sys.attract != 0) {
                if (!(p->flags & 0x10000)) {
                    if (p->field[i + 1][j] != 0 && i - 1 < 21) {
                        sv[0].vx = x0;
                        sv[0].vy = y1;
                        sv[0].vz = 5;
                        sv[1].vx = x1;
                        sv[1].vy = y1;
                        sv[1].vz = 5;
                        SetSemiTrans(line, 0);
                        gte_ldv0((SVECTOR *)HW_PTR(0x1F800000));
                        gte_rtps();
                        gte_ldv0((SVECTOR *)HW_PTR(0x1F800008));
                        gte_stsz(&sz0);
                        gte_stsxy(&line->x0);
                        gte_rtps();
                        gte_stsz(&sz1);
                        gte_stsxy(&line->x1);
                        sz0 = (sz0 + sz1) >> 4;
                        if (sz0 >= 49 && sz0 < 1024) {
                            Ot_AddPrim(&g_db->ot[sz0 + 4], line);
                        }
                        line++;
                    }
                    if (p->field[i - 1][j] != 0 && i - 1 > 0) {
                        sv[0].vx = x0;
                        sv[0].vy = y0;
                        sv[0].vz = 5;
                        sv[1].vx = x1;
                        sv[1].vy = y0;
                        sv[1].vz = 5;
                        SetSemiTrans(line, 0);
                        gte_ldv0((SVECTOR *)HW_PTR(0x1F800000));
                        gte_rtps();
                        gte_ldv0((SVECTOR *)HW_PTR(0x1F800008));
                        gte_stsz(&sz0);
                        gte_stsxy(&line->x0);
                        gte_rtps();
                        gte_stsz(&sz1);
                        gte_stsxy(&line->x1);
                        sz0 = (sz0 + sz1) >> 4;
                        if (sz0 >= 49 && sz0 < 1024) {
                            Ot_AddPrim(&g_db->ot[sz0 + 4], line);
                        }
                        line++;
                    }
                    if (p->field[i][j - 1] != 0 && j - 1 > 0) {
                        if (i == 1) {
                            sv[0].vx = x0;
                            sv[0].vy = y1;
                            sv[0].vz = 5;
                            sv[1].vx = x0;
                            sv[1].vy = y0 + 2;
                            sv[1].vz = 5;
                        } else {
                            sv[0].vx = x0;
                            sv[0].vy = y1;
                            sv[0].vz = 5;
                            sv[1].vx = x0;
                            sv[1].vy = y0;
                            sv[1].vz = 5;
                        }
                        SetSemiTrans(line, 0);
                        gte_ldv0((SVECTOR *)HW_PTR(0x1F800000));
                        gte_rtps();
                        gte_ldv0((SVECTOR *)HW_PTR(0x1F800008));
                        gte_stsz(&sz0);
                        gte_stsxy(&line->x0);
                        gte_rtps();
                        gte_stsz(&sz1);
                        gte_stsxy(&line->x1);
                        sz0 = (sz0 + sz1) >> 4;
                        if (sz0 >= 49 && sz0 < 1024) {
                            Ot_AddPrim(&g_db->ot[sz0 + 4], line);
                        }
                        line++;
                    }
                    if (p->field[i][j + 1] != 0 && j + 1 < 11) {
                        if (i == 1) {
                            sv[0].vx = x1;
                            sv[0].vy = y1;
                            sv[0].vz = 5;
                            sv[1].vx = x1;
                            sv[1].vy = y0 + 2;
                            sv[1].vz = 5;
                        } else {
                            sv[0].vx = x1;
                            sv[0].vy = y1;
                            sv[0].vz = 5;
                            sv[1].vx = x1;
                            sv[1].vy = y0;
                            sv[1].vz = 5;
                        }
                        SetSemiTrans(line, 0);
                        gte_ldv0((SVECTOR *)HW_PTR(0x1F800000));
                        gte_rtps();
                        gte_ldv0((SVECTOR *)HW_PTR(0x1F800008));
                        gte_stsz(&sz0);
                        gte_stsxy(&line->x0);
                        gte_rtps();
                        gte_stsz(&sz1);
                        gte_stsxy(&line->x1);
                        sz0 = (sz0 + sz1) >> 4;
                        if (sz0 >= 49 && sz0 < 1024) {
                            Ot_AddPrim(&g_db->ot[sz0 + 4], line);
                        }
                        line++;
                    }
                }
            }
            x0 = x1;
            x1 += 14;
        }
        y0 = y1;
        y1 += 14;
    }
    if (front) {
        bar->v[0].vx = -70;
        bar->v[0].vy = 294;
        bar->v[0].vz = 0;
        bar->v[1].vx = 70;
        bar->v[1].vy = 294;
        bar->v[1].vz = 0;
        bar->v[2].vx = -70;
        bar->v[2].vy = 14;
        bar->v[2].vz = 0;
        bar->v[3].vx = 70;
        bar->v[3].vy = 14;
        bar->v[3].vz = 0;
    } else {
        bar->v[0].vx = 70;
        bar->v[0].vy = 294;
        bar->v[0].vz = 0;
        bar->v[1].vx = -70;
        bar->v[1].vy = 294;
        bar->v[1].vz = 0;
        bar->v[2].vx = 70;
        bar->v[2].vy = 14;
        bar->v[2].vz = 0;
        bar->v[3].vx = -70;
        bar->v[3].vy = 14;
        bar->v[3].vz = 0;
    }
    i = cell - cellModel->cells;
    f = &bar->prim[g_db_index];
    f->r0 = f->g0 = f->b0 = alpha;
    f->code |= 2;
    cellHdr->count = i;
    bar++;
    if (i != 0) {
        Model_Draw(cellModel, &g_db->ot[4], g_db_index);
    }
    j = bar - barModel->bars;
    barHdr->count = j;
    if (j != 0) {
        Model_Draw(barModel, &g_db->ot[0x14], g_db_index);
    }
    Ot_AddPrim(&g_db->ot[0x80], &g_well_tpages[p->index][g_db_index]);
    Well_Draw(p, &g_well_models[p->index].bar_hdr);
}

void Well_InitPrims(PlayerState *p, PrimHeader *hdr) {
    BarPrim *bar;
    FacePrim *face;
    s32 i;
    s32 j;

    bar = (BarPrim *)(hdr + 1);
    hdr->count = 8;
    hdr->type = 0x28;
    for (i = 8; i < 16; bar++, i++) {
        for (j = 0; j < 2; j++) {
            SetPolyF4(&bar->prim[j]);
            SetSemiTrans(&bar->prim[j], 0);
        }
        bar->v[0].vx = g_well_vertices[i][0][0];
        bar->v[0].vy = g_well_vertices[i][0][1];
        bar->v[0].vz = g_well_vertices[i][0][2];
        bar->v[1].vx = g_well_vertices[i][1][0];
        bar->v[1].vy = g_well_vertices[i][1][1];
        bar->v[1].vz = g_well_vertices[i][1][2];
        bar->v[2].vx = g_well_vertices[i][2][0];
        bar->v[2].vy = g_well_vertices[i][2][1];
        bar->v[2].vz = g_well_vertices[i][2][2];
        bar->v[3].vx = g_well_vertices[i][3][0];
        bar->v[3].vy = g_well_vertices[i][3][1];
        bar->v[3].vz = g_well_vertices[i][3][2];
    }
    hdr = (PrimHeader *)bar;
    face = (FacePrim *)(hdr + 1);
    hdr->count = 8;
    hdr->type = 0x38;
    for (i = hdr->count; i != 0; i--, face++) {
        for (j = 0; j < 2; j++) {
            SetPolyG4(&face->prim[j]);
            SetSemiTrans(&face->prim[j], 0);
        }
    }
    face->prim[0].tag = -1;
    face = (FacePrim *)(hdr + 1);
    for (i = hdr->count / 2; i != 0; i--) {
        for (j = 0; j < 2; j++) {
            face->prim[j].r0 = 0xFA;
            face->prim[j].g0 = 0xFA;
            face->prim[j].b0 = 0xFA;
            face->prim[j].r1 = 0x96;
            face->prim[j].g1 = 0x96;
            face->prim[j].b1 = 0x9B;
            face->prim[j].r2 = 0x82;
            face->prim[j].g2 = 0x82;
            face->prim[j].b2 = 0x87;
            face->prim[j].r3 = 0x64;
            face->prim[j].g3 = 0x64;
            face->prim[j].b3 = 0x69;
        }
        face++;
        for (j = 0; j < 2; j++) {
            face->prim[j].r0 = 0x96;
            face->prim[j].g0 = 0x96;
            face->prim[j].b0 = 0x96;
            face->prim[j].r1 = 0x5A;
            face->prim[j].g1 = 0x5A;
            face->prim[j].b1 = 0x5A;
            face->prim[j].r2 = 0x50;
            face->prim[j].g2 = 0x50;
            face->prim[j].b2 = 0x50;
            face->prim[j].r3 = 0x32;
            face->prim[j].g3 = 0x32;
            face->prim[j].b3 = 0x32;
        }
        face++;
    }
    face = (FacePrim *)(hdr + 1);
    face->v[0].vx = -70;
    face->v[0].vy = 14;
    face->v[0].vz = 5;
    face->v[1].vx = 70;
    face->v[1].vy = 14;
    face->v[1].vz = 5;
    face->v[2].vx = -80;
    face->v[2].vy = 4;
    face->v[2].vz = 5;
    face->v[3].vx = 80;
    face->v[3].vy = 4;
    face->v[3].vz = 5;
    face = (FacePrim *)(hdr + 1) + 1;
    face->v[0].vx = 70;
    face->v[0].vy = 14;
    face->v[0].vz = -5;
    face->v[1].vx = -70;
    face->v[1].vy = 14;
    face->v[1].vz = -5;
    face->v[2].vx = 80;
    face->v[2].vy = 4;
    face->v[2].vz = -5;
    face->v[3].vx = -80;
    face->v[3].vy = 4;
    face->v[3].vz = -5;
    face = (FacePrim *)(hdr + 1) + 2;
    face->v[0].vx = -80;
    face->v[0].vy = 304;
    face->v[0].vz = 5;
    face->v[1].vx = 80;
    face->v[1].vy = 304;
    face->v[1].vz = 5;
    face->v[2].vx = -70;
    face->v[2].vy = 294;
    face->v[2].vz = 5;
    face->v[3].vx = 70;
    face->v[3].vy = 294;
    face->v[3].vz = 5;
    face = (FacePrim *)(hdr + 1) + 3;
    face->v[0].vx = 80;
    face->v[0].vy = 304;
    face->v[0].vz = -5;
    face->v[1].vx = -80;
    face->v[1].vy = 304;
    face->v[1].vz = -5;
    face->v[2].vx = 70;
    face->v[2].vy = 294;
    face->v[2].vz = -5;
    face->v[3].vx = -70;
    face->v[3].vy = 294;
    face->v[3].vz = -5;
    face = (FacePrim *)(hdr + 1) + 4;
    face->v[0].vx = -80;
    face->v[0].vy = 304;
    face->v[0].vz = 5;
    face->v[1].vx = -70;
    face->v[1].vy = 294;
    face->v[1].vz = 5;
    face->v[2].vx = -80;
    face->v[2].vy = 4;
    face->v[2].vz = 5;
    face->v[3].vx = -70;
    face->v[3].vy = 14;
    face->v[3].vz = 5;
    face = (FacePrim *)(hdr + 1) + 5;
    face->v[0].vx = -70;
    face->v[0].vy = 294;
    face->v[0].vz = -5;
    face->v[1].vx = -80;
    face->v[1].vy = 304;
    face->v[1].vz = -5;
    face->v[2].vx = -70;
    face->v[2].vy = 14;
    face->v[2].vz = -5;
    face->v[3].vx = -80;
    face->v[3].vy = 4;
    face->v[3].vz = -5;
    face = (FacePrim *)(hdr + 1) + 6;
    face->v[0].vx = 70;
    face->v[0].vy = 294;
    face->v[0].vz = 5;
    face->v[1].vx = 80;
    face->v[1].vy = 304;
    face->v[1].vz = 5;
    face->v[2].vx = 70;
    face->v[2].vy = 14;
    face->v[2].vz = 5;
    face->v[3].vx = 80;
    face->v[3].vy = 4;
    face->v[3].vz = 5;
    face = (FacePrim *)(hdr + 1) + 7;
    face->v[0].vx = 80;
    face->v[0].vy = 304;
    face->v[0].vz = -5;
    face->v[1].vx = 70;
    face->v[1].vy = 294;
    face->v[1].vz = -5;
    face->v[2].vx = 80;
    face->v[2].vy = 4;
    face->v[2].vz = -5;
    face->v[3].vx = 70;
    face->v[3].vy = 14;
    face->v[3].vz = -5;
}

void Well_Draw(PlayerState *p, PrimHeader *model) {
    PrimHeader *hdr;
    BarPrim *bar;
    FacePrim *face;
    s32 mode;
    s32 i;
    s32 j;
    s32 c;
    POLY_G4 *pp;

    mode = Item_IsHelperActive(p) != 0;
    if (Item_IsAttackActive(p->other) != 0) {
        mode = 2;
    }
    if (p->active_item == 0xF || p->active_item == 0x11) {
        mode = 3;
    }
    hdr = model;
    bar = (BarPrim *)(hdr + 1);
    hdr->count = 8;
    hdr->type = 0x28;
    for (i = 8; i < 16; bar++, i++) {
    }
    hdr = (PrimHeader *)bar;
    face = (FacePrim *)(hdr + 1);
    hdr->count = 8;
    hdr->type = 0x38;
    for (i = hdr->count / 2; i != 0; i--) {
        for (j = 0; j < 2; j++) {
            pp = &face->prim[j];
            switch (mode) {
            case 0:
                c = pp->r0;
                c += (0xFA - c) >> 1;
                pp->r0 = c;
                c = pp->g0;
                c += (0xFA - c) >> 1;
                pp->g0 = c;
                c = pp->b0;
                c += (0xFA - c) >> 1;
                pp->b0 = c;
                c = pp->r1;
                c += (0x96 - c) >> 1;
                pp->r1 = c;
                c = pp->g1;
                c += (0x96 - c) >> 1;
                pp->g1 = c;
                c = pp->b1;
                c += (0x9B - c) >> 1;
                pp->b1 = c;
                c = pp->r2;
                c += (0x82 - c) >> 1;
                pp->r2 = c;
                c = pp->g2;
                c += (0x82 - c) >> 1;
                pp->g2 = c;
                c = pp->b2;
                c += (0x87 - c) >> 1;
                pp->b2 = c;
                c = pp->r3;
                c += (0x64 - c) >> 1;
                pp->r3 = c;
                c = pp->g3;
                c += (0x64 - c) >> 1;
                pp->g3 = c;
                c = pp->b3;
                c += (0x69 - c) >> 1;
                pp->b3 = c;
                break;
            case 1:
                pp->r0 = 0x7D;
                pp->g0 = 0x7D;
                pp->b0 = 0xFA;
                pp->r1 = 0x4B;
                pp->g1 = 0x4B;
                pp->b1 = 0x9B;
                pp->r2 = 0x41;
                pp->g2 = 0x41;
                pp->b2 = 0x87;
                pp->r3 = 0x32;
                pp->g3 = 0x32;
                pp->b3 = 0x69;
                break;
            case 2:
                pp->r0 = 0xFA;
                pp->g0 = 0x7D;
                pp->b0 = 0x7D;
                pp->r1 = 0x96;
                pp->g1 = 0x4B;
                pp->b1 = 0x4D;
                pp->r2 = 0x82;
                pp->g2 = 0x41;
                pp->b2 = 0x43;
                pp->r3 = 0x64;
                pp->g3 = 0x32;
                pp->b3 = 0x34;
                break;
            case 3:
                pp->r0 = 0x7D;
                pp->g0 = 0xFA;
                pp->b0 = 0x7D;
                pp->r1 = 0x4B;
                pp->g1 = 0x96;
                pp->b1 = 0x4D;
                pp->r2 = 0x41;
                pp->g2 = 0x82;
                pp->b2 = 0x43;
                pp->r3 = 0x32;
                pp->g3 = 0x64;
                pp->b3 = 0x34;
                break;
            }
        }
        face++;
        for (j = 0; j < 2; j++) {
            pp = &face->prim[j];
            switch (mode) {
            case 0:
                c = pp->r0;
                c += (0x96 - c) >> 1;
                pp->r0 = c;
                c = pp->g0;
                c += (0x96 - c) >> 1;
                pp->g0 = c;
                c = pp->b0;
                c += (0x96 - c) >> 1;
                pp->b0 = c;
                c = pp->r1;
                c += (0x5A - c) >> 1;
                pp->r1 = c;
                c = pp->g1;
                c += (0x5A - c) >> 1;
                pp->g1 = c;
                c = pp->b1;
                c += (0x5A - c) >> 1;
                pp->b1 = c;
                c = pp->r2;
                c += (0x50 - c) >> 1;
                pp->r2 = c;
                c = pp->g2;
                c += (0x50 - c) >> 1;
                pp->g2 = c;
                c = pp->b2;
                c += (0x50 - c) >> 1;
                pp->b2 = c;
                c = pp->r3;
                c += (0x32 - c) >> 1;
                pp->r3 = c;
                c = pp->g3;
                c += (0x32 - c) >> 1;
                pp->g3 = c;
                c = pp->b3;
                c += (0x32 - c) >> 1;
                pp->b3 = c;
                break;
            case 1:
                pp->r0 = 0x4B;
                pp->g0 = 0x4B;
                pp->b0 = 0x96;
                pp->r1 = 0x2D;
                pp->g1 = 0x2D;
                pp->b1 = 0x5A;
                pp->r2 = 0x28;
                pp->g2 = 0x28;
                pp->b2 = 0x50;
                pp->r3 = 0x19;
                pp->g3 = 0x19;
                pp->b3 = 0x32;
                break;
            case 2:
                pp->r0 = 0x96;
                pp->g0 = 0x4B;
                pp->b0 = 0x4B;
                pp->r1 = 0x5A;
                pp->g1 = 0x2D;
                pp->b1 = 0x2D;
                pp->r2 = 0x50;
                pp->g2 = 0x28;
                pp->b2 = 0x28;
                pp->r3 = 0x32;
                pp->g3 = 0x19;
                pp->b3 = 0x19;
                break;
            case 3:
                pp->r0 = 0x4B;
                pp->g0 = 0x96;
                pp->b0 = 0x4B;
                pp->r1 = 0x2D;
                pp->g1 = 0x5A;
                pp->b1 = 0x2D;
                pp->r2 = 0x28;
                pp->g2 = 0x50;
                pp->b2 = 0x28;
                pp->r3 = 0x19;
                pp->g3 = 0x32;
                pp->b3 = 0x19;
                break;
            }
        }
        face++;
    }
    Model_Draw(model, &g_db->ot[4], g_db_index);
}

void Piece_InitPrims(Panel *panel) {
    s32 i;
    s32 j;
    PanelCell *cell;
    PanelBar *bar;

    panel->cell_w = 8;
    panel->cell_h = 0x2C;
    cell = panel->cells;
    for (i = 0; i < 8; i++, cell++) {
        for (j = 0; j < 2; j++) {
            POLY_FT4 *p = &cell->prim[j];

            SetPolyFT4(p);
            SetSemiTrans(p, 0);
            SetShadeTex(p, 0);
            p->tpage = GetTPage(0, 2, 0x140, 0);
            p->u0 = 8;
            p->v0 = 8;
            p->u1 = 16;
            p->v1 = 8;
            p->u2 = 8;
            p->v2 = 16;
            p->u3 = 16;
            p->v3 = 16;
        }
    }
    panel->bar_w = 16;
    panel->bar_h = 0x28;
    bar = panel->bars;
    for (i = 0; i < 16; i++, bar++) {
        for (j = 0; j < 2; j++) {
            SetPolyF4(&bar->prim[j]);
            SetSemiTrans(&bar->prim[j], 0);
        }
    }
    bar->prim[0].tag = -1;
}

void Piece_DrawActive(Piece *pc, PieceModel *model, PlayerState *p) {
    CellPrim *cell;
    BarPrim *bar;
    POLY_FT4 *ft;
    POLY_F4 *f;
    s32 type;
    s32 rot;
    s32 x0;
    s32 x1;
    s32 y0;
    s32 y1;
    u16 clut;
    u16 flash;
    u8 pal;
    u8 item;
    u8 u;
    u8 v;
    s32 i;
    s32 j;

    if (pc->flags & 0x400) {
        p->lock_flash = 0;
        return;
    }
    cell = model->cells;
    type = pc->flags & 0xF;
    bar = model->bars;
    rot = pc->rot;
    clut = rand() % 7 + 0x7E02;
    y0 = pc->y;
    if ((pc->flags & 0xF0) == 0x50) {
        y0 += 14;
    }
    y1 = y0 + 14;
    if (p->lock_flash > 0) {
        if (p->lock_flash < 4) {
            p->lock_flash++;
        } else {
            Sound_Play(0, 0, -1);
            p->lock_flash = -1;
        }
    }
    pal = p->index * 3;
    if (pc->flags & 0x100) {
        item = g_item_block_clut[(pc->flags >> 11) - 1];
    } else {
        item = 0;
    }
    flash = (((item >> 1) + (pal + 0x1F8)) << 6) | 9;
    for (i = 0; i < 4; i++) {
        x0 = pc->x;
        if ((pc->flags & 0xF0) == 0x50) {
            x0 -= 28;
            y0 -= 14;
        }
        x1 = x0 + 14;
        for (j = 0; j < 4; j++) {
            if ((pc->flags & 0xF0) == 0x50) {
                x1 += 14;
            }
            if (g_piece_shapes[type][i][rot][j] != 0) {
                v = 10;
                switch (pc->flags & 0xF0) {
                case 0x10:
                    clut = (((item >> 1) + (pal + 0x1F8)) << 6) + 1;
                    u = 10;
                    break;
                case 0x20:
                    clut = (((item >> 1) + (pal + 0x1F8)) << 6) + 9;
                    u = 50;
                    break;
                case 0x30:
                    clut = (((item >> 1) + (pal + 0x1F8)) << 6) + 10;
                    u = 70;
                    break;
                case 0x40:
                    u = 10;
                    break;
                default:
                    if (p->flags & 0x20000000) {
                        clut = (((item >> 1) + (pal + 0x1F8)) << 6) + 1;
                        u = 10;
                    } else {
                        u = 10;
                        clut = (((item >> 1) + (pal + 0x1F8)) << 6) | (type & 0x3F);
                    }
                    break;
                }
                if (item != 0) {
                    v = (pc->flags >> 11) - 1;
                    u = g_item_block_uv[v][0] + 10;
                    v = g_item_block_uv[v][1] + 10;
                }
                cell->v[0].vx = x0;
                cell->v[0].vy = y1;
                cell->v[0].vz = 5;
                cell->v[1].vx = x1;
                cell->v[1].vy = y1;
                cell->v[1].vz = 5;
                cell->v[2].vx = x0;
                cell->v[2].vy = y0;
                cell->v[2].vz = 5;
                cell->v[3].vx = x1;
                cell->v[3].vy = y0;
                cell->v[3].vz = 5;
                ft = &cell->prim[g_db_index];
                if (p->lock_flash > 0) {
                    ft->clut = flash;
                    ft->r0 = ft->g0 = ft->b0 = 0xFF;
                } else {
                    ft->clut = clut;
                    ft->r0 = ft->g0 = ft->b0 = p->lock_delay * 3 + 0x46;
                }
                if (p->flags & 0x10000000) {
                    if (p->field_pivot_rot[2] != 0x800) {
                        ft->u0 = u - 1;
                        ft->v0 = v - 1;
                        ft->u1 = u + 7;
                        ft->v1 = v - 1;
                        ft->u2 = u - 1;
                        ft->v2 = v + 7;
                        ft->u3 = u + 7;
                        ft->v3 = v + 7;
                    } else {
                        ft->u0 = u;
                        ft->v0 = v;
                        ft->u1 = u + 8;
                        ft->v1 = v;
                        ft->u2 = u;
                        ft->v2 = v + 8;
                        ft->u3 = u + 8;
                        ft->v3 = v + 8;
                    }
                } else {
                    if (p->field_pivot_rot[2] == -0x800) {
                        ft->u0 = u - 1;
                        ft->v0 = v - 1;
                        ft->u1 = u + 7;
                        ft->v1 = v - 1;
                        ft->u2 = u - 1;
                        ft->v2 = v + 7;
                        ft->u3 = u + 7;
                        ft->v3 = v + 7;
                    } else {
                        ft->u0 = u;
                        ft->v0 = v;
                        ft->u1 = u + 8;
                        ft->v1 = v;
                        ft->u2 = u;
                        ft->v2 = v + 8;
                        ft->u3 = u + 8;
                        ft->v3 = v + 8;
                    }
                }
                cell++;
                cell->v[0].vx = x1;
                cell->v[0].vy = y1;
                cell->v[0].vz = -5;
                cell->v[1].vx = x0;
                cell->v[1].vy = y1;
                cell->v[1].vz = -5;
                cell->v[2].vx = x1;
                cell->v[2].vy = y0;
                cell->v[2].vz = -5;
                cell->v[3].vx = x0;
                cell->v[3].vy = y0;
                cell->v[3].vz = -5;
                ft = &cell->prim[g_db_index];
                ft->clut = clut;
                ft->r0 = ft->g0 = ft->b0 = 0x60;
                ft->u0 = u;
                ft->v0 = v;
                ft->u1 = u + 8;
                ft->v1 = v;
                ft->u2 = u;
                ft->v2 = v + 8;
                ft->u3 = u + 8;
                ft->v3 = v + 8;
                cell++;
                bar->v[0].vx = x1;
                bar->v[0].vy = y1;
                bar->v[0].vz = 5;
                bar->v[1].vx = x0;
                bar->v[1].vy = y1;
                bar->v[1].vz = 5;
                bar->v[2].vx = x1;
                bar->v[2].vy = y1;
                bar->v[2].vz = -5;
                bar->v[3].vx = x0;
                bar->v[3].vy = y1;
                bar->v[3].vz = -5;
                f = &bar->prim[g_db_index];
                f->r0 = f->g0 = f->b0 = 0x40;
                bar++;
                bar->v[0].vx = x1;
                bar->v[0].vy = y0;
                bar->v[0].vz = -5;
                bar->v[1].vx = x0;
                bar->v[1].vy = y0;
                bar->v[1].vz = -5;
                bar->v[2].vx = x1;
                bar->v[2].vy = y0;
                bar->v[2].vz = 5;
                bar->v[3].vx = x0;
                bar->v[3].vy = y0;
                bar->v[3].vz = 5;
                f = &bar->prim[g_db_index];
                f->r0 = f->g0 = f->b0 = 8;
                bar++;
                bar->v[0].vx = x0;
                bar->v[0].vy = y1;
                bar->v[0].vz = -5;
                bar->v[1].vx = x0;
                bar->v[1].vy = y1;
                bar->v[1].vz = 5;
                bar->v[2].vx = x0;
                bar->v[2].vy = y0;
                bar->v[2].vz = -5;
                bar->v[3].vx = x0;
                bar->v[3].vy = y0;
                bar->v[3].vz = 5;
                f = &bar->prim[g_db_index];
                f->r0 = f->g0 = f->b0 = 0x10;
                bar++;
                bar->v[0].vx = x1;
                bar->v[0].vy = y1;
                bar->v[0].vz = 5;
                bar->v[1].vx = x1;
                bar->v[1].vy = y1;
                bar->v[1].vz = -5;
                bar->v[2].vx = x1;
                bar->v[2].vy = y0;
                bar->v[2].vz = 5;
                bar->v[3].vx = x1;
                bar->v[3].vy = y0;
                bar->v[3].vz = -5;
                f = &bar->prim[g_db_index];
                f->r0 = f->g0 = f->b0 = 0x20;
                bar++;
            }
            x0 = x1;
            x1 += 14;
        }
        y1 = y0;
        y0 -= 14;
    }
    Model_Draw(model, &g_db->ot[5], g_db_index);
}

void Piece_DrawNext(Piece *pc, PieceModel *model, PlayerState *p) {
    CellPrim *cell;
    BarPrim *bar;
    POLY_FT4 *ft;
    POLY_F4 *f;
    s32 type;
    s32 rot;
    s32 x0;
    s32 x1;
    s32 y0;
    s32 y1;
    u16 clut;
    u8 pal;
    u8 item;
    u8 u;
    u8 v;
    s32 i;
    s32 j;

    cell = model->cells;
    if (pc->flags & 0x400) {
        return;
    }
    type = pc->flags & 0xF;
    bar = model->bars;
    rot = pc->rot;
    clut = rand() % 7 + 0x7E02;
    y0 = pc->y;
    if ((pc->flags & 0xF0) == 0x50) {
        y0 += 14;
    }
    y1 = y0 + 14;
    pal = p->index * 3;
    if (pc->flags & 0x100) {
        item = g_item_block_clut[(pc->flags >> 11) - 1];
    } else {
        item = 0;
    }
    for (i = 0; i < 4; i++) {
        x0 = pc->x;
        if ((pc->flags & 0xF0) == 0x50) {
            x0 -= 28;
            y0 -= 14;
        }
        x1 = x0 + 14;
        for (j = 0; j < 4; j++) {
            if ((pc->flags & 0xF0) == 0x50) {
                x1 += 14;
            }
            if (g_piece_shapes[type][i][rot][j] != 0) {
                v = 10;
                switch (pc->flags & 0xF0) {
                case 0x10:
                    clut = (((item >> 1) + (pal + 0x1F8)) << 6) + 1;
                    u = 10;
                    break;
                case 0x20:
                    clut = (((item >> 1) + (pal + 0x1F8)) << 6) + 9;
                    u = 50;
                    break;
                case 0x30:
                    clut = (((item >> 1) + (pal + 0x1F8)) << 6) + 10;
                    u = 70;
                    break;
                case 0x40:
                    u = 10;
                    break;
                default:
                    u = 10;
                    if (p->flags & 0x20000000) {
                        clut = (((item >> 1) + (pal + 0x1F8)) << 6) + 1;
                    } else {
                        clut = (((item >> 1) + (pal + 0x1F8)) << 6) | (type & 0x3F);
                    }
                    break;
                }
                if (item != 0) {
                    v = (pc->flags >> 11) - 1;
                    u = g_item_block_uv[v][0] + 10;
                    v = g_item_block_uv[v][1] + 10;
                }
                cell->v[0].vx = x0;
                cell->v[0].vy = y1;
                cell->v[0].vz = 5;
                cell->v[1].vx = x1;
                cell->v[1].vy = y1;
                cell->v[1].vz = 5;
                cell->v[2].vx = x0;
                cell->v[2].vy = y0;
                cell->v[2].vz = 5;
                cell->v[3].vx = x1;
                cell->v[3].vy = y0;
                cell->v[3].vz = 5;
                ft = &cell->prim[g_db_index];
                ft->clut = clut;
                ft->r0 = ft->g0 = ft->b0 = 0x80;
                if (p->flags & 0x10000000) {
                    if (p->field_pivot_rot[2] != 0x800) {
                        ft->u0 = u - 1;
                        ft->v0 = v - 1;
                        ft->u1 = u + 7;
                        ft->v1 = v - 1;
                        ft->u2 = u - 1;
                        ft->v2 = v + 7;
                        ft->u3 = u + 7;
                        ft->v3 = v + 7;
                    } else {
                        ft->u0 = u;
                        ft->v0 = v;
                        ft->u1 = u + 8;
                        ft->v1 = v;
                        ft->u2 = u;
                        ft->v2 = v + 8;
                        ft->u3 = u + 8;
                        ft->v3 = v + 8;
                    }
                } else {
                    if (p->field_pivot_rot[2] == -0x800) {
                        ft->u0 = u - 1;
                        ft->v0 = v - 1;
                        ft->u1 = u + 7;
                        ft->v1 = v - 1;
                        ft->u2 = u - 1;
                        ft->v2 = v + 7;
                        ft->u3 = u + 7;
                        ft->v3 = v + 7;
                    } else {
                        ft->u0 = u;
                        ft->v0 = v;
                        ft->u1 = u + 8;
                        ft->v1 = v;
                        ft->u2 = u;
                        ft->v2 = v + 8;
                        ft->u3 = u + 8;
                        ft->v3 = v + 8;
                    }
                }
                cell++;
                cell->v[0].vx = x1;
                cell->v[0].vy = y1;
                cell->v[0].vz = -5;
                cell->v[1].vx = x0;
                cell->v[1].vy = y1;
                cell->v[1].vz = -5;
                cell->v[2].vx = x1;
                cell->v[2].vy = y0;
                cell->v[2].vz = -5;
                cell->v[3].vx = x0;
                cell->v[3].vy = y0;
                cell->v[3].vz = -5;
                ft = &cell->prim[g_db_index];
                ft->clut = clut;
                ft->r0 = ft->g0 = ft->b0 = 0x60;
                ft->u0 = u;
                ft->v0 = v;
                ft->u1 = u + 8;
                ft->v1 = v;
                ft->u2 = u;
                ft->v2 = v + 8;
                ft->u3 = u + 8;
                ft->v3 = v + 8;
                cell++;
                bar->v[0].vx = x1;
                bar->v[0].vy = y1;
                bar->v[0].vz = 5;
                bar->v[1].vx = x0;
                bar->v[1].vy = y1;
                bar->v[1].vz = 5;
                bar->v[2].vx = x1;
                bar->v[2].vy = y1;
                bar->v[2].vz = -5;
                bar->v[3].vx = x0;
                bar->v[3].vy = y1;
                bar->v[3].vz = -5;
                f = &bar->prim[g_db_index];
                f->r0 = f->g0 = f->b0 = 0x40;
                bar++;
                bar->v[0].vx = x1;
                bar->v[0].vy = y0;
                bar->v[0].vz = -5;
                bar->v[1].vx = x0;
                bar->v[1].vy = y0;
                bar->v[1].vz = -5;
                bar->v[2].vx = x1;
                bar->v[2].vy = y0;
                bar->v[2].vz = 5;
                bar->v[3].vx = x0;
                bar->v[3].vy = y0;
                bar->v[3].vz = 5;
                f = &bar->prim[g_db_index];
                f->r0 = f->g0 = f->b0 = 8;
                bar++;
                bar->v[0].vx = x0;
                bar->v[0].vy = y1;
                bar->v[0].vz = -5;
                bar->v[1].vx = x0;
                bar->v[1].vy = y1;
                bar->v[1].vz = 5;
                bar->v[2].vx = x0;
                bar->v[2].vy = y0;
                bar->v[2].vz = -5;
                bar->v[3].vx = x0;
                bar->v[3].vy = y0;
                bar->v[3].vz = 5;
                f = &bar->prim[g_db_index];
                f->r0 = f->g0 = f->b0 = 0x10;
                bar++;
                bar->v[0].vx = x1;
                bar->v[0].vy = y1;
                bar->v[0].vz = 5;
                bar->v[1].vx = x1;
                bar->v[1].vy = y1;
                bar->v[1].vz = -5;
                bar->v[2].vx = x1;
                bar->v[2].vy = y0;
                bar->v[2].vz = 5;
                bar->v[3].vx = x1;
                bar->v[3].vy = y0;
                bar->v[3].vz = -5;
                f = &bar->prim[g_db_index];
                f->r0 = f->g0 = f->b0 = 0x20;
                bar++;
            }
            x0 = x1;
            x1 += 14;
        }
        y1 = y0;
        y0 -= 14;
    }
    Model_Draw(model, &g_db->ot[4], g_db_index);
}

void Piece_DrawGhost(Piece *pc, PieceModel *model, PlayerState *p) {
    CellPrim *cell;
    BarPrim *bar;
    POLY_FT4 *ft;
    POLY_F4 *f;
    s32 type;
    s32 rot;
    s32 x0;
    s32 x1;
    s32 y0;
    s32 y1;
    u16 clut;
    u8 pal;
    u8 item;
    u8 u;
    u8 v;
    s32 i;
    s32 j;

    cell = model->cells;
    if (pc->flags & 0x400) {
        return;
    }
    type = pc->flags & 0xF;
    bar = model->bars;
    rot = pc->rot;
    clut = rand() % 7 + 0x7E02;
    y0 = pc->y;
    if ((pc->flags & 0xF0) == 0x50) {
        y0 += 14;
    }
    y1 = y0 + 14;
    pal = p->index * 3;
    if (pc->flags & 0x100) {
        item = g_item_block_clut[(pc->flags >> 11) - 1];
    } else {
        item = 0;
    }
    for (i = 0; i < 4; i++) {
        x0 = pc->x;
        if ((pc->flags & 0xF0) == 0x50) {
            x0 -= 28;
            y0 -= 14;
        }
        x1 = x0 + 14;
        for (j = 0; j < 4; j++) {
            if ((pc->flags & 0xF0) == 0x50) {
                x1 += 14;
            }
            if (g_piece_shapes[type][i][rot][j] != 0) {
                v = 10;
                switch (pc->flags & 0xF0) {
                case 0x10:
                    clut = (((item >> 1) + (pal + 0x1F8)) << 6) + 1;
                    u = 10;
                    break;
                case 0x20:
                    clut = (((item >> 1) + (pal + 0x1F8)) << 6) + 9;
                    u = 50;
                    break;
                case 0x30:
                    clut = (((item >> 1) + (pal + 0x1F8)) << 6) + 10;
                    u = 70;
                    break;
                case 0x40:
                    u = 10;
                    break;
                default:
                    if (p->flags & 0x20000000) {
                        u = 10;
                        clut = (((item >> 1) + (pal + 0x1F8)) << 6) + 1;
                    } else {
                        u = 10;
                        clut = (((item >> 1) + (pal + 0x1F8)) << 6) | (type & 0x3F);
                    }
                    break;
                }
                if (item != 0) {
                    v = (pc->flags >> 11) - 1;
                    u = g_item_block_uv[v][0] + 10;
                    v = g_item_block_uv[v][1] + 10;
                }
                cell->v[0].vx = x0;
                cell->v[0].vy = y1;
                cell->v[0].vz = 5;
                cell->v[1].vx = x1;
                cell->v[1].vy = y1;
                cell->v[1].vz = 5;
                cell->v[2].vx = x0;
                cell->v[2].vy = y0;
                cell->v[2].vz = 5;
                cell->v[3].vx = x1;
                cell->v[3].vy = y0;
                cell->v[3].vz = 5;
                ft = &cell->prim[g_db_index];
                ft->clut = clut;
                ft->r0 = ft->g0 = ft->b0 = 0x2A;
                if (p->flags & 0x10000000) {
                    ft->u0 = u - 1;
                    ft->v0 = v - 1;
                    ft->u1 = u + 7;
                    ft->v1 = v - 1;
                    ft->u2 = u - 1;
                    ft->v2 = v + 7;
                    ft->u3 = u + 7;
                    ft->v3 = v + 7;
                } else {
                    ft->u0 = u;
                    ft->v0 = v;
                    ft->u1 = u + 8;
                    ft->v1 = v;
                    ft->u2 = u;
                    ft->v2 = v + 8;
                    ft->u3 = u + 8;
                    ft->v3 = v + 8;
                }
                cell++;
                cell->v[0].vx = x1;
                cell->v[0].vy = y1;
                cell->v[0].vz = -5;
                cell->v[1].vx = x0;
                cell->v[1].vy = y1;
                cell->v[1].vz = -5;
                cell->v[2].vx = x1;
                cell->v[2].vy = y0;
                cell->v[2].vz = -5;
                cell->v[3].vx = x0;
                cell->v[3].vy = y0;
                cell->v[3].vz = -5;
                ft = &cell->prim[g_db_index];
                ft->clut = clut;
                ft->r0 = ft->g0 = ft->b0 = 0x20;
                ft->u0 = u;
                ft->v0 = v;
                ft->u1 = u + 8;
                ft->v1 = v;
                ft->u2 = u;
                ft->v2 = v + 8;
                ft->u3 = u + 8;
                ft->v3 = v + 8;
                cell++;
                bar->v[0].vx = x1;
                bar->v[0].vy = y1;
                bar->v[0].vz = 5;
                bar->v[1].vx = x0;
                bar->v[1].vy = y1;
                bar->v[1].vz = 5;
                bar->v[2].vx = x1;
                bar->v[2].vy = y1;
                bar->v[2].vz = -5;
                bar->v[3].vx = x0;
                bar->v[3].vy = y1;
                bar->v[3].vz = -5;
                f = &bar->prim[g_db_index];
                f->r0 = f->g0 = f->b0 = 0x10;
                bar++;
                bar->v[0].vx = x1;
                bar->v[0].vy = y0;
                bar->v[0].vz = -5;
                bar->v[1].vx = x0;
                bar->v[1].vy = y0;
                bar->v[1].vz = -5;
                bar->v[2].vx = x1;
                bar->v[2].vy = y0;
                bar->v[2].vz = 5;
                bar->v[3].vx = x0;
                bar->v[3].vy = y0;
                bar->v[3].vz = 5;
                f = &bar->prim[g_db_index];
                f->r0 = f->g0 = f->b0 = 2;
                bar++;
                bar->v[0].vx = x0;
                bar->v[0].vy = y1;
                bar->v[0].vz = -5;
                bar->v[1].vx = x0;
                bar->v[1].vy = y1;
                bar->v[1].vz = 5;
                bar->v[2].vx = x0;
                bar->v[2].vy = y0;
                bar->v[2].vz = -5;
                bar->v[3].vx = x0;
                bar->v[3].vy = y0;
                bar->v[3].vz = 5;
                f = &bar->prim[g_db_index];
                f->r0 = f->g0 = f->b0 = 5;
                bar++;
                bar->v[0].vx = x1;
                bar->v[0].vy = y1;
                bar->v[0].vz = 5;
                bar->v[1].vx = x1;
                bar->v[1].vy = y1;
                bar->v[1].vz = -5;
                bar->v[2].vx = x1;
                bar->v[2].vy = y0;
                bar->v[2].vz = 5;
                bar->v[3].vx = x1;
                bar->v[3].vy = y0;
                bar->v[3].vz = -5;
                f = &bar->prim[g_db_index];
                f->r0 = f->g0 = f->b0 = 10;
                bar++;
            }
            x0 = x1;
            x1 += 14;
        }
        y1 = y0;
        y0 -= 14;
    }
    Model_Draw(model, &g_db->ot[5], g_db_index);
}

void Piece_GetActive(PlayerState *p, ActivePiece *out) {
    s32 col = p->x.w.hi - 6;
    s32 row = p->y.w.hi;

    out->x = col * 14;
    out->y = row * 14;
    out->piece = p->piece;
    out->rot = p->rot;
    SetRotMatrix(&p->mat);
    SetTransMatrix(&p->mat);
}

void Piece_GetNext(PlayerState *obj, Vec *v) {
    v->x = -28;
    v->y = 336;
    v->z = obj->next_piece;
    v->pad = 0;
    SetRotMatrix(IMPLICIT_ARG(obj));
    SetTransMatrix(obj);
}

void Piece_GetGhost(PlayerState *p, RECT *r) {
    s32 y = p->y.w.hi;
    s32 i = y;
    s32 x = (p->x.w.hi - 6) * 14;

    while (i > 0) {
        if (Piece_Collides(p, p->x.w.hi, y - 1, p->rot) != 0) {
            i = 0;
        } else {
            y = y - 1;
        }
        i--;
    }
    y *= 14;
    r->x = x;
    r->y = y;
    r->w = p->piece;
    r->h = p->rot;
    SetRotMatrix(&p->mat);
    SetTransMatrix(&p->mat);
}

s32 Piece_Collides(PlayerState *p, s16 x, s16 y, s16 rot) {
    s16 type;
    s32 i;
    s32 j;

    type = p->piece & 0xF;
    if ((p->piece & 0xF0) == 0x50) {
        x -= 2;
        y++;
        for (i = 0; i < 8; i++) {
            if (y - i < 22) {
                for (j = 0; j < 8; j++) {
                    if (g_piece_shapes[type][i / 2][rot][j / 2] != 0 && p->field[y - i][x + j] != 0) {
                        return 1;
                    }
                }
            }
        }
        return 0;
    }
    for (i = 0; i < 4; i++) {
        if (y - i < 22) {
            for (j = 0; j < 4; j++) {
                if (g_piece_shapes[type][i][rot][j] != 0 && p->field[y - i][x + j] != 0) {
                    return 1;
                }
            }
        }
    }
    return 0;
}

s32 Piece_CheckRotation(PlayerState *p, s16 x, s16 y, s16 rot) {
    s16 type;
    s32 i;
    s32 j;
    s32 k;

    type = p->piece & 0xF;
    if ((p->piece & 0xF0) == 0x50) {
        x -= 2;
        y++;
        for (i = 0; i < 8; i++) {
            if (y - i < 22) {
                for (j = 0; j < 8; j++) {
                    if (g_piece_shapes[type][i / 2][rot][j / 2] != 0 && p->field[y - i][x + j] != 0) {
                        if (type != 2 && j != 2 && j != 3) {
                            for (k = 1; k < 2; k++) {
                                if (Piece_Collides(p, x + k * 2 + 2, y - 1, rot) == 0) {
                                    p->x.w.hi += k * 2;
                                    return 0;
                                }
                            }
                            for (k = 1; k < 2; k++) {
                                if (Piece_Collides(p, x - k * 2 + 2, y - 1, rot) == 0) {
                                    p->x.w.hi -= k * 2;
                                    return 0;
                                }
                            }
                        }
                        return 1;
                    }
                }
            }
        }
        return 0;
    }
    for (i = 0; i < 4; i++) {
        if (y - i < 22) {
            for (j = 0; j < 4; j++) {
                if ((u32)(x + j) < 12 && g_piece_shapes[type][i][rot][j] != 0 && p->field[y - i][x + j] != 0) {
                    if (type != 2 && j != 1) {
                        for (k = 1; k < 2; k++) {
                            if (Piece_Collides(p, x + k, y, rot) == 0) {
                                p->x.w.hi += k;
                                return 0;
                            }
                        }
                        for (k = 1; k < 2; k++) {
                            if (Piece_Collides(p, x - k, y, rot) == 0) {
                                p->x.w.hi -= k;
                                return 0;
                            }
                        }
                    }
                    return 1;
                }
            }
        }
    }
    return 0;
}

void Piece_Lock(PlayerState *p) {
    s32 type;
    s16 x;
    s32 rot;
    s16 y;
    s32 i;
    s32 j;
    u32 tmp;

    if (p->piece & 0x400) {
        return;
    }
    type = p->piece & 0xF;
    x = p->x.w.hi;
    rot = (s16)p->rot;
    y = p->y.w.hi;
    i = 0;
    if ((p->piece & 0xF0) == 0x50) {
        x -= 2;
        y += 1;
        for (; i < 8; i++) {
            if (y - i < 22) {
                for (j = 0; j < 8; j++) {
                    if (g_piece_shapes[type][i / 2][rot][j / 2] != 0) {
                        p->field[y - i][x + j] = p->piece;
                        if (p->piece & 0x100) {
                            p->field[y - i][x + j] |= 0x100;
                            tmp = p->piece;
                            p->field[y - i][x + j] |= tmp & 0xF800;
                        }
                    }
                }
            }
        }
    } else {
        for (; i < 4; i++) {
            if (y - i < 22) {
                for (j = 0; j < 4; j++) {
                    if (g_piece_shapes[type][i][rot][j] != 0) {
                        p->field[y - i][x + j] = p->piece;
                        if (p->piece & 0x100) {
                            p->field[y - i][x + j] |= 0x100;
                            tmp = p->piece;
                            p->field[y - i][x + j] |= tmp & 0xF800;
                        }
                    }
                }
            }
        }
    }
    p->piece |= 0x400;
}

s32 Player_UpdateDas(RepeatState *s, s32 pad) {
    s32 result = 0;

    if (g_pad_history[0].u.p[pad] & 0x2000) {
        if (g_pad_pressed[pad] & 0x2000) {
            s->clear_hold_frames = 0;
            result = 0x2000;
        } else if (s->clear_hold_frames < 14) {
            s->clear_hold_frames++;
        } else {
            result = 0x2000;
        }
    }
    if (g_pad_history[0].u.p[pad] & 0x8000) {
        if (g_pad_pressed[pad] & 0x8000) {
            s->clear_hold_frames = 0;
            result = 0x8000;
        } else if (s->clear_hold_frames < 14) {
            s->clear_hold_frames++;
        } else {
            result = 0x8000;
        }
    }
    return result;
}

void Piece_Shatter(PlayerState *p) {
    s32 type;
    s16 x;
    s32 rot;
    s16 y;
    s32 i;
    s32 j;
    BlockObj *o;

    if ((u16)p->piece >> 11) {
        VsHud_ClearNextItem(p->index);
    }
    Sound_Play(0, 2, -1);
    type = p->piece & 0xF;
    x = p->x.w.hi;
    rot = (s16)p->rot;
    y = p->y.w.hi;
    i = 0;
    if ((p->piece & 0xF0) == 0x50) {
        x -= 2;
        y += 1;
        for (; i < 4; i++) {
            for (j = 0; j < 4; j++) {
                if (g_piece_shapes[type][i][rot][j] != 0) {
                    o = (BlockObj *)Object_Alloc();
                    if (o != NULL) {
                        o->active = 1;
                        o->type = 0;
                        o->arg = 1;
                        o->y = y - i * 2;
                        o->x = x + j * 2;
                        o->kind = type;
                        o->owner = p;
                    }
                }
            }
        }
    } else {
        for (; i < 4; i++) {
            for (j = 0; j < 4; j++) {
                if (g_piece_shapes[type][i][rot][j] != 0) {
                    o = (BlockObj *)Object_Alloc();
                    if (o != NULL) {
                        o->active = 1;
                        o->y = y - i;
                        o->type = 0;
                        o->arg = 0;
                        o->x = x + j;
                        o->kind = type;
                        o->owner = p;
                    }
                }
            }
        }
    }
    p->piece &= ~0x50;
    p->piece |= 0x400;
}

void Block_FlyOut(MATRIX *mat, s32 row, s32 col, s32 color) {
    MATRIX m;
    CubeModel model;
    CubeFace *f;
    POLY_F4 *p;
    u8 r, g, b;
    s32 i, j;
    Fixed x, y;
    s32 z;
    s32 dx, dy;
    s32 ang;
    s32 t;

    color &= 0xF;
    r = g_block_colors[color][0] * 3 / 4 + 0x40;
    g = g_block_colors[color][1] * 3 / 4 + 0x40;
    b = g_block_colors[color][2] * 3 / 4 + 0x40;

    model.count = 6;
    model.code = 0x28;

    f = &model.face[0];
    f->v[0].vx = -7;
    f->v[0].vy = 7;
    f->v[0].vz = 5;
    f->v[1].vx = 7;
    f->v[1].vy = 7;
    f->v[1].vz = 5;
    f->v[2].vx = -7;
    f->v[2].vy = -7;
    f->v[2].vz = 5;
    f->v[3].vx = 7;
    f->v[3].vy = -7;
    f->v[3].vz = 5;
    f->poly[0].r0 = r;
    f->poly[0].g0 = g;
    f->poly[0].b0 = b;

    f = &model.face[1];
    f->v[0].vx = 7;
    f->v[0].vy = 7;
    f->v[0].vz = -5;
    f->v[1].vx = -7;
    f->v[1].vy = 7;
    f->v[1].vz = -5;
    f->v[2].vx = 7;
    f->v[2].vy = -7;
    f->v[2].vz = -5;
    f->v[3].vx = -7;
    f->v[3].vy = -7;
    f->v[3].vz = -5;
    f->poly[0].r0 = r * 75 / 100;
    f->poly[0].g0 = g * 75 / 100;
    f->poly[0].b0 = b * 75 / 100;

    f = &model.face[2];
    f->v[0].vx = 7;
    f->v[0].vy = 7;
    f->v[0].vz = 5;
    f->v[1].vx = -7;
    f->v[1].vy = 7;
    f->v[1].vz = 5;
    f->v[2].vx = 7;
    f->v[2].vy = 7;
    f->v[2].vz = -5;
    f->v[3].vx = -7;
    f->v[3].vy = 7;
    f->v[3].vz = -5;
    f->poly[0].r0 = r * 85 / 100;
    f->poly[0].g0 = g * 85 / 100;
    f->poly[0].b0 = b * 85 / 100;

    f = &model.face[3];
    f->v[0].vx = 7;
    f->v[0].vy = -7;
    f->v[0].vz = -5;
    f->v[1].vx = -7;
    f->v[1].vy = -7;
    f->v[1].vz = -5;
    f->v[2].vx = 7;
    f->v[2].vy = -7;
    f->v[2].vz = 5;
    f->v[3].vx = -7;
    f->v[3].vy = -7;
    f->v[3].vz = 5;
    f->poly[0].r0 = r * 30 / 100;
    f->poly[0].g0 = g * 30 / 100;
    f->poly[0].b0 = b * 30 / 100;

    f = &model.face[4];
    f->v[0].vx = -7;
    f->v[0].vy = 7;
    f->v[0].vz = -5;
    f->v[1].vx = -7;
    f->v[1].vy = 7;
    f->v[1].vz = 5;
    f->v[2].vx = -7;
    f->v[2].vy = -7;
    f->v[2].vz = -5;
    f->v[3].vx = -7;
    f->v[3].vy = -7;
    f->v[3].vz = 5;
    f->poly[0].r0 = r * 40 / 100;
    f->poly[0].g0 = g * 40 / 100;
    f->poly[0].b0 = b * 40 / 100;

    f = &model.face[5];
    f->v[0].vx = 7;
    f->v[0].vy = 7;
    f->v[0].vz = 5;
    f->v[1].vx = 7;
    f->v[1].vy = 7;
    f->v[1].vz = -5;
    f->v[2].vx = 7;
    f->v[2].vy = -7;
    f->v[2].vz = 5;
    f->v[3].vx = 7;
    f->v[3].vy = -7;
    f->v[3].vz = -5;
    f->poly[0].r0 = r * 60 / 100;
    f->poly[0].g0 = g * 60 / 100;
    f->poly[0].b0 = b * 60 / 100;

    f = model.face;
    for (i = 0; i < 6; i++) {
        for (j = 0; j < 2; j++) {
            SetPolyF4(&f->poly[j]);
            SetSemiTrans(&f->poly[j], 0);
        }
        f->poly[1].r0 = f->poly[0].r0;
        f->poly[1].g0 = f->poly[0].g0;
        f->poly[1].b0 = f->poly[0].b0;
        f++;
    }
    f->poly[0].tag = -1;

    x.w.lo = 0;
    x.w.hi = (col - 6) * 14 + 7;
    y.w.lo = 0;
    y.w.hi = row * 14 + 7;
    i = (col - 6) * 160;
    dx = rsin(i) * 12;
    i = rcos(i) * 40;
    t = rand();
    z = 0;
    dy = (22 - row) * 0x3800 + t % 0x1200;
    dx += (22 - row) * dx / 22;
    m = *mat;
    ang = 0;
    while (y.w.hi >= -83) {
        Matrix_Load(&m);
        Matrix_Translate(x.w.hi, y.w.hi, z >> 16);
        Matrix_Rotate((s16)ang, 'x');
        ang -= 500;
        x.l += dx;
        y.l += dy;
        z += i;
        SetRotMatrix(g_matrix);
        dy -= 0x6000;
        SetTransMatrix(g_matrix);
        Model_Draw(&model, &g_db->ot[4], g_db_index);
        Task_Yield();
    }
    Task_Yield();
    Task_Exit();
}

void Field_ClearItemBlocks(PlayerState *p) {
    s32 i;
    s32 j;

    for (i = 1; i < 21; i++) {
        for (j = 1; j < 11; j++) {
            p->field[i][j] &= ~0x100;
        }
    }
    p->next_piece &= ~0x100;
    VsHud_ClearNextItem(p->index);
}

s32 Field_IsEmpty(BoardState *p) {
    s32 i;
    s32 j;

    for (i = 1; i < 21; i++) {
        for (j = 1; j < 11; j++) {
            if (p->field[i][j] != 0) {
                return 0;
            }
        }
    }
    return 1;
}

void Field_InitLines(SPRT_16 *sprt) {
    s32 i;

    for (i = 0; i < 800; i++, sprt++) {
        SetLineF2(sprt);
        sprt->r0 = 0x80;
        sprt->g0 = 0x80;
        sprt->b0 = 0x80;
    }
}

void Field_InitAllPrims(void) {
    s32 i;
    s32 j;
    LINE_F2 *sp;

    for (i = 0; i < 2; i++) {
        g_players[i].index = i;
        Field_InitPrims(&g_players[i], &g_field_cells[i], &g_field_bars[i]);
        sp = g_field_lines[i];
        for (j = 0; j < 800; j++, sp++) {
            SetLineF2(sp);
            sp->r0 = 0x80;
            sp->g0 = 0x80;
            sp->b0 = 0x80;
        }
        Piece_InitPrims(&g_piece_active_model[i]);
        Piece_InitPrims(&g_piece_next_model[i]);
        Piece_InitPrims(&g_piece_ghost_model[i]);
    }
}
