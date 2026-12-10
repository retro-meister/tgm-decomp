#include "game.h"

void Coin_UseCredit(s32 player, s32 pool);
void Coin_SaveCounters(void);
void SetDispMask(s32 arg0);
typedef struct {
    SPRT logo[2];
    SPRT logo2[2];
    DR_TPAGE tpage[2];
    DR_TPAGE tpage2[2];
} LogoWork;
u8 g_attract_credit_seen;
extern s32 g_play_count;
s32 Player_NoSecretModes(PlayerState *p);
void Coin_DrawCounters(void);
void Transition_Reset(void);
s32 Transition_Start(u8, u8, s16);
s32 File_Load(void *dst, char *name);
void Tim_Load(u32 *, s32);
void Game_StartThread(void);
void Thread_Exec(void (*fn)(void));
s32 rand(void);
void SetSemiTrans(void *p, s32 abe);
void SetSprt(SPRT *p);
s32 Logo_Load(void);
void Logo_LoadQSound(void);
void Logo_Draw(s32 i);
void Background_Draw(void);
void Background_InitSprites(void);
extern char **g_demo_captions_ja[];
extern char **g_demo_captions_en[];
typedef union {
    s32 all;
    u8 n[3];
} PadCount;
typedef struct {
    TILE frame[2];
    TILE back[2];
    POLY_FT4 bgL[2];
    POLY_FT4 bgR[2];
    SPRT dir[2];
    SPRT btnA[2];
    SPRT btnB[2];
    SPRT btnC[2];
    SPRT pad[2];
    DR_TPAGE tpage[2];
    PadCount dirCnt;
    PadCount btnCnt;
} PadView;
typedef struct {
    TILE frame[2];
    TILE back[2];
    POLY_FT4 bgL[2];
    POLY_FT4 bgR[2];
    SPRT dir[2];
    SPRT btnA[2];
    SPRT btnB[2];
    SPRT btnC[2];
    SPRT pad[2];
    DR_TPAGE tpage[2];
    PadCount dirCnt;
    PadCount btnCnt;
    u16 *demo;
    u8 pad_1C4[4];
    TILE boxB[2];
    TILE boxA[2];
} DemoWork;
typedef struct {
    u8 data[32];
} DemoHeader;
u16 g_pad_changed[2];
void Players_Init(void);
void Player_Update(PlayerState *p);
void Player_Reset(PlayerState *p);
void Field_DrawAll(void);
void Field_InitAllPrims(void);
void Player_ClearSecretModes(PlayerState *p);
void Camera_Init(void);
void Matrix_InitScratch(void);
void Game_LoadTextures(void);
void Object_InitPool(void);
void Object_UpdateAll(void);
s32 KanjiFntOpen(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
void SetTile(TILE *p);
#define DEMO_FRAME()                                                    \
    if (!(g_mode_flags_latched & 1) && g_players[0].phase < 110) {              \
        pad = *w->demo & 0xFF9D;                                        \
        g_pad_history[0].u.p[0] = pad;                                            \
        g_pad_pressed[0] = pad & ~g_pad_history[1].u.p[0];                           \
        g_pad_changed[0] = g_pad_history[1].u.p[0] ^ pad;                            \
        w->demo++;                                                      \
        g_cur_thread->work[4]++;                                           \
    } else {                                                            \
        g_pad_history[0].u.p[0] = g_pad_history[1].u.p[0];                                  \
    }                                                                   \
    p1 = &g_players[0];                                                \
    g_mode_flags_latched = g_mode_flags;                                            \
    Player_Update(p1);                                                  \
    Object_UpdateAll();                                                    \
    Field_DrawAll();                                                    \
    Demo_DrawInput();                                                    \
    Ot_AddPrim(&g_db->ot[0x84], &w->back[g_db_index]);            \
    Ot_AddPrim(&g_db->ot[0x84], &w->frame[g_db_index]);           \
    Ot_AddPrim(&g_db->ot[0x84], &w->bgL[g_db_index]);             \
    Ot_AddPrim(&g_db->ot[0x84], &w->bgR[g_db_index])
#define DEMO_TIMER()                                                    \
    if (--g_cur_thread->work[5] == 0) {                                    \
        g_mode_flags &= ~1;                                               \
        g_players[0].flags &= ~8;                                      \
    }
#define DEMO_NEXT(t)                                                    \
    g_cur_thread->work[5] = (t);                                           \
    g_cur_thread->state[3]++;                                             \
    g_mode_flags |= 1;                                                    \
    g_players[0].flags |= 8
#define setWH(p, _w, _h) \
    (p)->w = (_w), (p)->h = (_h)
#define setUV0(p, _u0, _v0) \
    (p)->u0 = (_u0), (p)->v0 = (_v0)
#define setUVWH(p, _u0, _v0, _w, _h) \
    (p)->u0 = (_u0), (p)->v0 = (_v0), \
    (p)->u1 = (_u0) + (_w), (p)->v1 = (_v0), \
    (p)->u2 = (_u0), (p)->v2 = (_v0) + (_h), \
    (p)->u3 = (_u0) + (_w), (p)->v3 = (_v0) + (_h)
typedef struct {
    TILE tile1[2];
    TILE tile0[2];
    POLY_FT4 bg0[2];
    POLY_FT4 bg1[2];
    SPRT dir[2];
    SPRT btnA[2];
    SPRT btnB[2];
    SPRT btnC[2];
    SPRT frame[2];
    DR_TPAGE tpage[2];
    PadCount dirCnt;
    PadCount btnCnt;
    POLY_FT4 bar[2];
    u16 *replayPtr;
    u8 pad_214[4];
    TILE tile3[2];
    TILE tile2[2];
} TutorialWork;
u16 Tex_GetTPage(s32 id);
u16 Tex_GetClut(s32 id);
typedef struct {
    u8 data[0x208];
} DemoData;
void Ranking_Init(s32);
void Ranking_ResetAnim(void);
void Ranking_DrawFrame(void);
s32 Ranking_Update(void);
void Ranking_Draw(void);
typedef struct {
    char s[24];
} RomName;
typedef struct {
    RomName name;
    char nul;
} NameBuf;

s32 Attract_Sequence(void);
void Attract_ShowLogos(void);
void Attract_ShowFbiWarning(void);
void Attract_LoadFbiWarning(void);
void Attract_ShowTitle(void);
s32 Demo_Tutorial1(void);
s32 Demo_Tutorial2(void);
void Demo_S3Player(void);
void Demo_GmPlayer(void);
s32 Attract_ShowRanking(void);
void Attract_PrintCountryText(void);

u16 g_code_20g[] = { 0x4000, 0x4000, 0x4000, 0x4000, 0x4000, 0x4000, 0x4000, 0x4000, 8, 0x0010, 0x0080, 0xFFFF };

u16 g_code_big[] = { 0x8000, 0x8000, 0x8000, 0x8000, 0x4000, 8, 0x0010, 0x0080, 0xFFFF, 0 };

u16 g_code_uki[] = {
    0x0080, 0x0010, 0x0080, 0x0010, 0x0080, 0x0010, 0x0080, 0x0010, 0x0080, 0x0010, 0x0080, 0x0010,
    0x0080, 0x0010, 0x0080, 0x0010, 0x0010, 0xFFFF,
};

u16 g_code_reverse[] = { 0x4000, 0x1000, 0x1000, 0x4000, 8, 0x0010, 0x0080, 0xFFFF };

u16 g_code_mono[] = { 0x2000, 0x2000, 0x2000, 0x1000, 8, 0x0010, 0x0080, 0xFFFF };

u16 g_code_tls[] = { 0x0080, 0x0010, 8, 8, 0x0010, 0x0080, 0x0080, 8, 0x0010, 0xFFFF };

s32 g_logo_index = 0;

u8 g_demo_lever_uv[3][6][2] = {
    { { 0xBE, 0 }, { 0x98, 0 }, { 0x72, 0 }, { 0x4C, 0 }, { 0x26, 0 }, { 0, 0 } },
    { { 0xBE, 0x20 }, { 0x98, 0x20 }, { 0x72, 0x20 }, { 0x4C, 0x20 }, { 0x26, 0x20 }, { 0, 0x20 } },
    { { 0xBE, 0x40 }, { 0x98, 0x40 }, { 0x72, 0x40 }, { 0x4C, 0x40 }, { 0x26, 0x40 }, { 0, 0x40 } },
};

s32 g_demo_unused_words[] = { 1620598974, 1615618162, 1610637350 };

u8 g_demo_button_uv[7][2] = {
    { 0x78, 0x80 },
    { 0x64, 0x80 },
    { 0x50, 0x80 },
    { 0x3C, 0x80 },
    { 0x28, 0x80 },
    { 0x14, 0x80 },
    { 0, 0x80 },
};

DemoHeader g_demo_map00_pieces = {
    {
        5, 3, 5, 6, 8, 3, 2, 6, 7, 5, 4, 3, 8, 7, 2, 3, 2, 6, 7, 5, 4, 3, 8, 7, 2, 8, 5, 3, 7, 6, 2,
        8,
    },
};

DemoHeader g_demo_map01_pieces = {
    {
        8, 5, 7, 5, 4, 3, 8, 7, 5, 3, 5, 6, 8, 3, 2, 6, 2, 8, 5, 3, 7, 6, 2, 8, 7, 5, 4, 3, 8, 7, 2,
        3,
    },
};

DemoHeader g_demo_plyd02_pieces = {
    {
        7, 2, 3, 5, 4, 3, 8, 7, 5, 3, 5, 6, 8, 3, 2, 6, 2, 8, 5, 3, 7, 6, 2, 8, 7, 5, 4, 3, 8, 7, 2,
        3,
    },
};

DemoHeader g_demo_map02_pieces = {
    {
        4, 5, 8, 6, 4, 3, 8, 7, 5, 3, 5, 6, 8, 3, 2, 6, 2, 8, 5, 3, 7, 6, 2, 8, 7, 5, 4, 3, 8, 7, 2,
        3,
    },
};

DemoData g_demo_replay_pieces = {
    {
        2, 8, 5, 5, 4, 3, 8, 7, 4, 7, 6, 6, 8, 6, 8, 6, 3, 2, 7, 3, 7, 6, 2, 8, 2, 4, 3, 3, 8, 7, 2,
        3, 3, 2, 7, 3, 7, 6, 2, 8, 4, 7, 6, 2, 8, 6, 8, 5, 6, 8, 5, 2, 4, 3, 8, 7, 7, 2, 3, 5, 4, 3,
        8, 7, 5, 3, 5, 6, 8, 3, 2, 6, 2, 8, 5, 3, 7, 6, 2, 8, 7, 5, 4, 3, 8, 7, 2, 3, 4, 5, 8, 6, 4,
        3, 8, 7, 5, 3, 5, 6, 8, 3, 2, 6, 2, 8, 5, 3, 7, 6, 2, 8, 7, 5, 4, 3, 8, 7, 2, 3, 2, 8, 5, 3,
        7, 6, 2, 8, 5, 3, 5, 6, 8, 3, 2, 6, 4, 5, 8, 6, 4, 3, 8, 7, 7, 5, 4, 3, 8, 7, 2, 3, 2, 8, 5,
        3, 7, 6, 2, 8, 5, 3, 5, 6, 8, 3, 2, 6, 7, 2, 3, 5, 4, 3, 8, 7, 6, 8, 5, 2, 4, 3, 8, 7, 4, 7,
        6, 2, 8, 5, 8, 6, 3, 2, 7, 3, 7, 6, 2, 8, 2, 4, 3, 5, 8, 7, 2, 3, 3, 2, 7, 3, 7, 6, 2, 8, 4,
        7, 6, 6, 8, 6, 8, 6, 6, 8, 5, 5, 4, 3, 8, 7, 4, 7, 6, 6, 8, 6, 8, 6, 6, 8, 5, 2, 4, 3, 8, 7,
        7, 2, 3, 5, 4, 3, 8, 7, 5, 3, 5, 6, 8, 3, 2, 6, 2, 8, 5, 3, 7, 6, 2, 8, 7, 5, 4, 3, 8, 7, 2,
        3, 4, 5, 8, 6, 4, 3, 8, 7, 5, 3, 5, 6, 8, 3, 2, 6, 2, 8, 5, 3, 7, 6, 2, 8, 7, 5, 4, 3, 8, 7,
        2, 3, 2, 8, 5, 3, 7, 6, 2, 8, 7, 5, 4, 3, 8, 7, 2, 3, 2, 8, 5, 3, 7, 6, 2, 8, 5, 3, 5, 6, 8,
        3, 2, 6, 4, 5, 8, 6, 4, 3, 8, 7, 7, 5, 4, 3, 8, 7, 2, 3, 2, 8, 5, 3, 7, 6, 2, 8, 5, 3, 5, 6,
        8, 3, 2, 6, 7, 2, 3, 5, 4, 3, 8, 7, 6, 8, 5, 2, 4, 3, 8, 7, 4, 7, 6, 6, 8, 6, 8, 6, 3, 2, 7,
        3, 7, 6, 2, 8, 2, 4, 3, 3, 8, 7, 2, 3, 3, 2, 7, 3, 7, 6, 2, 8, 4, 7, 6, 6, 8, 6, 8, 6, 6, 8,
        5, 5, 4, 3, 8, 7, 7, 5, 4, 3, 8, 7, 2, 3, 4, 5, 8, 6, 4, 3, 8, 7, 5, 3, 5, 6, 8, 3, 2, 6, 2,
        8, 5, 3, 7, 6, 2, 8, 7, 5, 4, 3, 8, 7, 2, 3, 2, 8, 5, 3, 7, 6, 2, 8, 7, 5, 4, 3, 8, 7, 2, 3,
        2, 8, 5, 3, 7, 6, 2, 8, 5, 3, 5, 6, 8, 3, 2, 6, 4, 5, 8, 6, 4, 3, 8, 7,
    },
};

s32 Attract_CheckStart(s32 player) {
    if ((g_system_settings & 0x1F) == 0x11) {
        if (g_cur_thread->state[0] >= 1 && g_cur_thread->state[0] <= 4) {
            if ((g_pad_pressed[player] & 0x800) && !(g_mode_flags_latched & 0x20)) {
                g_coin.freeplay_counter++;
                Coin_SaveCounters();
                return 1;
            }
        } else if ((g_pad_pressed[player] & 0x800) && !(g_mode_flags_latched & 0x20)) {
            SetDispMask(0);
            g_cur_thread->state[0] = 1;
        }
    } else if (g_coin.credits[player] != 0 && (g_pad_pressed[player] & 0x800) && !(g_mode_flags_latched & 0x20)) {
        Coin_UseCredit(player, g_sys.credit_pool[player]);
        Coin_SaveCounters();
        return 1;
    }
    return 0;
}

void Attract_ThreadMain(void) {
    LogoWork *w = (LogoWork *)RAM_PTR(0x801C9000);
    s32 i;
    s32 x;

    g_sys.attract = 1;
    SetDispMask(0);
    for (x = 7; x >= 0; x--) {
        g_cur_thread->state[x] = 0;
    }
    g_attract_credit_seen = 0;
    g_sys.demo_index = 0;
    g_mode_flags_latched = g_mode_flags |= 0x800;
    if (g_sys.ranking_after_game != 0) {
        g_cur_thread->state[1] = 5;
        g_sys.ranking_after_game = 0;
    }
    while (1) {
        g_random_seed = (u16)(g_random_seed + 1) + rand();
        if (g_coin.credits[g_sys.credit_pool[0]] != 0 || g_coin.credits[g_sys.credit_pool[1]] != 0 ||
            g_coin.coins[g_sys.credit_pool[0]] != 0 || g_coin.coins[g_sys.credit_pool[1]] != 0) {
            if (g_attract_credit_seen == 0) {
                g_attract_credit_seen = 1;
                SetDispMask(0);
                g_cur_thread->state[0] = 1;
            }
        }
        if (g_cur_thread->state[0] < 0x63) {
            if (Attract_CheckStart(0) != 0) {
                g_mode_flags = (g_mode_flags | 0x200) & ~0x1000;
                if (Player_NoSecretModes(&g_players[0]) != 0) {
                    g_play_count++;
                }
                SetDispMask(0);
                g_cur_thread->state[0] = 0x63;
                Transition_Reset();
            } else if (Attract_CheckStart(1) != 0) {
                g_mode_flags |= 0x1400;
                if (Player_NoSecretModes(&g_players[1]) != 0) {
                    g_play_count++;
                }
                SetDispMask(0);
                g_cur_thread->state[0] = 0x63;
                Transition_Reset();
            }
            g_scene.win_streak = 0;
        }
        switch (g_cur_thread->state[0]) {
        case 0:
            Attract_Sequence();
            break;
        case 1:
            g_cur_thread->state[0] = 2;
            File_Load((void *)RAM_PTR(0x801C9000), "TIM/T_ROGO5.TIM");
            Tim_Load((u32 *)RAM_PTR(0x801C9000), 0);
            Music_Queue(0);
            SetDispMask(0);
            break;
        case 2:
            g_cur_thread->state[0] = 3;
            g_mode_flags &= ~0x200;
            g_mode_flags &= ~0x400;
            for (x = 0; x < 6; x++) {
                g_code_progress[x][0] = g_code_progress[x][1] = 0;
            }
            g_mode_flags &= ~0x10000;
            g_mode_flags &= ~0x40000;
            g_mode_flags &= ~0x80000;
            g_mode_flags &= ~0x100000;
            g_mode_flags &= ~0x200000;
            g_mode_flags &= ~0x800000;
            break;
        case 3:
            g_cur_thread->state[0]++;
            SetSprt(&w->logo[0]);
            SetSemiTrans(&w->logo[0], 0);
            w->logo[0].clut = 0x7C14;
            w->logo[0].r0 = 0x80;
            w->logo[0].g0 = 0x80;
            w->logo[0].b0 = 0x80;
            w->logo[0].x0 = 0;
            w->logo[0].y0 = 0;
            w->logo[0].u0 = 0;
            w->logo[0].v0 = 0;
            w->logo[0].w = 0x100;
            w->logo[0].h = 0xF0;
            w->logo[1] = w->logo[0];
            SetSprt(&w->logo2[0]);
            SetSemiTrans(&w->logo2[0], 0);
            w->logo2[0].clut = 0x7C14;
            w->logo2[0].r0 = 0x80;
            w->logo2[0].g0 = 0x80;
            w->logo2[0].b0 = 0x80;
            w->logo2[0].x0 = 0x100;
            w->logo2[0].y0 = 0;
            w->logo2[0].u0 = 0;
            w->logo2[0].v0 = 0;
            w->logo2[0].w = 0x40;
            w->logo2[0].h = 0xF0;
            w->logo2[1] = w->logo2[0];
            SetDrawTPage(&w->tpage[0], 1, 0, 0xB5);
            w->tpage[1] = w->tpage[0];
            SetDrawTPage(&w->tpage2[0], 1, 0, 0xB7);
            w->tpage2[1] = w->tpage2[0];
            g_sys.hud_hidden = 0;
            Transition_Reset();
            Transition_Start(1, 0, 30);
            SetDispMask(1);
            break;
        case 4:
            Ot_AddPrim(&g_db->ot[4], &w->logo[g_db_index]);
            Ot_AddPrim(&g_db->ot[5], &w->logo2[g_db_index]);
            Ot_AddPrim(&g_db->ot[4], &w->tpage[g_db_index]);
            Ot_AddPrim(&g_db->ot[5], &w->tpage2[g_db_index]);
            Attract_PrintCountryText();
            g_mode_flags_latched = g_mode_flags;
            for (i = 0; i < 2; i++) {
                x = g_pad_pressed[i] & 0xF0FA;
                if (x != 0) {
                    if (x == g_code_20g[g_code_progress[0][i]]) {
                        g_code_progress[0][i]++;
                    } else {
                        g_code_progress[0][i] = 0;
                    }
                }
                if (g_code_20g[g_code_progress[0][i]] == 0xFFFF) {
                    g_mode_flags |= 0x10000;
                }
            }
            for (i = 0; i < 2; i++) {
                x = g_pad_pressed[i] & 0xF0FA;
                if (x != 0) {
                    if (x == g_code_big[g_code_progress[1][i]]) {
                        g_code_progress[1][i]++;
                    } else {
                        g_code_progress[1][i] = 0;
                    }
                }
                if (g_code_big[g_code_progress[1][i]] == 0xFFFF) {
                    g_mode_flags |= 0x40000;
                }
            }
            if (g_sys.region != 2) {
                for (i = 0; i < 2; i++) {
                    x = g_pad_pressed[i] & 0xF0FA;
                    if (x != 0) {
                        if (x == g_code_uki[g_code_progress[2][i]]) {
                            g_code_progress[2][i]++;
                        } else {
                            g_code_progress[2][i] = 0;
                        }
                    }
                    if (g_code_uki[g_code_progress[2][i]] == 0xFFFF) {
                        g_mode_flags |= 0x80000;
                    }
                }
            }
            for (i = 0; i < 2; i++) {
                x = g_pad_pressed[i] & 0xF0FA;
                if (x != 0) {
                    if (x == g_code_reverse[g_code_progress[3][i]]) {
                        g_code_progress[3][i]++;
                    } else {
                        g_code_progress[3][i] = 0;
                    }
                }
                if (g_code_reverse[g_code_progress[3][i]] == 0xFFFF) {
                    g_mode_flags |= 0x100000;
                }
            }
            for (i = 0; i < 2; i++) {
                x = g_pad_pressed[i] & 0xF0FA;
                if (x != 0) {
                    if (x == g_code_mono[g_code_progress[4][i]]) {
                        g_code_progress[4][i]++;
                    } else {
                        g_code_progress[4][i] = 0;
                    }
                }
                if (g_code_mono[g_code_progress[4][i]] == 0xFFFF) {
                    g_mode_flags |= 0x200000;
                }
            }
            for (i = 0; i < 2; i++) {
                x = g_pad_pressed[i] & 0xF0FA;
                if (x != 0) {
                    if (x == g_code_tls[g_code_progress[5][i]]) {
                        g_code_progress[5][i]++;
                    } else {
                        g_code_progress[5][i] = 0;
                    }
                }
                if (g_code_tls[g_code_progress[5][i]] == 0xFFFF) {
                    g_mode_flags |= 0x800000;
                }
            }
            if (g_mode_flags_latched & 0x800000) {
                Text_Print(0xF0, 0xBC, "TLS  MODE", 2);
            }
            if (g_mode_flags_latched & 0x10000) {
                Text_Print(0xF0, 0xC4, "20G  MODE", 2);
            }
            if (g_mode_flags_latched & 0x40000) {
                Text_Print(0xF0, 0xCC, "BIG  MODE", 2);
            }
            if (g_mode_flags_latched & 0x80000) {
                Text_Print(0xF0, 0xD4, "UKI  MODE", 2);
            }
            if (g_mode_flags_latched & 0x100000) {
                Text_Print(0xF0, 0xDC, "REV  MODE", 2);
            }
            if (g_mode_flags_latched & 0x200000) {
                Text_Print(0xF0, 0xE4, "MONO MODE", 2);
            }
            break;
        case 0x63:
            g_sys.hud_hidden = 1;
            g_cur_thread->state[0] = 0;
            Thread_Exec(Game_StartThread);
            break;
        }
        Thread_Wait(1);
        switch (g_sys.region) {
        case 4:
        case 5:
            if (g_pad_history[0].u.p[0] & 0x80) {
                Coin_DrawCounters();
            }
            break;
        }
    }
}

s32 Attract_Sequence(void) {
    switch (g_cur_thread->state[1]) {
    case 0:
        g_sys.hud_hidden = 1;
        switch (g_cur_thread->state[2]) {
        case 0:
            g_cur_thread->state[2]++;
            Transition_Reset();
            Background_Load(-1);
            g_sys.demo_index = (g_sys.demo_index + 1) % 4;
            break;
        case 1:
            g_cur_thread->state[2] = 0;
            g_cur_thread->work[1] = 0xF0;
            g_cur_thread->state[1]++;
            SetDispMask(1);
            break;
        }
        break;
    case 1:
        g_sys.hud_hidden = 1;
        Attract_ShowLogos();
        break;
    case 2:
        if (g_sys.region == 1) {
            g_sys.hud_hidden = 1;
            Attract_ShowFbiWarning();
        } else {
            g_cur_thread->state[1]++;
        }
        break;
    case 3:
        Attract_ShowTitle();
        break;
    case 4:
        g_sys.hud_hidden = 1;
        switch (g_sys.demo_index) {
        case 0:
            Demo_GmPlayer();
            break;
        case 1:
            Demo_Tutorial1();
            break;
        case 2:
            Demo_S3Player();
            break;
        case 3:
            Demo_Tutorial2();
            break;
        }
        break;
    case 5:
        g_sys.hud_hidden = 1;
        Attract_ShowRanking();
        break;
    case 6:
        g_cur_thread->state[1] = 0;
        break;
    }
}

void Attract_ShowLogos(void) {
    switch (g_cur_thread->state[2]) {
    case 0:
        g_logo_index = 0;
        Logo_Load();
        Logo_LoadQSound();
        g_cur_thread->state[2]++;
        break;
    case 1:
        g_cur_thread->state[2]++;
        if (g_logo_index == 2) {
            g_cur_thread->work[2] = 300;
        } else {
            g_cur_thread->work[2] = 240;
        }
        g_cur_thread->work[3] = 0;
        Transition_Reset();
        Transition_Start(1, 0, 60);
        SetDispMask(1);
        break;
    case 2:
        if (g_logo_index == 2 && g_cur_thread->work[2] == 270) {
            Music_Queue((s16)0x409);
        }
        if (--g_cur_thread->work[2] == 0) {
            g_cur_thread->work[2] = 60;
            g_cur_thread->state[2]++;
            Transition_Reset();
            Transition_Start(0, 0, 60);
        }
        if (g_logo_index < 2) {
            Logo_Draw(g_logo_index);
        } else {
            Logo_DrawQSound(g_logo_index);
        }
        break;
    case 3:
        if (--g_cur_thread->work[2] != 0) {
            if (g_logo_index < 2) {
                Logo_Draw(g_logo_index);
            } else {
                Logo_DrawQSound(g_logo_index);
            }
        } else {
            g_logo_index++;
            if (g_logo_index < 3) {
                g_cur_thread->state[2] = 1;
            } else {
                g_cur_thread->state[2] = 0;
                g_cur_thread->work[3] = 0;
                g_cur_thread->work[2] = 0;
                g_cur_thread->state[1]++;
                Transition_Reset();
            }
            SetDispMask(0);
        }
        break;
    }
}

void Attract_ShowFbiWarning(void) {
    switch (g_cur_thread->state[2]) {
    case 0:
        Attract_LoadFbiWarning();
        g_cur_thread->work[2] = 180;
        g_cur_thread->work[3] = 0;
        g_cur_thread->state[2]++;
        Transition_Reset();
        Transition_Start(1, 0, 60);
        SetDispMask(1);
    case 1:
        if (--g_cur_thread->work[2] == 0) {
            g_cur_thread->work[2] = 60;
            g_cur_thread->state[2]++;
            Transition_Reset();
        }
        Background_Draw();
        break;
    case 2:
        if (--g_cur_thread->work[2] == 0) {
            g_cur_thread->work[2] = 60;
            g_cur_thread->state[2]++;
            Transition_Reset();
            Transition_Start(0, 0, 60);
        }
        Background_Draw();
        break;
    case 3:
        if (--g_cur_thread->work[2] != 0) {
            Background_Draw();
        } else {
            g_cur_thread->state[2] = 0;
            g_cur_thread->work[3] = 0;
            g_cur_thread->work[2] = 0;
            g_cur_thread->state[1]++;
            Transition_Reset();
            SetDispMask(0);
        }
        break;
    }
}

void Attract_LoadFbiWarning(void) {
    s32 i;

    for (i = 0; i < 10; i++) {
        if (File_Load((void *)RAM_PTR(0x801C9000), "TIM/FBI.TIM") >= 0) {
            break;
        }
    }
    Background_Upload((void *)RAM_PTR(0x801C9000));
    Background_InitSprites();
}

void Attract_AdvertiseDemo(void) {
    switch (g_cur_thread->state[2]) {
    case 0:
        g_cur_thread->state[2] = 1;
        g_cur_thread->work[2] = 360;
        g_cur_thread->work[3] = 0;
        SetDispMask(1);
    case 1:
        if (--g_cur_thread->work[2] != 0) {
            if ((++g_cur_thread->work[3] & 0x3F) < 0x30) {
                Text_Print(0x50, 0x50, "ADVERTISE DEMO", 0);
            }
        } else {
            g_cur_thread->work[2] = 60;
            g_cur_thread->state[2]++;
            Transition_Reset();
            Transition_Start(0, 0, 60);
        }
        break;
    case 2:
        if (--g_cur_thread->work[2] == 0) {
            g_cur_thread->state[2] = 0;
            g_cur_thread->work[3] = 0;
            g_cur_thread->work[2] = 0;
            g_cur_thread->state[1]++;
            Transition_Reset();
            SetDispMask(0);
        }
        break;
    }
}

void Attract_ShowTitle(void) {
    LogoWork *w = (LogoWork *)RAM_PTR(0x801C9000);

    switch (g_cur_thread->state[2]) {
    case 0:
        g_cur_thread->work[2] = 360;
        g_cur_thread->work[3] = 0;
        g_cur_thread->state[2]++;
        SetDispMask(1);
        Transition_Reset();
        Transition_Start(1, 0, 30);
        g_sys.hud_hidden = 0;
        File_Load((void *)RAM_PTR(0x801C9000), "TIM/T_ROGO5.TIM");
        Tim_Load((u32 *)RAM_PTR(0x801C9000), 0);
        File_Load((void *)RAM_PTR(0x801C9000), "TIM/T_ROGO6.TIM");
        Tim_Load((u32 *)RAM_PTR(0x801C9000), 0);
        SetSprt(&w->logo[0]);
        SetSemiTrans(&w->logo[0], 0);
        w->logo[0].clut = 0x7C14;
        w->logo[0].r0 = 0x80;
        w->logo[0].g0 = 0x80;
        w->logo[0].b0 = 0x80;
        w->logo[0].x0 = 0;
        w->logo[0].y0 = 0;
        w->logo[0].u0 = 0;
        w->logo[0].v0 = 0;
        w->logo[0].w = 0x100;
        w->logo[0].h = 0xF0;
        w->logo[1] = w->logo[0];
        SetSprt(&w->logo2[0]);
        SetSemiTrans(&w->logo2[0], 0);
        w->logo2[0].clut = 0x7C14;
        w->logo2[0].r0 = 0x80;
        w->logo2[0].g0 = 0x80;
        w->logo2[0].b0 = 0x80;
        w->logo2[0].x0 = 0x100;
        w->logo2[0].y0 = 0;
        w->logo2[0].u0 = 0;
        w->logo2[0].v0 = 0;
        w->logo2[0].w = 0x40;
        w->logo2[0].h = 0xF0;
        w->logo2[1] = w->logo2[0];
        SetDrawTPage(&w->tpage[0], 1, 0, 0xB5);
        w->tpage[1] = w->tpage[0];
        SetDrawTPage(&w->tpage2[0], 1, 0, 0xB7);
        w->tpage2[1] = w->tpage2[0];
    case 1:
        if (--g_cur_thread->work[2] == 0) {
            Transition_Reset();
            Transition_Start(0, 0, 30);
            g_cur_thread->work[2] = 30;
            g_cur_thread->state[2]++;
            g_sys.hud_hidden = 1;
        }
        Attract_PrintCountryText();
        Ot_AddPrim(&g_db->ot[4], &w->logo[g_db_index]);
        Ot_AddPrim(&g_db->ot[5], &w->logo2[g_db_index]);
        Ot_AddPrim(&g_db->ot[4], &w->tpage[g_db_index]);
        Ot_AddPrim(&g_db->ot[5], &w->tpage2[g_db_index]);
        break;
    case 2:
        if (--g_cur_thread->work[2] == 0) {
            g_cur_thread->state[2]++;
            SetDispMask(0);
            break;
        }
        Attract_PrintCountryText();
        Ot_AddPrim(&g_db->ot[4], &w->logo[g_db_index]);
        Ot_AddPrim(&g_db->ot[5], &w->logo2[g_db_index]);
        Ot_AddPrim(&g_db->ot[4], &w->tpage[g_db_index]);
        Ot_AddPrim(&g_db->ot[5], &w->tpage2[g_db_index]);
        break;
    case 3:
        g_cur_thread->work[2] = 360;
        g_cur_thread->state[2]++;
        Transition_Reset();
        Transition_Start(1, 0, 30);
        SetDispMask(1);
        SetDrawTPage(&w->tpage[0], 1, 0, 0xBD);
        w->tpage[1] = w->tpage[0];
        SetDrawTPage(&w->tpage2[0], 1, 0, 0xBF);
        w->tpage2[1] = w->tpage2[0];
        w->logo[0].clut = 0x7C34;
        w->logo[1].clut = 0x7C34;
        w->logo2[0].clut = 0x7C34;
        w->logo2[1].clut = 0x7C34;
        break;
    case 4:
        if (--g_cur_thread->work[2] == 0) {
            Transition_Reset();
            Transition_Start(0, 0, 30);
            g_cur_thread->work[2] = 30;
            g_cur_thread->state[2]++;
        }
        Ot_AddPrim(&g_db->ot[4], &w->logo[g_db_index]);
        Ot_AddPrim(&g_db->ot[5], &w->logo2[g_db_index]);
        Ot_AddPrim(&g_db->ot[4], &w->tpage[g_db_index]);
        Ot_AddPrim(&g_db->ot[5], &w->tpage2[g_db_index]);
        break;
    case 5:
        if (--g_cur_thread->work[2] == 0) {
            g_cur_thread->state[2]++;
        }
        Ot_AddPrim(&g_db->ot[4], &w->logo[g_db_index]);
        Ot_AddPrim(&g_db->ot[5], &w->logo2[g_db_index]);
        Ot_AddPrim(&g_db->ot[4], &w->tpage[g_db_index]);
        Ot_AddPrim(&g_db->ot[5], &w->tpage2[g_db_index]);
        break;
    case 6:
        g_cur_thread->state[2] = 0;
        g_cur_thread->work[3] = 0;
        g_cur_thread->work[2] = 0;
        g_cur_thread->state[1]++;
        SetDispMask(0);
        break;
    }
}

void Demo_PrintCaption(s32 index) {
    char **lines;
    s32 i;

    if (g_sys.region == 0) {
        lines = g_demo_captions_ja[index];
    } else {
        lines = g_demo_captions_en[index];
    }
    for (i = 0; lines[i] != NULL; i++) {
        if (g_sys.region == 0) {
            KanjiFntPrint(lines[i]);
        } else {
            Text_Print(0x82, 0x78 + i * 10, lines[i], 8);
        }
    }
    if (g_sys.region == 0) {
        KanjiFntFlush(-1);
    }
}

void Demo_DrawInput(void) {
    PadView *p = (PadView *)RAM_PTR(0x801C9000);

    if (g_pad_history[0].u.p[0] & 0x4000) {
        p->dirCnt.n[2] = 0;
        p->dirCnt.n[1] = 0;
        (p->dir + g_db_index)->u0 = g_demo_lever_uv[0][p->dirCnt.n[0]][0];
        (p->dir + g_db_index)->v0 = g_demo_lever_uv[0][p->dirCnt.n[0]][1];
        if (p->dirCnt.n[0] < 5) {
            p->dirCnt.n[0]++;
        }
    } else if (g_pad_history[0].u.p[0] & 0x2000) {
        p->dirCnt.n[2] = 0;
        p->dirCnt.n[0] = 0;
        (p->dir + g_db_index)->u0 = g_demo_lever_uv[1][p->dirCnt.n[1]][0];
        (p->dir + g_db_index)->v0 = g_demo_lever_uv[1][p->dirCnt.n[1]][1];
        if (p->dirCnt.n[1] < 5) {
            p->dirCnt.n[1]++;
        }
    } else if (g_pad_history[0].u.p[0] & 0x8000) {
        p->dirCnt.n[1] = 0;
        p->dirCnt.n[0] = 0;
        (p->dir + g_db_index)->u0 = g_demo_lever_uv[2][p->dirCnt.n[2]][0];
        (p->dir + g_db_index)->v0 = g_demo_lever_uv[2][p->dirCnt.n[2]][1];
        if (p->dirCnt.n[2] < 5) {
            p->dirCnt.n[2]++;
        }
    } else {
        p->dirCnt.n[2] = 0;
        p->dirCnt.n[1] = 0;
        p->dirCnt.n[0] = 0;
        (p->dir + g_db_index)->u0 = 0xBE;
        (p->dir + g_db_index)->v0 = 0x80;
    }

    if (g_pad_history[0].u.p[0] & 0x80) {
        (p->btnA + g_db_index)->u0 = g_demo_button_uv[p->btnCnt.n[0]][0];
        (p->btnA + g_db_index)->v0 = g_demo_button_uv[p->btnCnt.n[0]][1];
        (p->btnA + g_db_index)->r0 = 0xFF;
        (p->btnA + g_db_index)->g0 = 0xFF;
        (p->btnA + g_db_index)->b0 = 0xFF;
        if (p->btnCnt.n[0] < 6) {
            p->btnCnt.n[0]++;
        }
    } else {
        p->btnCnt.n[0] = 0;
        (p->btnA + g_db_index)->u0 = 0x8C;
        (p->btnA + g_db_index)->v0 = 0x80;
        (p->btnA + g_db_index)->r0 = 0x80;
        (p->btnA + g_db_index)->g0 = 0x80;
        (p->btnA + g_db_index)->b0 = 0x80;
    }

    if (g_pad_history[0].u.p[0] & 0x10) {
        (p->btnB + g_db_index)->u0 = g_demo_button_uv[p->btnCnt.n[1]][0];
        (p->btnB + g_db_index)->v0 = g_demo_button_uv[p->btnCnt.n[1]][1];
        (p->btnB + g_db_index)->r0 = 0xFF;
        (p->btnB + g_db_index)->g0 = 0xFF;
        (p->btnB + g_db_index)->b0 = 0xFF;
        if (p->btnCnt.n[1] < 6) {
            p->btnCnt.n[1]++;
        }
    } else {
        p->btnCnt.n[1] = 0;
        (p->btnB + g_db_index)->u0 = 0x8C;
        (p->btnB + g_db_index)->v0 = 0x80;
        (p->btnB + g_db_index)->r0 = 0x80;
        (p->btnB + g_db_index)->g0 = 0x80;
        (p->btnB + g_db_index)->b0 = 0x80;
    }

    if (g_pad_history[0].u.p[0] & 0x8) {
        (p->btnC + g_db_index)->u0 = g_demo_button_uv[p->btnCnt.n[2]][0];
        (p->btnC + g_db_index)->v0 = g_demo_button_uv[p->btnCnt.n[2]][1];
        (p->btnC + g_db_index)->r0 = 0xFF;
        (p->btnC + g_db_index)->g0 = 0xFF;
        (p->btnC + g_db_index)->b0 = 0xFF;
        if (p->btnCnt.n[2] < 6) {
            p->btnCnt.n[2]++;
        }
    } else {
        p->btnCnt.n[2] = 0;
        (p->btnC + g_db_index)->u0 = 0x8C;
        (p->btnC + g_db_index)->v0 = 0x80;
        (p->btnC + g_db_index)->r0 = 0x80;
        (p->btnC + g_db_index)->g0 = 0x80;
        (p->btnC + g_db_index)->b0 = 0x80;
    }

    Ot_AddPrim(&g_db->ot[4], &p->dir[g_db_index]);
    Ot_AddPrim(&g_db->ot[4], &p->btnA[g_db_index]);
    Ot_AddPrim(&g_db->ot[4], &p->btnB[g_db_index]);
    Ot_AddPrim(&g_db->ot[4], &p->btnC[g_db_index]);
    Ot_AddPrim(&g_db->ot[4], &p->pad[g_db_index]);
    Ot_AddPrim(&g_db->ot[4], &p->tpage[g_db_index]);
}

static inline void demo_text(s32 index) {
    char **lines;
    s32 i;

    if (g_sys.region == 0) {
        lines = g_demo_captions_ja[index];
    } else {
        lines = g_demo_captions_en[index];
    }
    for (i = 0; lines[i] != NULL; i++) {
        if (g_sys.region == 0) {
            KanjiFntPrint(lines[i]);
        } else {
            Text_Print(0x82, 0x78 + i * 10, lines[i], 8);
        }
    }
    if (g_sys.region == 0) {
        KanjiFntFlush(-1);
    }
}

s32 Demo_Tutorial1(void) {
    DemoWork *w = (DemoWork *)RAM_PTR(0x801C9000);
    PlayerState *p1;
    s32 i;
    s32 j;
    u16 pad;

    switch (g_cur_thread->state[2]) {
    case 0:
        g_cur_thread->state[2]++;
        Matrix_InitScratch();
        g_mode_flags &= ~0x10000;
        Object_InitPool();
        Field_InitAllPrims();
        Players_Init();
        Game_LoadTextures();
        Transition_Reset();
        Transition_Start(1, 0, 30);
        KanjiFntOpen(0x70, 0x78, 0x100, 0xC8, 0x2C0, 0, 0x300, 0x100, 0, 0x200);
        File_Load((void *)RAM_PTR(0x801C9000), "TIM/SOUSA.TIM");
        Tim_Load((u32 *)RAM_PTR(0x801C9000), 0);
        File_Load((void *)RAM_PTR(0x801C9000), "TIM/T_ROGO8.TIM");
        Tim_Upload((void *)RAM_PTR(0x801C9000), 0x340, 0x100, 0x7C34);
        memset((void *)RAM_PTR(0x80200000), 0, 0x2000);
        for (;;) {
            if (File_Load((void *)RAM_PTR(0x80201000), "PLYD00.HEX") >= 0) {
                break;
            }
        }
        break;
    case 1:
        g_cur_thread->state[3] = 0;
        g_cur_thread->work[2] = 2000;
        g_cur_thread->work[3] = 0;
        g_cur_thread->work[4] = 0;
        g_cur_thread->state[2]++;
        SetDispMask(1);
        p1 = &g_players[0];
        w->dirCnt.all = 0;
        w->btnCnt.all = 0;
        g_pad_history[0].u.p[0] = 0;
        p1->next_piece = 2;
        SetTile(&w->back[0]);
        w->back[0].x0 = 0x9C;
        w->back[0].y0 = 0x23;
        w->back[0].w = 0x78;
        setRGB0(&w->back[0], 0, 0, 0);
        w->back[0].h = 0x4A;
        w->back[1] = w->back[0];
        SetTile(&w->frame[0]);
        setRGB0(&w->frame[0], 0xF0, 0xF0, 0xF0);
        w->frame[0].x0 = 0x9B;
        w->frame[0].y0 = 0x21;
        w->frame[0].w = 0x7A;
        w->frame[0].h = 0x4E;
        w->frame[1] = w->frame[0];
        SetTile(&w->boxA[0]);
        setRGB0(&w->boxA[0], 0, 0, 0);
        w->boxA[0].x0 = 0x76;
        w->boxA[0].y0 = 0x74;
        w->boxA[0].w = 0xC4;
        w->boxA[0].h = 0x58;
        w->boxA[1] = w->boxA[0];
        SetTile(&w->boxB[0]);
        w->boxB[0].y0 = 0x72;
        w->boxB[0].w = 0xC8;
        setRGB0(&w->boxB[0], 0xF0, 0xF0, 0xF0);
        w->boxB[0].x0 = 0x74;
        w->boxB[0].h = 0x5C;
        w->boxB[1] = w->boxB[0];
        SetPolyFT4(&w->bgL[0]);
        SetSemiTrans(&w->bgL[0], 0);
        w->bgL[0].tpage = 0xBD;
        w->bgL[0].clut = 0x7C34;
        setRGB0(&w->bgL[0], 0x80, 0x80, 0x80);
        setXY4(&w->bgL[0], 0, 0, 0x100, 0, 0, 0xEF, 0x100, 0xEF);
        setUV4(&w->bgL[0], 0, 0, 0xFF, 0, 0, 0xEF, 0xFF, 0xEF);
        w->bgL[1] = w->bgL[0];
        SetPolyFT4(&w->bgR[0]);
        SetSemiTrans(&w->bgR[0], 0);
        w->bgR[0].tpage = 0xBF;
        w->bgR[0].clut = 0x7C34;
        setRGB0(&w->bgR[0], 0x80, 0x80, 0x80);
        setXY4(&w->bgR[0], 0x100, 0, 0x140, 0, 0x100, 0xEF, 0x140, 0xEF);
        setUV4(&w->bgR[0], 0, 0, 0x3F, 0, 0, 0xEF, 0x3F, 0xEF);
        w->bgR[1] = w->bgR[0];
        SetSprt(&w->pad[0]);
        SetSemiTrans(&w->pad[0], 0);
        w->pad[0].clut = 0x7C54;
        setRGB0(&w->pad[0], 0x80, 0x80, 0x80);
        w->pad[0].x0 = 0xA8;
        w->pad[0].y0 = 0x2B;
        w->pad[0].u0 = 0;
        w->pad[0].v0 = 0x90;
        w->pad[0].w = 0x60;
        w->pad[0].h = 0x10;
        w->pad[1] = w->pad[0];
        SetSprt(&w->dir[0]);
        SetSemiTrans(&w->dir[0], 0);
        w->dir[0].x0 = 0xA0;
        w->dir[0].y0 = 0x46;
        w->dir[0].u0 = 0xBE;
        w->dir[0].w = 0x26;
        w->dir[0].clut = 0x7C54;
        setRGB0(&w->dir[0], 0x80, 0x80, 0x80);
        w->dir[0].v0 = 0x80;
        w->dir[0].h = 0x20;
        w->dir[1] = w->dir[0];
        SetSprt(&w->btnA[0]);
        SetSemiTrans(&w->btnA[0], 0);
        w->btnA[0].clut = 0x7C54;
        setRGB0(&w->btnA[0], 0x80, 0x80, 0x80);
        w->btnA[0].x0 = 0xC8;
        w->btnA[0].y0 = 0x53;
        w->btnA[0].u0 = 0x8C;
        w->btnA[0].v0 = 0x80;
        w->btnA[0].w = 0x14;
        w->btnA[0].h = 0x10;
        w->btnC[1] = w->btnC[0] = w->btnB[1] = w->btnB[0] = w->btnA[1] = w->btnA[0];
        setXY0(&w->btnB[0], 0xDC, 0x4F);
        setXY0(&w->btnB[1], 0xDC, 0x4F);
        setXY0(&w->btnC[0], 0xF0, 0x52);
        setXY0(&w->btnC[1], 0xF0, 0x52);
        SetDrawTPage(&w->tpage[0], 1, 0, 0xB8);
        w->tpage[1] = w->tpage[0];
        SetGeomOffset(0xA0, 0x78);
        Camera_Init();
        p1 = &g_players[0];
        g_mode_flags |= 0x100;
        g_mode_flags &= ~0x2000;
        g_mode_flags &= ~0x20;
        g_mode_flags &= ~1;
        g_mode_flags |= 0x4000;
        p1->mode = 4;
        p1->flags &= ~0x10;
        p1->flags |= 1;
        Player_ClearSecretModes(p1);
        for (i = 0; i < 22; i++) {
            for (j = 0; j < 12; j++) {
                if (i == 0 || j == 0 || j == 11) {
                    p1->field[i][j] = 1;
                } else {
                    p1->field[i][j] = 0;
                }
            }
        }
        w->demo = (u16 *)RAM_PTR(0x80201000);
        *(DemoHeader *)RAM_PTR(0x80200000) = g_demo_map00_pieces;
        File_Load(g_players[0].field, "MAP00.DAT");
        p1->next_piece = ((DemoHeader *)RAM_PTR(0x80200000))->data[0];
    case 2:
        DEMO_FRAME();
        switch (g_cur_thread->state[3]) {
        case 0:
            if (g_pad_history[0].u.p[0] & 0xA000) {
                DEMO_NEXT(90);
            }
            break;
        case 1:
            demo_text(0);
            DEMO_TIMER();
            if (g_pad_history[0].u.p[0] & 0x80) {
                DEMO_NEXT(90);
            }
            break;
        case 2:
            demo_text(1);
            DEMO_TIMER();
            if (g_pad_history[0].u.p[0] & 0x4000) {
                DEMO_NEXT(90);
            }
            break;
        case 3:
            demo_text(2);
            DEMO_TIMER();
            if (p1->phase == 30) {
                DEMO_NEXT(90);
            }
            break;
        case 4:
            p1->lock_flash = 1;
            demo_text(3);
            if (g_cur_thread->work[5] == 0) {
                g_cur_thread->state[3]++;
                g_mode_flags &= ~1;
                g_players[0].flags &= ~8;
                p1->lock_flash = 0;
            } else {
                g_cur_thread->work[5]--;
            }
            break;
        case 5:
            demo_text(4);
            if (p1->phase == 0x71) {
                DEMO_NEXT(30);
            }
            break;
        case 6:
            demo_text(4);
            if (--g_cur_thread->work[5] == 0) {
                g_cur_thread->work[5] = 20;
                g_cur_thread->state[3]++;
                Transition_Reset();
                Transition_Start(0, 0, 20);
            }
            break;
        case 7:
            if (--g_cur_thread->work[5] == 0) {
                g_cur_thread->state[2]++;
                SetDispMask(0);
            }
            break;
        }
        break;
    case 3:
        p1 = &g_players[0];
        g_cur_thread->state[3] = 0;
        g_cur_thread->state[2]++;
        for (i = 0; i < 22; i++) {
            for (j = 0; j < 12; j++) {
                if (i == 0 || j == 0 || j == 11) {
                    p1->field[i][j] = 1;
                } else {
                    p1->field[i][j] = 0;
                }
            }
        }
        Player_Reset(p1);
        p1->mode = 4;
        p1->phase = 0;
        p1->unused_26 = 0;
        p1->unused_27 = 0;
        p1->level = 70;
        g_mode_flags &= ~1;
        p1->flags &= ~8;
        p1->flags |= 1;
        w->demo = (u16 *)RAM_PTR(0x80201000);
        for (;;) {
            if (File_Load((void *)RAM_PTR(0x80201000), "PLYD01.HEX") >= 0) {
                break;
            }
        }
        *(DemoHeader *)RAM_PTR(0x80200000) = g_demo_map01_pieces;
        File_Load(g_players[0].field, "MAP01.DAT");
        p1->next_piece = ((DemoHeader *)RAM_PTR(0x80200000))->data[0];
        Transition_Reset();
        Transition_Start(1, 0, 20);
        SetDispMask(1);
        break;
    case 4:
        DEMO_FRAME();
        switch (g_cur_thread->state[3]) {
        case 0:
            demo_text(5);
            if ((s16)p1->rot >= 2) {
                DEMO_NEXT(90);
            }
            break;
        case 1:
            demo_text(6);
            DEMO_TIMER();
            if ((u16)p1->piece_count >= 3) {
                DEMO_NEXT(20);
                Transition_Reset();
                Transition_Start(0, 0, 20);
            }
            break;
        case 2:
            if (--g_cur_thread->work[5] == 0) {
                g_cur_thread->state[2]++;
                SetDispMask(0);
            }
            break;
        }
        break;
    case 5:
        p1 = &g_players[0];
        g_cur_thread->state[3] = 0;
        g_cur_thread->state[2]++;
        for (i = 0; i < 22; i++) {
            for (j = 0; j < 12; j++) {
                if (i == 0 || j == 0 || j == 11) {
                    p1->field[i][j] = 1;
                } else {
                    p1->field[i][j] = 0;
                }
            }
        }
        Player_Reset(p1);
        p1->mode = 4;
        p1->phase = 0;
        p1->unused_26 = 0;
        p1->unused_27 = 0;
        g_mode_flags &= ~1;
        p1->flags &= ~8;
        p1->flags |= 1;
        w->demo = (u16 *)RAM_PTR(0x80201000);
        for (;;) {
            if (File_Load((void *)RAM_PTR(0x80201000), "PLYD03.HEX") >= 0) {
                break;
            }
        }
        *(DemoHeader *)RAM_PTR(0x80200000) = g_demo_map02_pieces;
        File_Load(g_players[0].field, "MAP02.DAT");
        p1->next_piece = ((DemoHeader *)RAM_PTR(0x80200000))->data[0];
        p1->level = 140;
        Transition_Reset();
        Transition_Start(1, 0, 20);
        SetDispMask(1);
        break;
    case 6:
        DEMO_FRAME();
        switch (g_cur_thread->state[3]) {
        case 0:
            g_cur_thread->state[3]++;
            break;
        case 1:
            g_cur_thread->state[3] = 10;
            g_cur_thread->work[5] = 120;
            g_mode_flags |= 1;
            g_players[0].flags |= 8;
            break;
        case 10:
            demo_text(8);
            DEMO_TIMER();
            if ((u16)p1->piece_count >= 4) {
                g_cur_thread->state[3]++;
            }
            break;
        case 11:
            demo_text(8);
            if (g_pad_history[0].u.p[0] & 0x8000) {
                DEMO_NEXT(90);
            }
            break;
        case 12:
            demo_text(9);
            DEMO_TIMER();
            if ((u16)p1->piece_count >= 5) {
                DEMO_NEXT(60);
                Transition_Reset();
                Transition_Start(0, 0, 60);
            }
            break;
        case 13:
            if (--g_cur_thread->work[5] == 0) {
                g_cur_thread->state[2] = 0;
                g_cur_thread->work[3] = 0;
                g_cur_thread->work[2] = 0;
                g_cur_thread->state[1]++;
                SetDispMask(0);
            }
            break;
        }
        break;
    }
}

static inline void draw_text(char **t) {
    s32 i;
    for (i = 0; t[i] != NULL; i++) {
        if (g_sys.region == 0) {
            KanjiFntPrint(t[i]);
        } else {
            Text_Print(0x82, 0x78 + i * 10, t[i], 8);
        }
    }
    if (g_sys.region == 0) {
        KanjiFntFlush(-1);
    }
}

s32 Demo_Tutorial2(void) {
    TutorialWork *w = (TutorialWork *)RAM_PTR(0x801C9000);
    PlayerState *p;
    s32 i;
    s32 j;

    switch (g_cur_thread->state[2]) {
    case 0:
        g_cur_thread->state[2]++;
        Matrix_InitScratch();
        Object_InitPool();
        Field_InitAllPrims();
        Players_Init();
        Game_LoadTextures();
        Transition_Reset();
        Transition_Start(1, 0, 30);
        KanjiFntOpen(0x70, 0x78, 0x100, 0xC8, 0x2C0, 0, 0x300, 0x100, 0, 0x200);
        File_Load((void *)RAM_PTR(0x801C9000), "TIM/SOUSA.TIM");
        Tim_Load((void *)RAM_PTR(0x801C9000), 0);
        File_Load((void *)RAM_PTR(0x801C9000), "TIM/T_ROGO8.TIM");
        Tim_Upload((void *)RAM_PTR(0x801C9000), 0x340, 0x100, 0x7C34);
        memset((void *)RAM_PTR(0x80200000), 0, 0x2000);
        while (File_Load((void *)RAM_PTR(0x80201000), "PLYD00.HEX") < 0) {
        }
        break;
    case 1:
        g_cur_thread->state[3] = 0;
        g_cur_thread->work[2] = 2000;
        g_cur_thread->work[3] = 0;
        g_cur_thread->work[4] = 0;
        g_cur_thread->state[2]++;
        SetDispMask(1);
        p = &g_players[0];
        w->dirCnt.all = 0;
        w->btnCnt.all = 0;
        g_pad_history[0].u.p[0] = 0;
        p->next_piece = 2;

        SetTile(&w->tile0[0]);
        setRGB0(&w->tile0[0], 0, 0, 0);
        setXY0(&w->tile0[0], 0x9C, 0x23);
        setWH(&w->tile0[0], 0x78, 0x4A);
        w->tile0[1] = w->tile0[0];

        SetTile(&w->tile1[0]);
        setRGB0(&w->tile1[0], 0xF0, 0xF0, 0xF0);
        setXY0(&w->tile1[0], 0x9B, 0x21);
        setWH(&w->tile1[0], 0x7A, 0x4E);
        w->tile1[1] = w->tile1[0];

        SetTile(&w->tile2[0]);
        setRGB0(&w->tile2[0], 0, 0, 0);
        setXY0(&w->tile2[0], 0x76, 0x74);
        setWH(&w->tile2[0], 0xC4, 0x58);
        w->tile2[1] = w->tile2[0];

        SetTile(&w->tile3[0]);
        setRGB0(&w->tile3[0], 0xF0, 0xF0, 0xF0);
        setXY0(&w->tile3[0], 0x74, 0x72);
        setWH(&w->tile3[0], 0xC8, 0x5C);
        w->tile3[1] = w->tile3[0];

        SetPolyFT4(&w->bg0[0]);
        SetSemiTrans(&w->bg0[0], 0);
        w->bg0[0].tpage = 0xBD;
        w->bg0[0].clut = 0x7C34;
        setRGB0(&w->bg0[0], 0x80, 0x80, 0x80);
        setXYWH(&w->bg0[0], 0, 0, 0x100, 0xEF);
        setUVWH(&w->bg0[0], 0, 0, 0xFF, 0xEF);
        w->bg0[1] = w->bg0[0];

        SetPolyFT4(&w->bg1[0]);
        SetSemiTrans(&w->bg1[0], 0);
        w->bg1[0].tpage = 0xBF;
        w->bg1[0].clut = 0x7C34;
        setRGB0(&w->bg1[0], 0x80, 0x80, 0x80);
        setXYWH(&w->bg1[0], 0x100, 0, 0x40, 0xEF);
        setUVWH(&w->bg1[0], 0, 0, 0x3F, 0xEF);
        w->bg1[1] = w->bg1[0];

        SetSprt(&w->frame[0]);
        SetSemiTrans(&w->frame[0], 0);
        w->frame[0].clut = 0x7C54;
        setRGB0(&w->frame[0], 0x80, 0x80, 0x80);
        setXY0(&w->frame[0], 0xA8, 0x2B);
        setUV0(&w->frame[0], 0, 0x90);
        setWH(&w->frame[0], 0x60, 0x10);
        w->frame[1] = w->frame[0];

        SetSprt(&w->dir[0]);
        SetSemiTrans(&w->dir[0], 0);
        setXY0(&w->dir[0], 0xA0, 0x46);
        w->dir[0].clut = 0x7C54;
        setRGB0(&w->dir[0], 0x80, 0x80, 0x80);
        setUV0(&w->dir[0], 0xBE, 0x80);
        setWH(&w->dir[0], 0x26, 0x20);
        w->dir[1] = w->dir[0];

        SetSprt(&w->btnA[0]);
        SetSemiTrans(&w->btnA[0], 0);
        setXY0(&w->btnA[0], 0xC8, 0x53);
        w->btnA[0].clut = 0x7C54;
        setRGB0(&w->btnA[0], 0x80, 0x80, 0x80);
        setUV0(&w->btnA[0], 0x8C, 0x80);
        setWH(&w->btnA[0], 0x14, 0x10);
        w->btnA[1] = w->btnA[0];
        w->btnB[0] = w->btnA[1];
        w->btnB[1] = w->btnB[0];
        w->btnC[0] = w->btnB[1];
        w->btnC[1] = w->btnC[0];
        setXY0(&w->btnB[0], 0xDC, 0x4F);
        setXY0(&w->btnB[1], 0xDC, 0x4F);
        setXY0(&w->btnC[0], 0xF0, 0x52);
        setXY0(&w->btnC[1], 0xF0, 0x52);

        SetDrawTPage(&w->tpage[0], 1, 0, 0xB8);
        w->tpage[1] = w->tpage[0];

        SetGeomOffset(0xA0, 0x78);
        Camera_Init();
        p = &g_players[0];
        g_mode_flags |= 0x100;
        g_mode_flags &= ~0x2000;
        g_mode_flags &= ~0x20;
        g_mode_flags &= ~1;
        g_mode_flags |= 0x4000;
        p->mode = 4;
        p->flags &= ~0x10;
        p->flags |= 1;
        Player_ClearSecretModes(p);

        for (i = 0; i < 22; i++) {
            for (j = 0; j < 12; j++) {
                if (i == 0 || j == 0 || j == 11) {
                    p->field[i][j] = 1;
                } else {
                    p->field[i][j] = 0;
                }
            }
        }
        w->replayPtr = (u16 *)RAM_PTR(0x80201000);
        *(DemoHeader *)RAM_PTR(0x80200000) = g_demo_map00_pieces;
        File_Load(&g_players[0].field, "MAP00.DAT");
        p->next_piece = *(u8 *)RAM_PTR(0x80200000);
    case 2:
        if (g_cur_thread->work[2] == 0) {
            g_cur_thread->work[2] = 60;
            g_cur_thread->state[2]++;
            Transition_Reset();
            Transition_Start(0, 0, 60);
        }
        if (!(g_mode_flags_latched & 1) && g_players[0].phase < 110) {
            u16 pad = *w->replayPtr & 0xFF9D;
            g_pad_history[0].u.p[0] = pad;
            g_pad_pressed[0] = pad & ~g_pad_history[1].u.p[0];
            g_pad_changed[0] = g_pad_history[1].u.p[0] ^ pad;
            w->replayPtr++;
            g_cur_thread->work[4]++;
        } else {
            g_pad_history[0].u.p[0] = g_pad_history[1].u.p[0];
        }
        g_mode_flags_latched = g_mode_flags;
        p = &g_players[0];
        Player_Update(p);
        Object_UpdateAll();
        Field_DrawAll();
        Demo_DrawInput();
        Ot_AddPrim(&g_db->ot[0x84], &w->tile0[g_db_index]);
        Ot_AddPrim(&g_db->ot[0x84], &w->tile1[g_db_index]);
        Ot_AddPrim(&g_db->ot[0x84], &w->bg0[g_db_index]);
        Ot_AddPrim(&g_db->ot[0x84], &w->bg1[g_db_index]);
        switch (g_cur_thread->state[3]) {
        case 0:
            if (g_pad_history[0].u.p[0] & 0xA000) {
                g_cur_thread->work[5] = 90;
                g_cur_thread->state[3]++;
                g_mode_flags |= 1;
                g_players[0].flags |= 8;
            }
            break;
        case 1:
            draw_text(g_sys.region == 0 ? g_demo_captions_ja[0] : g_demo_captions_en[0]);
            if (--g_cur_thread->work[5] == 0) {
                g_mode_flags &= ~1;
                g_players[0].flags &= ~8;
            }
            if (g_pad_history[0].u.p[0] & 0x80) {
                g_cur_thread->work[5] = 90;
                g_cur_thread->state[3]++;
                g_mode_flags |= 1;
                g_players[0].flags |= 8;
            }
            break;
        case 2:
            draw_text(g_sys.region == 0 ? g_demo_captions_ja[1] : g_demo_captions_en[1]);
            if (--g_cur_thread->work[5] == 0) {
                g_mode_flags &= ~1;
                g_players[0].flags &= ~8;
            }
            if (g_pad_history[0].u.p[0] & 0x4000) {
                g_cur_thread->work[5] = 90;
                g_cur_thread->state[3]++;
                g_mode_flags |= 1;
                g_players[0].flags |= 8;
            }
            break;
        case 3:
            draw_text(g_sys.region == 0 ? g_demo_captions_ja[2] : g_demo_captions_en[2]);
            if (--g_cur_thread->work[5] == 0) {
                g_mode_flags &= ~1;
                g_players[0].flags &= ~8;
            }
            if (p->phase == 30) {
                g_cur_thread->work[5] = 90;
                g_cur_thread->state[3]++;
                g_mode_flags |= 1;
                g_players[0].flags |= 8;
            }
            break;
        case 4:
            p->lock_flash = 1;
            draw_text(g_sys.region == 0 ? g_demo_captions_ja[3] : g_demo_captions_en[3]);
            if (g_cur_thread->work[5] == 0) {
                g_cur_thread->state[3]++;
                g_mode_flags &= ~1;
                g_players[0].flags &= ~8;
                p->lock_flash = 0;
            } else {
                g_cur_thread->work[5]--;
            }
            break;
        case 5:
            draw_text(g_sys.region == 0 ? g_demo_captions_ja[4] : g_demo_captions_en[4]);
            if (p->phase == 113) {
                g_cur_thread->work[5] = 30;
                g_cur_thread->state[3]++;
                g_mode_flags |= 1;
                g_players[0].flags |= 8;
            }
            break;
        case 6:
            draw_text(g_sys.region == 0 ? g_demo_captions_ja[4] : g_demo_captions_en[4]);
            if (--g_cur_thread->work[5] == 0) {
                g_cur_thread->work[5] = 20;
                g_cur_thread->state[3]++;
                Transition_Reset();
                Transition_Start(0, 0, 20);
            }
            break;
        case 7:
            if (--g_cur_thread->work[5] == 0) {
                g_cur_thread->state[2]++;
                SetDispMask(0);
            }
            break;
        }
        break;
    case 3:
        g_cur_thread->state[3] = 0;
        g_cur_thread->state[2]++;
        p = &g_players[0];
        for (i = 0; i < 22; i++) {
            for (j = 0; j < 12; j++) {
                if (i == 0 || j == 0 || j == 11) {
                    p->field[i][j] = 1;
                } else {
                    p->field[i][j] = 0;
                }
            }
        }
        Player_Reset(p);
        p->mode = 4;
        p->phase = 0;
        p->unused_26 = 0;
        p->unused_27 = 0;
        p->level = 40;

        SetPolyFT4(&w->bar[0]);
        SetSemiTrans(&w->bar[0], 0);
        w->bar[0].tpage = Tex_GetTPage(0);
        w->bar[0].clut = Tex_GetClut(0);
        setRGB0(&w->bar[0], 0x80, 0x80, 0x80);
        setXYWH(&w->bar[0], 0x7E, 0x79, 0xB4, 7);
        setUVWH(&w->bar[0], 0x20, 0xCF, 0xB4, 7);
        w->bar[1] = w->bar[0];

        g_mode_flags &= ~1;
        p->flags &= ~8;
        p->flags |= 1;
        w->replayPtr = (u16 *)RAM_PTR(0x80201000);
        while (File_Load((void *)RAM_PTR(0x80201000), "PLYD02.HEX") < 0) {
        }
        *(DemoHeader *)RAM_PTR(0x80200000) = g_demo_plyd02_pieces;
        p->next_piece = ((DemoHeader *)RAM_PTR(0x80200000))->data[0];
        Transition_Reset();
        Transition_Start(1, 0, 20);
        SetDispMask(1);
        break;
    case 4:
        if (!(g_mode_flags_latched & 1) && g_players[0].phase < 110) {
            u16 pad = *w->replayPtr & 0xFF9D;
            g_pad_history[0].u.p[0] = pad;
            g_pad_pressed[0] = pad & ~g_pad_history[1].u.p[0];
            g_pad_changed[0] = g_pad_history[1].u.p[0] ^ pad;
            w->replayPtr++;
            g_cur_thread->work[4]++;
        } else {
            g_pad_history[0].u.p[0] = g_pad_history[1].u.p[0];
        }
        Ot_AddPrim(&g_db->ot[0x84], &w->bar[g_db_index]);
        g_mode_flags_latched = g_mode_flags;
        p = &g_players[0];
        Player_Update(p);
        Object_UpdateAll();
        Field_DrawAll();
        Demo_DrawInput();
        Ot_AddPrim(&g_db->ot[0x84], &w->tile0[g_db_index]);
        Ot_AddPrim(&g_db->ot[0x84], &w->tile1[g_db_index]);
        Ot_AddPrim(&g_db->ot[0x84], &w->bg0[g_db_index]);
        Ot_AddPrim(&g_db->ot[0x84], &w->bg1[g_db_index]);
        switch (g_cur_thread->state[3]) {
        case 0:
            if (p->piece_count >= 2) {
                g_cur_thread->work[5] = 90;
                g_cur_thread->state[3] = 1;
                g_mode_flags |= 1;
                g_players[0].flags |= 8;
            }
            break;
        case 1:
            draw_text(g_sys.region == 0 ? g_demo_captions_ja[7] : g_demo_captions_en[7]);
            if (--g_cur_thread->work[5] == 0) {
                g_mode_flags &= ~1;
                g_players[0].flags &= ~8;
            }
            if (p->piece_count >= 4) {
                g_cur_thread->work[5] = 60;
                g_cur_thread->state[3]++;
                g_mode_flags |= 1;
                g_players[0].flags |= 8;
                Transition_Reset();
                Transition_Start(0, 0, 60);
            }
            break;
        case 2:
            if (--g_cur_thread->work[5] == 0) {
                g_cur_thread->state[2] = 0;
                g_cur_thread->work[3] = 0;
                g_cur_thread->work[2] = 0;
                g_cur_thread->state[1]++;
                SetDispMask(0);
            }
            break;
        }
        break;
    }
}

void Demo_S3Player(void) {
    DemoWork *w = (DemoWork *)RAM_PTR(0x801C9000);
    PlayerState *p = g_players;
    s32 i;
    s32 j;
    u16 key;

    switch (g_cur_thread->state[2]) {
    case 0:
        g_cur_thread->state[2] = 1;
        Matrix_InitScratch();
        Object_InitPool();
        Field_InitAllPrims();
        g_cur_thread->saved_seed = g_random_seed;
        g_random_seed = 0x1B60;
        Players_Init();
        Game_LoadTextures();
        Transition_Reset();
        Transition_Start(1, 0, 30);
        KanjiFntOpen(0x70, 0x78, 0x100, 0xC8, 0x2C0, 0, 0x300, 0x100, 0, 0x200);
        File_Load((void *)RAM_PTR(0x801C9000), "TIM/SOUSA.TIM");
        Tim_Load((u32 *)RAM_PTR(0x801C9000), 0);
        File_Load((void *)RAM_PTR(0x801C9000), "TIM/T_ROGO8.TIM");
        Tim_Upload((void *)RAM_PTR(0x801C9000), (s16)0x340, (s16)0x100, (s16)0x7C34);
        memset((void *)RAM_PTR(0x80200000), 0, 0x2000);
        break;
    case 1:
        g_cur_thread->state[2] = 2;
        g_cur_thread->state[3] = 0;
        g_cur_thread->work[2] = 0;
        g_cur_thread->work[3] = 0;
        g_cur_thread->work[4] = 0;
        SetDispMask(1);
        w->dirCnt.all = 0;
        w->btnCnt.all = 0;
        g_pad_history[0].u.p[0] = 0;
        SetTile(&w->back[0]);
        setRGB0(&w->back[0], 0, 0, 0);
        w->back[0].x0 = 0x9C;
        w->back[0].y0 = 0x23;
        w->back[0].w = 0x78;
        w->back[0].h = 0x4A;
        w->back[1] = w->back[0];
        SetTile(&w->frame[0]);
        setRGB0(&w->frame[0], 0xF0, 0xF0, 0xF0);
        w->frame[0].x0 = 0x9B;
        w->frame[0].y0 = 0x21;
        w->frame[0].w = 0x7A;
        w->frame[0].h = 0x4E;
        w->frame[1] = w->frame[0];
        SetPolyFT4(&w->bgL[0]);
        SetSemiTrans(&w->bgL[0], 0);
        w->bgL[0].tpage = 0xBD;
        w->bgL[0].clut = 0x7C34;
        setRGB0(&w->bgL[0], 0x80, 0x80, 0x80);
        setXY4(&w->bgL[0], 0, 0, 0x100, 0, 0, 0xEF, 0x100, 0xEF);
        setUV4(&w->bgL[0], 0, 0, 0xFF, 0, 0, 0xEF, 0xFF, 0xEF);
        w->bgL[1] = w->bgL[0];
        SetPolyFT4(&w->bgR[0]);
        SetSemiTrans(&w->bgR[0], 0);
        w->bgR[0].tpage = 0xBF;
        w->bgR[0].clut = 0x7C34;
        setRGB0(&w->bgR[0], 0x80, 0x80, 0x80);
        setXY4(&w->bgR[0], 0x100, 0, 0x140, 0, 0x100, 0xEF, 0x140, 0xEF);
        setUV4(&w->bgR[0], 0, 0, 0x3F, 0, 0, 0xEF, 0x3F, 0xEF);
        w->bgR[1] = w->bgR[0];
        SetSprt(&w->pad[0]);
        SetSemiTrans(&w->pad[0], 0);
        w->pad[0].clut = 0x7C54;
        setRGB0(&w->pad[0], 0x80, 0x80, 0x80);
        w->pad[0].x0 = 0xA8;
        w->pad[0].y0 = 0x2B;
        w->pad[0].u0 = 0;
        w->pad[0].v0 = 0x90;
        w->pad[0].w = 0x60;
        w->pad[0].h = 0x10;
        w->pad[1] = w->pad[0];
        SetSprt(&w->dir[0]);
        SetSemiTrans(&w->dir[0], 0);
        w->dir[0].clut = 0x7C54;
        setRGB0(&w->dir[0], 0x80, 0x80, 0x80);
        w->dir[0].x0 = 0xA0;
        w->dir[0].y0 = 0x46;
        w->dir[0].u0 = 0xBE;
        w->dir[0].v0 = 0x80;
        w->dir[0].w = 0x26;
        w->dir[0].h = 0x20;
        w->dir[1] = w->dir[0];
        SetSprt(&w->btnA[0]);
        SetSemiTrans(&w->btnA[0], 0);
        w->btnA[0].clut = 0x7C54;
        setRGB0(&w->btnA[0], 0x80, 0x80, 0x80);
        w->btnA[0].x0 = 0xC8;
        w->btnA[0].y0 = 0x53;
        w->btnA[0].u0 = 0x8C;
        w->btnA[0].v0 = 0x80;
        w->btnA[0].w = 0x14;
        w->btnA[0].h = 0x10;
        w->btnA[1] = w->btnA[0];
        w->btnB[0] = w->btnA[1];
        w->btnB[1] = w->btnB[0];
        w->btnC[0] = w->btnB[1];
        w->btnC[1] = w->btnC[0];
        w->btnB[0].x0 = 0xDC;
        w->btnB[0].y0 = 0x4F;
        w->btnB[1].x0 = 0xDC;
        w->btnB[1].y0 = 0x4F;
        w->btnC[0].x0 = 0xF0;
        w->btnC[0].y0 = 0x52;
        w->btnC[1].x0 = 0xF0;
        w->btnC[1].y0 = 0x52;
        SetDrawTPage(&w->tpage[0], 1, 0, 0xB8);
        w->tpage[1] = w->tpage[0];
        SetGeomOffset(0xA0, 0x78);
        Camera_Init();
        p = g_players;
        g_mode_flags |= 0x4100;
        g_mode_flags &= ~0x2000;
        g_mode_flags &= ~0x20;
        g_mode_flags &= ~1;
        p->mode = 4;
        p->flags &= ~0x10;
        p->flags &= ~8;
        p->flags |= 1;
        Player_ClearSecretModes(p);
        p->level = 500;
        p->piece |= 0x400;
        for (i = 0; i < 22; i++) {
            for (j = 0; j < 12; j++) {
                if (i == 0 || j == 0 || j == 11) {
                    p->field[i][j] = 1;
                } else {
                    p->field[i][j] = 0;
                }
            }
        }
        w->demo = (u16 *)RAM_PTR(0x80201000);
        while (File_Load((void *)RAM_PTR(0x80201000), "PLYDXX.HEX") < 0) {
        }
        *(DemoData *)RAM_PTR(0x80200000) = g_demo_replay_pieces;
        File_Load(g_players[0].field, "MAPXX.DAT");
        p->next_piece = *(u8 *)RAM_PTR(0x80200000);
        Transition_Reset();
        Transition_Start(1, 0, 60);
    case 2:
        g_mode_flags_latched = g_mode_flags |= 1;
        Player_Update(p);
        Object_UpdateAll();
        Field_DrawAll();
        Demo_DrawInput();
        Ranking_Print(0x7C, 0x86, "S3 CLASS PLAYER   ", 8);
        Ranking_Print(0x88, 0x9A, "MAXIMUM SPEED", 8);
        Ranking_Print(0x88, 0xA9, "DEMONSTRATION", 8);
        Ot_AddPrim(&g_db->ot[0x84], &w->back[g_db_index]);
        Ot_AddPrim(&g_db->ot[0x84], &w->frame[g_db_index]);
        Ot_AddPrim(&g_db->ot[0x84], &w->bgL[g_db_index]);
        Ot_AddPrim(&g_db->ot[0x84], &w->bgR[g_db_index]);
        if (g_cur_thread->work[2] > 80) {
            g_cur_thread->work[2] = 0;
            g_cur_thread->state[2]++;
            g_mode_flags &= ~1;
        } else {
            g_cur_thread->work[2]++;
        }
        break;
    case 3:
        if (++g_cur_thread->work[2] == 5000) {
            p->flags |= 8;
            g_mode_flags |= 1;
            g_cur_thread->state[2] = 0;
            g_cur_thread->work[3] = 0;
            g_cur_thread->work[2] = 0;
            g_cur_thread->state[1]++;
            SetDispMask(0);
            break;
        }
        if (g_cur_thread->work[2] == 4940) {
            Transition_Reset();
            Transition_Start(0, 0, 60);
        }
        if (p->phase >= 110) {
            p->flags |= 8;
            g_mode_flags |= 1;
            g_cur_thread->state[2] = 0;
            g_cur_thread->work[3] = 0;
            g_cur_thread->work[2] = 0;
            g_cur_thread->state[1]++;
            SetDispMask(0);
            break;
        }
        if (!(g_mode_flags_latched & 1)) {
            key = *w->demo;
            w->demo++;
            g_pad_history[0].u.p[0] = key;
            g_pad_pressed[0] = key & ~g_pad_history[1].u.p[0];
            g_pad_changed[0] = g_pad_history[1].u.p[0] ^ key;
            g_cur_thread->work[4]++;
        } else {
            g_pad_history[0].u.p[0] = g_pad_history[1].u.p[0];
        }
        g_mode_flags_latched = g_mode_flags;
        Player_Update(p);
        Object_UpdateAll();
        Field_DrawAll();
        Demo_DrawInput();
        Ot_AddPrim(&g_db->ot[0x84], &w->back[g_db_index]);
        Ot_AddPrim(&g_db->ot[0x84], &w->frame[g_db_index]);
        Ot_AddPrim(&g_db->ot[0x84], &w->bgL[g_db_index]);
        Ot_AddPrim(&g_db->ot[0x84], &w->bgR[g_db_index]);
        Ranking_Print(0x7C, 0x86, "S3 CLASS PLAYER   ", 8);
        Ranking_Print(0x88, 0x9A, "MAXIMUM SPEED", 8);
        Ranking_Print(0x88, 0xA9, "DEMONSTRATION", 8);
        break;
    }
}

void Demo_GmPlayer(void) {
    DemoWork *w = (DemoWork *)RAM_PTR(0x801C9000);
    PlayerState *p = g_players;
    s32 i;
    s32 j;
    s32 clut;
    s32 col;
    s32 h;
    u16 key;

    switch (g_cur_thread->state[2]) {
    case 0:
        g_cur_thread->state[2] = 1;
        Matrix_InitScratch();
        Object_InitPool();
        Field_InitAllPrims();
        g_cur_thread->saved_seed = g_random_seed;
        g_random_seed = 0x1B60;
        Players_Init();
        Game_LoadTextures();
        Transition_Reset();
        Transition_Start(1, 0, 30);
        KanjiFntOpen(0x70, 0x78, 0x100, 0xC8, 0x2C0, 0, 0x300, 0x100, 0, 0x200);
        File_Load((void *)RAM_PTR(0x801C9000), "TIM/SOUSA.TIM");
        Tim_Load((u32 *)RAM_PTR(0x801C9000), 0);
        File_Load((void *)RAM_PTR(0x801C9000), "TIM/T_ROGO8.TIM");
        Tim_Upload((void *)RAM_PTR(0x801C9000), (s16)0x340, (s16)0x100, (s16)0x7C34);
        memset((void *)RAM_PTR(0x80200000), 0, 0xA000);
        break;
    case 1:
        g_cur_thread->state[2] = 2;
        g_cur_thread->state[3] = 0;
        g_cur_thread->work[2] = 0;
        g_cur_thread->work[3] = 0;
        g_cur_thread->work[4] = 0;
        SetDispMask(1);
        w->dirCnt.all = 0;
        w->btnCnt.all = 0;
        g_pad_history[0].u.p[0] = 0;
        SetTile(&w->back[0]);
        w->back[0].x0 = 0x9C;
        w->back[0].y0 = 0x23;
        w->back[0].w = 0x78;
        setRGB0(&w->back[0], 0, 0, 0);
        w->back[0].h = 0x4A;
        w->back[1] = w->back[0];
        SetTile(&w->frame[0]);
        w->frame[0].r0 = 0xF0;
        w->frame[0].g0 = 0xF0;
        w->frame[0].b0 = 0xF0;
        w->frame[0].x0 = 0x9B;
        w->frame[0].y0 = 0x21;
        w->frame[0].w = 0x7A;
        w->frame[0].h = 0x4E;
        w->frame[1] = w->frame[0];
        SetPolyFT4(&w->bgL[0]);
        SetSemiTrans(&w->bgL[0], 0);
        w->bgL[0].tpage = 0xBD;
        w->bgL[0].clut = 0x7C34;
        setRGB0(&w->bgL[0], 0x80, 0x80, 0x80);
        setXY4(&w->bgL[0], 0, 0, 0x100, 0, 0, 0xEF, 0x100, 0xEF);
        setUV4(&w->bgL[0], 0, 0, 0xFF, 0, 0, 0xEF, 0xFF, 0xEF);
        w->bgL[1] = w->bgL[0];
        SetPolyFT4(&w->bgR[0]);
        SetSemiTrans(&w->bgR[0], 0);
        w->bgR[0].tpage = 0xBF;
        w->bgR[0].clut = 0x7C34;
        setRGB0(&w->bgR[0], 0x80, 0x80, 0x80);
        setXY4(&w->bgR[0], 0x100, 0, 0x140, 0, 0x100, 0xEF, 0x140, 0xEF);
        setUV4(&w->bgR[0], 0, 0, 0x3F, 0, 0, 0xEF, 0x3F, 0xEF);
        w->bgR[1] = w->bgR[0];
        SetSprt(&w->pad[0]);
        SetSemiTrans(&w->pad[0], 0);
        clut = 0x7C54;
        col = 0x80;
        h = 0x10;
        w->pad[0].clut = clut;
        setRGB0(&w->pad[0], col, col, col);
        w->pad[0].x0 = 0xA8;
        w->pad[0].y0 = 0x2B;
        w->pad[0].u0 = 0;
        w->pad[0].v0 = 0x90;
        w->pad[0].w = 0x60;
        w->pad[0].h = h;
        w->pad[1] = w->pad[0];
        SetSprt(&w->dir[0]);
        SetSemiTrans(&w->dir[0], 0);
        w->dir[0].x0 = 0xA0;
        w->dir[0].y0 = 0x46;
        w->dir[0].clut = clut;
        setRGB0(&w->dir[0], col, col, col);
        w->dir[0].u0 = 0xBE;
        w->dir[0].v0 = col;
        w->dir[0].w = 0x26;
        w->dir[0].h = 0x20;
        w->dir[1] = w->dir[0];
        SetSprt(&w->btnA[0]);
        SetSemiTrans(&w->btnA[0], 0);
        w->btnA[0].x0 = 0xC8;
        w->btnA[0].y0 = 0x53;
        w->btnA[0].clut = clut;
        setRGB0(&w->btnA[0], col, col, col);
        w->btnA[0].u0 = 0x8C;
        w->btnA[0].v0 = col;
        w->btnA[0].w = 0x14;
        w->btnA[0].h = h;
        w->btnC[1] = w->btnC[0] = w->btnB[1] = w->btnB[0] = w->btnA[1] = w->btnA[0];
        w->btnB[0].x0 = 0xDC;
        w->btnB[0].y0 = 0x4F;
        w->btnB[1].x0 = 0xDC;
        w->btnB[1].y0 = 0x4F;
        w->btnC[0].x0 = 0xF0;
        w->btnC[0].y0 = 0x52;
        w->btnC[1].x0 = 0xF0;
        w->btnC[1].y0 = 0x52;
        SetDrawTPage(&w->tpage[0], 1, 0, 0xB8);
        w->tpage[1] = w->tpage[0];
        SetGeomOffset(0xA0, 0x78);
        Camera_Init();
        p->mode = 4;
        g_mode_flags |= 0x4100;
        g_mode_flags &= ~0x2000;
        g_mode_flags &= ~0x20;
        g_mode_flags &= ~1;
        p->flags &= ~0x10;
        p->flags &= ~8;
        p->flags |= 1;
        Player_ClearSecretModes(p);
        p->level = 500;
        p->piece |= 0x400;
        for (i = 0; i < 22; i++) {
            for (j = 0; j < 12; j++) {
                if (i == 0 || j == 0 || j == 11) {
                    p->field[i][j] = 1;
                } else {
                    p->field[i][j] = 0;
                }
            }
        }
        w->demo = (u16 *)RAM_PTR(0x80201000);
        while (File_Load((void *)RAM_PTR(0x80201000), "PLYDXXX.HEX") < 0) {
        }
        *(DemoData *)RAM_PTR(0x80200000) = g_demo_replay_pieces;
        File_Load(g_players[0].field, "MAPXX.DAT");
        p->next_piece = *(u8 *)RAM_PTR(0x80200000);
        Transition_Reset();
        Transition_Start(1, 0, 60);
    case 2:
        g_mode_flags_latched = g_mode_flags |= 1;
        Player_Update(p);
        Object_UpdateAll();
        Field_DrawAll();
        Demo_DrawInput();
        Ranking_Print(0x7C, 0x86, "GM CLASS PLAYER   ", 8);
        Ranking_Print(0x88, 0x9A, "MAXIMUM SPEED", 8);
        Ranking_Print(0x88, 0xA9, "DEMONSTRATION", 8);
        Ot_AddPrim(&g_db->ot[0x84], &w->back[g_db_index]);
        Ot_AddPrim(&g_db->ot[0x84], &w->frame[g_db_index]);
        Ot_AddPrim(&g_db->ot[0x84], &w->bgL[g_db_index]);
        Ot_AddPrim(&g_db->ot[0x84], &w->bgR[g_db_index]);
        if (g_cur_thread->work[2] > 0x50) {
            g_cur_thread->state[2]++;
            g_mode_flags &= ~1;
            g_pad_history[0].u.p[0] |= 0x80;
            g_cur_thread->work[2] = 0;
        } else {
            g_cur_thread->work[2]++;
        }
        break;
    case 3:
        if (++g_cur_thread->work[2] == 0x116C) {
            p->flags |= 8;
            g_cur_thread->state[2] = 0;
            g_cur_thread->work[3] = 0;
            g_cur_thread->work[2] = 0;
            g_mode_flags |= 1;
            g_cur_thread->state[1]++;
            SetDispMask(0);
            break;
        }
        if (g_cur_thread->work[2] == 0x1130) {
            Transition_Reset();
            Transition_Start(0, 0, 60);
        }
        if (p->phase >= 0x6E) {
            p->flags |= 8;
            g_mode_flags |= 1;
            g_cur_thread->state[2] = 0;
            g_cur_thread->work[3] = 0;
            g_cur_thread->work[2] = 0;
            g_cur_thread->state[1]++;
            SetDispMask(0);
            break;
        }
        if (!(g_mode_flags_latched & 1)) {
            key = *w->demo;
            w->demo++;
            g_pad_history[0].u.p[0] = key;
            g_pad_pressed[0] = key & ~g_pad_history[1].u.p[0];
            g_pad_changed[0] = g_pad_history[1].u.p[0] ^ key;
            g_cur_thread->work[4]++;
        } else {
            g_pad_history[0].u.p[0] = g_pad_history[1].u.p[0];
        }
        g_mode_flags_latched = g_mode_flags;
        Player_Update(p);
        Object_UpdateAll();
        Field_DrawAll();
        Demo_DrawInput();
        Ot_AddPrim(&g_db->ot[0x84], &w->back[g_db_index]);
        Ot_AddPrim(&g_db->ot[0x84], &w->frame[g_db_index]);
        Ot_AddPrim(&g_db->ot[0x84], &w->bgL[g_db_index]);
        Ot_AddPrim(&g_db->ot[0x84], &w->bgR[g_db_index]);
        Ranking_Print(0x7C, 0x86, "GM CLASS PLAYER   ", 8);
        Ranking_Print(0x88, 0x9A, "MAXIMUM SPEED", 8);
        Ranking_Print(0x88, 0xA9, "DEMONSTRATION", 8);
        break;
    }
}

s32 Attract_ShowRanking(void) {
    switch (g_cur_thread->state[2]) {
    case 0:
        Ranking_Init(1);
        Ranking_Init(2);
        Ranking_ResetAnim();
        g_cur_thread->work[2] = 60;
        g_cur_thread->work[3] = 0;
        g_cur_thread->state[2]++;
        Transition_Reset();
        Transition_Start(1, 0, 60);
        SetDispMask(1);
    case 1:
        if (--g_cur_thread->work[2] == 0) {
            g_cur_thread->work[2] = 60;
            g_cur_thread->state[2]++;
            Transition_Reset();
        }
        Ranking_DrawFrame();
        Background_Draw();
        break;
    case 2:
        if (Ranking_Update() == 0) {
            g_cur_thread->work[2] = 300;
            g_cur_thread->state[2]++;
        }
        break;
    case 3:
        if (--g_cur_thread->work[2] == 0) {
            g_cur_thread->work[2] = 60;
            g_cur_thread->state[2]++;
            Transition_Reset();
            Transition_Start(0, 0, 60);
        }
        Ranking_Draw();
        break;
    case 4:
        if (--g_cur_thread->work[2] != 0) {
            Ranking_Draw();
        } else {
            g_cur_thread->state[2] = 0;
            g_cur_thread->work[3] = 0;
            g_cur_thread->work[2] = 0;
            g_cur_thread->state[1]++;
            Transition_Reset();
            SetDispMask(0);
        }
        break;
    }
}

void Attract_PrintCountryText(void) {
    NameBuf buf[2];
    s16 i;
    s16 n;

    if (*(u8 *)HW_PTR(0x1FBFFFFE) & 2) {
        for (i = 0; i < 2; i++) {
            (buf + i)->name = ((RomName *)HW_PTR(0x1FBFFFC0))[i];
            buf[i].nul = 0;
            for (n = strlen(buf[i].name.s); n >= 0 && (u8)buf[i].name.s[n] <= ' '; n--) {
                buf[i].name.s[n] = 0;
            }
            Text_Print((s16)(160 - strlen(buf[i].name.s) * 4), (s16)(i * 12 + 0x90), buf[i].name.s, 9);
        }
    }
}
