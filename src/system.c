#include "game.h"
#include "gtemac.h"
#include "psyq.h"

PadSlot g_pad_history[4];

extern u16 g_pad_changed[2];
u16 g_pad_hold_frames[2];
extern u16 g_pad_repeat[2];
extern u16 g_vblank_ticks;
extern volatile u16 g_vblank_count;
void ZnBiosB60(void);
void Coin_Update(void);
s32 g_debug_switch_prev;
s32 g_debug_switch;
extern u16 g_debug_pads[4];
u32 ZnPadRead(s32 port);
typedef struct {
    POLY_F4 f4[4];
    s16 count;
    s16 top;
    s16 hit;
} Flash;
typedef struct {
    u8 active;
    u8 type;
    s16 timer;
    s16 count;
    s16 col;
    u8 step;
    u8 pad_09[3];
    union {
        Flash w;
        TaskWork pad;
    } u;
    PlayerState *player;
} PlayerTask;
TASK_LAYOUT(PlayerTask, player);
void Field_ClearItemBlocks(PlayerState *p);
s32 ItemTask_ShouldStop(PlayerTask *task);
s32 Item_IsAttackActive(PlayerState *p);
s32 Item_IsViewAttackActive(PlayerState *p);
void ItemTask_End(PlayerTask *task);
u8 g_attract_unused_a;
u8 g_attract_unused_b;
void SetDispMask(s32);
void Country_ReadDebugFlag(void);
void Country_ReadRegion(void);
void ZnCoinOutSet2(s32);
void ZnCoinOutClear2(s32);
void Text_LoadFont(void);
void Text_LoadLargeFont(void);
void Transition_Reset(void);
void Tex_LoadAll(void);
void Ranking_Init(s32);
void Hud_ThreadMain(void);
void Attract_ThreadMain(void);
void Thread_Exec(void (*)(void));
#define COIN_FLAGS (*(volatile u8 *)&g_coin.flags)
#define SET_SCREEN(w, cx)                                                  \
    DrawSync(0);                                                      \
    GsInitGraph(w, 0xF0, 0, 0, 0);                                       \
    SetGeomOffset(cx, 0x80);                                               \
    SetDefDrawEnv(&DB_BUF[0].draw, 0, 0, w, 0xF0);             \
    SetDefDispEnv(&DB_BUF[0].disp, 0, 0xF0, w, 0xF0);          \
    SetDefDrawEnv(&DB_BUF[1].draw, 0, 0xF0, w, 0xF0);          \
    SetDefDispEnv(&DB_BUF[1].disp, 0, 0, w, 0xF0);             \
    DB_BUF[0].draw.isbg = DB_BUF[1].draw.isbg = 1; \
    DB_BUF[0].draw.dtd = DB_BUF[1].draw.dtd = 1
typedef struct {
    u16 x;
    u8 y;
    u8 attr;
    char *str;
} TextEntry;
typedef struct {
    u16 x;
    u8 y;
    u8 attr;
    char *str;
} SpawnEntry;
s32 ZnEepromRead(u32 *, s32, s32);
extern s32 g_play_count;
extern s32 g_vs_play_time;
extern s32 g_vs_play_count;
extern s32 g_play_time;
typedef struct {
    char s[5];
} Str5;
s32 ZnEepromWrite(void *buf, s32 size, s32 addr);
void Ranking_Save(void);

void Thread_TickTimers(void);
void Debug_PauseLoop(void);
u32 Input_ReadPads(void);
void Boot_DrawRegionScreen(void);
void Boot_DrawWarning(void);
void Eeprom_Load(void);
void Eeprom_LoadRandomSeed(void);
void Stats_Load(void);
void Coin_LoadCounters(void);
void Eeprom_Format(void);

u16 g_pad_bit_map[] = {
    0, 0x1000, 0x4000, 0x5000, 0x8000, 0x9000, 0xC000, 0xD000, 0x2000, 0x3000, 0x6000, 0x7000,
    0xA000, 0xB000, 0xE000, 0xF000, 0, 0x0080, 0x0010, 0x0090, 8, 0x0088, 0x0018, 0x0098, 0, 0x0040,
    0x0020, 0x0060, 2, 0x0042, 0x0022, 0x0062,
};

u8 g_credit_pool_map[2][4] = { { 0, 0, 0, 0 }, { 0, 1, 0, 0 } };

void VBlank_Handler(void) {
    PadSlot *p;
    PadSlot *q;

    p = &g_pad_history[3];
    p[0].u.raw = p[-1].u.raw;
    p[-1].u.raw = p[-2].u.raw;
    p[-2].u.raw = p[-3].u.raw;
    p[-3].u.raw = Input_ReadPads() & 0xF9FAF9FA;
    q = p - 3;

    g_pad_pressed[0] = ~q[1].u.p[0] & p[-3].u.p[0];
    g_pad_pressed[1] = ~q[1].u.p[1] & q[0].u.p[1];
    g_pad_changed[0] = q[1].u.p[0] ^ p[-3].u.p[0];
    g_pad_changed[1] = q[1].u.p[1] ^ q[0].u.p[1];

    if (p[-3].u.p[0] == q[1].u.p[0]) {
        g_pad_hold_frames[0]++;
    } else {
        g_pad_hold_frames[0] = 0;
    }
    if (g_pad_hold_frames[0] == 0 || g_pad_hold_frames[0] >= 21) {
        g_pad_repeat[0] = g_pad_history[0].u.p[0];
    } else {
        g_pad_repeat[0] = 0;
    }

    if (g_pad_history[0].u.p[1] == g_pad_history[1].u.p[1]) {
        g_pad_hold_frames[1]++;
    } else {
        g_pad_hold_frames[1] = 0;
    }
    if (g_pad_hold_frames[1] == 0 || g_pad_hold_frames[1] >= 21) {
        g_pad_repeat[1] = g_pad_history[0].u.p[1];
    } else {
        g_pad_repeat[1] = 0;
    }

    g_vblank_ticks++;
    if (g_vblank_ticks == 0) {
        ZnBiosB60();
    }
    Coin_Update();
    g_vblank_count++;
    if (g_vblank_count == 0) {
    }
    Thread_TickTimers();
}

void Thread_TickTimers(void) {
    Thread *t;
    for (t = THREADS; t < &THREADS[3]; t++) {
        if (t->flags == 1) {
            if (--t->timer == 0) {
                t->flags = 2;
            }
        }
    }
}

void Display_Flip(void) {
    DB *prev;

    if (g_pause_state == 2) {
        g_pause_state = 1;
    }
    if (g_debug_flags & 4) {
        g_pause_state = 1;
    }
    if (g_pause_state) {
        Debug_PauseLoop();
        return;
    }
    prev = g_db;
    g_db_index ^= 1;
    g_db = &DB_BUF[g_db_index];
    PutDispEnv(&g_db->disp);
    PutDrawEnv(&g_db->draw);
    DrawOTag(&prev->ot[0x419]);
    ClearOTagR(g_db->ot, 0x41A);
}

void Debug_PauseLoop(void) {
    DB *prev;

    prev = g_db;
    g_db_index ^= 1;
    g_db = &DB_BUF[g_db_index];
    while (g_pause_state == 1) {
        if (g_pad_pressed[0] & 0x800) {
            g_pad_pressed[1] = 0;
            g_pad_history[0].u.p[1] = 0;
            g_pad_pressed[0] = 0;
            g_pad_history[0].u.p[0] = 0;
            g_pause_state = 2;
        }
        if (!(g_debug_flags & 4)) {
            g_pause_state = 0;
        }
        PutDispEnv(&g_db->disp);
        PutDrawEnv(&g_db->draw);
        DrawOTag(&prev->ot[0x419]);
        ClearOTagR(g_db->ot, 0x41A);
        DrawSync(0);
        VSync(0);
    }
}

u32 Input_ReadPads(void) {
    u16 p1;
    u16 p2;
    u32 b1;
    u32 b2;
    u32 test;
    u32 jamma;
    u32 j1;
    u32 j2;
    u32 res;
    s32 sw;

    p1 = ZnPadRead(1);
    p2 = ZnPadRead(2);
    b1 = (ZnPadRead(3) >> 4) & 7;
    b2 = (ZnPadRead(4) >> 4) & 7;
    test = ZnSystemRead();
    jamma = (~*(u16 *)HW_PTR(0x1FB40010) & 0x37) | ((s32)(~*(s16 *)HW_PTR(0x1FB40020) & 0x4000) >> 8);
    j1 = jamma & 7;
    j2 = jamma >> 4;
    res = (g_pad_bit_map[p2 & 0xF] | (g_pad_bit_map + 16)[(p2 >> 4) & 7]) | (g_pad_bit_map + 24)[b2 | j2] | ((p2 << 2) & 0x800) | ((test << 8) & 0x100);
    res <<= 16;
    res |= (g_pad_bit_map[p1 & 0xF] | (g_pad_bit_map + 16)[(p1 >> 4) & 7]) | (g_pad_bit_map + 24)[b1 | j1] | ((p1 << 2) & 0x800) | ((test << 8) & 0x100);
    g_debug_pads[3] = 0;
    g_debug_pads[2] = 0;
    g_debug_pads[1] = 0;
    g_debug_pads[0] = 0;
    if (g_debug_flags & 0xA) {
        sw = ZnSystemRead();
        g_debug_switch = sw;
        if (~g_debug_switch_prev & sw & 0x20) {
            g_debug_flags ^= 4;
        }
        g_debug_switch_prev = sw;
    }
    return res;
}

void Item_DelFieldUp(PlayerTask *task) {
    PlayerState *p = task->player;
    PlayerState *other = p->other;
    Flash *w = &task->u.w;
    POLY_F4 *f;
    POLY_F4 *f2;
    s32 i;
    s32 k;
    s32 z0;
    s32 z1;

    if (ItemTask_ShouldStop(task) != 0) {
        return;
    }

    switch (task->step) {
    case 0:
        w->hit = 0;
        task->step++;
        break;
    case 1:
        Field_ClearItemBlocks(p);
        if (!(p->flags & 0x20) && p->active_item == 0) {
            if (Item_IsViewAttackActive(other)) {
                w->hit = 1;
            }
            if (Item_IsAttackActive(other)) {
                p->flags |= 0x2000000;
            } else {
                p->active_item = 4;
                p->flags |= 0x2000;
                if (w->hit == 0) {
                    p->flags |= 8;
                    task->step += 2;
                } else {
                    task->step++;
                }
            }
        }
        break;
    case 2:
        if (p->phase == 100) {
            p->flags |= 8;
            task->step++;
        }
        break;
    case 3:
        p->flags &= ~0x2000000;
        w->count = 0;
        for (i = 1; i < 21; i++) {
            for (k = 1; k < 11; k++) {
                if (p->field[i][k] & 0xF) {
                    w->count = i;
                }
            }
        }
        w->top = w->count / 2;
        w->count -= w->top;
        w->top++;
        task->count = 60;
        task->col = 1;
        for (k = 1; k < 11; k++) {
            p->field[21][k] = 0;
        }
        if (w->count <= 0) {
            task->step = 7;
            break;
        }
        for (i = 0; i < 4; i++) {
            SetLineF3(&w->f4[i]);
            if (i & 1) {
                w->f4[i].r0 = 250;
                w->f4[i].g0 = 250;
                w->f4[i].b0 = 250;
            } else {
                w->f4[i].r0 = 0;
                w->f4[i].g0 = 0;
                w->f4[i].b0 = 250;
            }
        }
        task->step++;
        break;
    case 4:
        SetRotMatrix(&p->mat);
        SetTransMatrix(&p->mat);
        g_scratch_svec += 0;
        k = g_db_index;
        g_scratch_svec->vz = 5;
        g_scratch_svec->vy = w->top * 14;
        g_scratch_svec->vx = -70;
        gte_ldv0(g_scratch_svec);
        gte_rtps();
        f = &w->f4[k];
        gte_stsxy(&f->x0);
        f2 = &w->f4[k + 2];
        gte_stsxy(&f2->x2);
        gte_stszotz(&z0);
        g_scratch_svec->vx = 70;
        gte_ldv0(g_scratch_svec);
        gte_rtps();
        gte_stsxy(&f->x1);
        g_scratch_svec->vy += w->count * 14;
        gte_ldv0(g_scratch_svec);
        gte_rtps();
        gte_stsxy(&f->x2);
        gte_stsxy(&f2->x0);
        gte_stszotz(&z1);
        g_scratch_svec->vx = -70;
        gte_ldv0(g_scratch_svec);
        gte_rtps();
        gte_stsxy(&f2->x1);
        z1 = (z1 + z0) / 2;
        AddPrim(&g_db->ot[z1 / 4], f);
        AddPrim(&g_db->ot[z1 / 4], f2);
        if (task->count < 40 && (task->count & 1)) {
            if (task->col == 1) {
                Sound_Play(0, 16, -1);
            }
            z0 = task->col;
            for (k = w->top + w->count - 1; k >= w->top; k--) {
                if ((u32)(z0 - 1) < 10 && (p->field[k][z0] & 0xF)) {
                    p->field[k][z0] = (p->field[k][z0] & ~0xF0) | 0x10;
                }
                if ((u32)(z0 - 4) < 10 && (p->field[k][z0 - 3] & 0xF)) {
                    p->field[k][z0 - 3] = 0;
                }
                if (k & 1) {
                    z0--;
                }
            }
            task->col++;
        }
        if (--task->count < -19) {
            task->step++;
        }
        break;
    case 5:
        task->step++;
        for (i = w->count; i != 0; i--) {
            for (k = 1; k < 11; k++) {
                p->field[i + w->top - 1][k] = 0;
            }
        }
        task->timer = 50;
        break;
    case 6:
        if (--task->timer == 0) {
            task->step++;
        }
        break;
    case 7:
        p->flags &= ~8;
        w->hit = 0;
        p->active_item = 0;
        ItemTask_End(task);
        break;
    }
}

TextEntry g_region_title_japan[] = {
    { 98, 80, 0x00, " T E T R I S   T H E   G R A N D  M A S T E R " },
    { 193, 104, 0x00, "    9 8 0 7 1 0    " },
    { 194, 128, 0x00, "     J A P A N     " },
    { 0xFFFF, 0, 0x00, NULL },
};

TextEntry g_region_title_japan_pub[] = {
    { 98, 80, 0x00, " T E T R I S   T H E   G R A N D  M A S T E R " },
    { 193, 104, 0x00, "    9 8 0 7 1 0    " },
    { 194, 128, 0x00, "     J A P A N     " },
    { 193, 144, 0x00, "   P U B   V E R   " },
    { 0xFFFF, 0, 0x00, NULL },
};

SpawnEntry g_region_warning_japan[] = {
    { 104, 32, 0x00, "                WARNING                    " },
    { 104, 64, 0x00, "This game is for use in Japan only.        " },
    { 104, 80, 0x00, "Sales, export or operation outside this    " },
    { 104, 96, 0x00, "country may be construed as copyright      " },
    { 104, 112, 0x00, "and trademark infringement and is strictly " },
    { 104, 128, 0x00, "prohibited.                                " },
    { 104, 144, 0x00, "Violators are subject to severe penalties  " },
    { 104, 160, 0x00, "and will be prosecuted to the full extent  " },
    { 104, 176, 0x00, "of the law.                                " },
    { 0xFFFF, 0, 0x00, NULL },
};

TextEntry g_region_title_usa[] = {
    { 98, 80, 0x02, " T E T R I S   T H E   G R A N D  M A S T E R " },
    { 193, 104, 0x02, "    9 8 0 7 1 0    " },
    { 196, 128, 0x02, "       U S A       " },
    { 0xFFFF, 0, 0x00, NULL },
};

TextEntry g_region_title_usa_pub[] = {
    { 98, 80, 0x02, " T E T R I S   T H E   G R A N D  M A S T E R " },
    { 193, 104, 0x02, "    9 8 0 7 1 0    " },
    { 196, 128, 0x02, "       U S A       " },
    { 193, 144, 0x02, "   P U B   V E R   " },
    { 0xFFFF, 0, 0x00, NULL },
};

SpawnEntry g_region_warning_usa[] = {
    { 104, 32, 0x02, "                WARNING                   " },
    { 104, 64, 0x02, "This game is for use in the United States " },
    { 104, 80, 0x02, "of America and Canada only.               " },
    { 104, 96, 0x02, "Sales, export or operation outside these  " },
    { 104, 112, 0x02, "countries may be construed as copyright   " },
    { 104, 128, 0x02, "and trademark infringement and is strictly" },
    { 104, 144, 0x02, "prohibited.                               " },
    { 104, 160, 0x02, "Violators are subject to severe penalties " },
    { 104, 176, 0x02, "and will be prosecuted to the full extent " },
    { 104, 192, 0x02, "of the law.                               " },
    { 0xFFFF, 0, 0x00, NULL },
};

TextEntry g_region_title_asia[] = {
    { 98, 80, 0x01, " T E T R I S   T H E   G R A N D  M A S T E R " },
    { 193, 104, 0x01, "    9 8 0 7 1 0    " },
    { 195, 128, 0x01, "      A S I A      " },
    { 0xFFFF, 0, 0x00, NULL },
};

SpawnEntry g_region_warning_asia[] = {
    { 104, 32, 0x01, "                WARNING                   " },
    { 104, 64, 0x01, "This game is for use in the south-east    " },
    { 104, 80, 0x01, "Asian countries only.                     " },
    { 104, 96, 0x01, "Sales, export or operation outside these  " },
    { 104, 112, 0x01, "countries may be construed as copyright   " },
    { 104, 128, 0x01, "and trademark infringement and is strictly" },
    { 104, 144, 0x01, "prohibited.                               " },
    { 104, 160, 0x01, "Violators are subject to severe penalties" },
    { 104, 176, 0x01, "and will be prosecuted to the full extent " },
    { 104, 192, 0x01, "of the law.                               " },
    { 0xFFFF, 0, 0x00, NULL },
};

TextEntry g_region_title_euro[] = {
    { 98, 80, 0x04, " T E T R I S   T H E   G R A N D  M A S T E R " },
    { 193, 104, 0x04, "    9 8 0 7 1 0    " },
    { 195, 128, 0x04, "      E U R O      " },
    { 0xFFFF, 0, 0x00, NULL },
};

SpawnEntry g_region_warning_euro[] = {
    { 104, 32, 0x04, "                WARNING                    " },
    { 104, 64, 0x04, "This game is for use in all countries      " },
    { 104, 80, 0x04, "excluding the Western Hemisphere countries," },
    { 104, 96, 0x04, "Japan and south-east Asian countries.      " },
    { 104, 112, 0x04, "Sales, export or operation outside these   " },
    { 104, 128, 0x04, "countries may be construed as copyright    " },
    { 104, 144, 0x04, "and trademark infringement and is strictly " },
    { 104, 160, 0x04, "prohibited.                                " },
    { 104, 176, 0x04, "Violators are subject to severe penalties  " },
    { 104, 192, 0x04, "and will be prosecuted to the full extent  " },
    { 104, 208, 0x04, "of the law.                                " },
    { 0xFFFF, 0, 0x00, NULL },
};

TextEntry g_region_title_hispanic[] = {
    { 98, 80, 0x06, " T E T R I S   T H E   G R A N D  M A S T E R " },
    { 193, 104, 0x06, "    9 8 0 7 1 0    " },
    { 191, 128, 0x06, "  H I S P A N I C  " },
    { 0xFFFF, 0, 0x00, NULL },
};

SpawnEntry g_region_warning_hispanic[] = {
    { 104, 32, 0x06, "                WARNING                 " },
    { 72, 64, 0x06, "This game is for use in the Western Hemisphere" },
    { 72, 80, 0x06, "countries except the United States of America," },
    { 72, 96, 0x06, "Canada, and the Federative Republic of Brazil." },
    { 72, 112, 0x06, "Sales, export or operation outside these      " },
    { 72, 128, 0x06, "countries may be construed as copyright and   " },
    { 72, 144, 0x06, "trademark infringement and is strictly        " },
    { 72, 160, 0x06, "prohibited.                                   " },
    { 72, 176, 0x06, "Violators are subject to severe penalties and " },
    { 72, 192, 0x06, "will be prosecuted to the full extent of the  " },
    { 72, 208, 0x06, "law.                                          " },
    { 0xFFFF, 0, 0x00, NULL },
};

TextEntry g_region_title_brazil[] = {
    { 98, 80, 0x03, " T E T R I S   T H E   G R A N D  M A S T E R " },
    { 193, 104, 0x03, "    9 8 0 7 1 0    " },
    { 193, 128, 0x03, "    B R A Z I L    " },
    { 0xFFFF, 0, 0x00, NULL },
};

SpawnEntry g_region_warning_brazil[] = {
    { 104, 32, 0x03, "                WARNING                   " },
    { 104, 64, 0x03, "This game is for use in the Federative    " },
    { 104, 80, 0x03, "Republic of Brazil only.                  " },
    { 104, 96, 0x03, "Sales, export or operation outside this   " },
    { 104, 112, 0x03, "country may be construed as copyright and " },
    { 104, 128, 0x03, "trademark infringement and is strictly    " },
    { 104, 144, 0x03, "prohibited.                               " },
    { 104, 160, 0x03, "Violators are subject to severe penalties " },
    { 104, 176, 0x03, "and will be prosecuted to the full extent " },
    { 104, 192, 0x03, "of the law.                               " },
    { 0xFFFF, 0, 0x00, NULL },
};

TextEntry g_region_title_nigata[] = {
    { 98, 80, 0x04, " T E T R I S   T H E   G R A N D  M A S T E R " },
    { 193, 104, 0x04, "    9 8 0 7 1 0    " },
    { 193, 128, 0x04, "    N I G A T A    " },
    { 0xFFFF, 0, 0x00, NULL },
};

SpawnEntry g_region_warning_nigata[] = {
    { 104, 32, 0x04, "                WARNING                    " },
    { 104, 64, 0x04, "This game is for use in all countries      " },
    { 104, 80, 0x04, "excluding the Western Hemisphere countries," },
    { 104, 96, 0x04, "Japan and south-east Asian countries.      " },
    { 104, 112, 0x04, "Sales, export or operation outside this    " },
    { 104, 128, 0x04, "country may be construed as copyright      " },
    { 104, 144, 0x04, "and trademark infringement and is strictly " },
    { 104, 160, 0x04, "prohibited.                                " },
    { 104, 176, 0x04, "Violators are subject to severe penalties  " },
    { 104, 192, 0x04, "and will be prosecuted to the full extent  " },
    { 104, 208, 0x04, "of the law.                                " },
    { 0xFFFF, 0, 0x00, NULL },
};

TextEntry g_region_title_odawara[] = {
    { 98, 80, 0x04, " T E T R I S   T H E   G R A N D  M A S T E R " },
    { 193, 104, 0x04, "    9 8 0 7 1 0    " },
    { 192, 128, 0x04, "   O D A W A R A   " },
    { 0xFFFF, 0, 0x00, NULL },
};

SpawnEntry g_region_warning_odawara[] = {
    { 104, 32, 0x04, "                WARNING                    " },
    { 104, 64, 0x04, "This game is for use in all countries      " },
    { 104, 80, 0x04, "excluding the Western Hemisphere countries," },
    { 104, 96, 0x04, "Japan and south-east Asian countries.      " },
    { 104, 112, 0x04, "Sales, export or operation outside this    " },
    { 104, 128, 0x04, "country may be construed as copyright      " },
    { 104, 144, 0x04, "and trademark infringement and is strictly " },
    { 104, 160, 0x04, "prohibited.                                " },
    { 104, 176, 0x04, "Violators are subject to severe penalties  " },
    { 104, 192, 0x04, "and will be prosecuted to the full extent  " },
    { 104, 208, 0x04, "of the law.                                " },
    { 0xFFFF, 0, 0x00, NULL },
};

TextEntry *g_region_titles[10] = {
    g_region_title_japan, g_region_title_usa, g_region_title_asia, g_region_title_euro, g_region_title_hispanic,
    g_region_title_brazil, g_region_title_nigata, g_region_title_odawara, g_region_title_japan_pub, g_region_title_usa_pub,
};

SpawnEntry *g_region_warnings[8] = {
    g_region_warning_japan, g_region_warning_usa, g_region_warning_asia, g_region_warning_euro, g_region_warning_hispanic, g_region_warning_brazil, g_region_warning_nigata, g_region_warning_odawara,
};

void Coin_ThreadMain(void) {
    s32 i;
    u32 sel;

    SetDispMask(0);
    g_cur_thread->state[0] = 0;
    while (1) {
        Rng_NextLcg();
        switch (g_cur_thread->state[0]) {
        case 0:
            Country_ReadDebugFlag();
            if ((g_debug_flags & 1) && (g_pad_history[0].u.p[1] & 0x80)) {
                g_debug_flags |= 0x10;
            } else {
                g_debug_flags &= ~0x10;
            }
            if ((g_debug_flags & 1) && (g_pad_history[0].u.p[0] & 0x80)) {
                g_debug_flags |= 8;
            } else {
                g_debug_flags &= ~8;
            }
            g_coin.flags = g_coin.service_state = g_coin.state.both = g_coin.coins[0] =
                g_coin.coins[1] = g_coin.credits[0] = g_coin.credits[1] =
                    g_coin.timer.both = 0;
            Country_ReadRegion();
            g_system_settings = 0xE0;
            g_game_settings = 0;
            Eeprom_Load();
            sel = g_system_settings;
            g_sys.credit_pool[0] = g_credit_pool_map[0][(sel >> 8) & 3];
            g_sys.credit_pool[1] = g_credit_pool_map[1][(sel >> 8) & 3];
            if ((sel & 0x1F) == 0x11) {
                g_coin.flags = COIN_FLAGS | 3;
                ZnCoinOutClear2(2);
                ZnCoinOutClear2(0x20);
            } else if (((sel >> 8) & 3) == 2) {
                g_coin.flags = COIN_FLAGS | 2;
                ZnCoinOutSet2(2);
                ZnCoinOutClear2(0x20);
            } else {
                ZnCoinOutSet2(2);
                ZnCoinOutSet2(0x20);
            }
            Music_Queue(((g_system_settings & 0x80) >> 7) ? 0x3001 : 0x3000);
            g_sys.test_mode = 0;
            g_sys.attract = 1;
            g_sys.hud_hidden = 0;
            g_mode_flags = 0x800;
            g_mode_flags_latched = 0x800;
            g_sys.ranking_after_game = 0;
            g_scene.unused_14 = 0;
            g_attract_unused_a = 0;
            *(s32 *)&g_scene = 0;
            g_attract_unused_b = 0;
            Text_LoadFont();
            Text_LoadLargeFont();
            Transition_Reset();
            g_cur_thread->state[0]++;
            setRGB0(&DB_BUF[0].draw, 0, 0, 0);
            setRGB0(&DB_BUF[1].draw, 0, 0, 0);
            break;
        case 1:
            setRGB0(&DB_BUF[0].draw, 0, 0, 0);
            setRGB0(&DB_BUF[1].draw, 0, 0, 0);
            g_cur_thread->state[0]++;
            g_cur_thread->work[0] = 0xF0;
            Eeprom_LoadRandomSeed();
            for (i = 1; i < 8; i++) {
                g_cur_thread->state[i] = 0;
                g_cur_thread->work[i] = 0;
            }
            g_cur_thread->work[1] = 0xB4;
            break;
        case 2:
            switch (g_cur_thread->state[1]) {
            case 0:
                g_cur_thread->state[1]++;
                SET_SCREEN(0x200, 0x100);
                break;
            case 1:
            case 2:
            case 3:
                g_cur_thread->state[1]++;
                break;
            case 4:
                g_cur_thread->state[1] = 10;
                SetDispMask(1);
                break;
            case 10:
                Boot_DrawRegionScreen();
                if (g_pad_pressed[0] | g_pad_pressed[1]) {
                    g_cur_thread->work[1] = 0xB4;
                    g_cur_thread->state[1]++;
                } else if (--g_cur_thread->work[1] == 0) {
                    g_cur_thread->work[1] = 0xB4;
                    g_cur_thread->state[1]++;
                }
                break;
            case 11:
                Boot_DrawWarning();
                if (g_pad_pressed[0] | g_pad_pressed[1]) {
                    g_cur_thread->state[1] = 0;
                    g_cur_thread->work[1] = 0;
                    g_cur_thread->state[0]++;
                    SET_SCREEN(0x140, 0xA0);
                } else if (--g_cur_thread->work[1] == 0) {
                    g_cur_thread->state[1] = 0;
                    g_cur_thread->work[1] = 0;
                    g_cur_thread->state[0]++;
                    SET_SCREEN(0x140, 0xA0);
                }
                break;
            }
            break;
        case 3:
            Stats_Load();
            Tex_LoadAll();
            Ranking_Init(0);
            Ranking_Init(2);
            setRGB0(&DB_BUF[0].draw, 0, 0, 0);
            setRGB0(&DB_BUF[1].draw, 0, 0, 0);
            g_sys.hud_hidden = 1;
            g_cur_thread->state[0] = 0;
            Thread_Start(1, Hud_ThreadMain);
            Thread_Exec(Attract_ThreadMain);
            break;
        }
        Thread_Wait(1);
    }
}

void Boot_DrawRegionScreen(void) {
    TextEntry *e;

    e = g_region_titles[g_sys.region];
    if (*(u8 *)HW_PTR(0x1FBFFFFE) & 1) {
        e = g_region_titles[g_sys.region + 8];
    }
    while (e->x != 0xFFFF) {
        Text_Print(e->x, e->y, e->str, e->attr & 0xF);
        e++;
    }
}

void Boot_DrawWarning(void) {
    SpawnEntry *e;

    for (e = g_region_warnings[g_sys.region]; e->x != 0xFFFF; e++) {
        Text_Print((u16)e->x, (u8)e->y, e->str, e->attr & 0xF);
    }
}

void Settings_Reset(void) {
    if (g_sys.region == 1 || g_sys.region == 3) {
        g_system_settings = 0xE9;
    } else {
        g_system_settings = 0xE0;
    }
    g_game_settings = 0;
    Eeprom_Format();
}

void Eeprom_ReadAll(void) {
    u32 *buf = (u32 *)HW_PTR(0x1F800000);
    s32 i;
    g_sys.eeprom_busy = 1;
    for (i = 0; i < 0x200; i++) {
        ZnEepromRead(buf, 4, i * 4);
    }
    g_sys.eeprom_busy = 0;
}

static inline void Settings_ResetInline(void) {
    if (g_sys.region == 1 || g_sys.region == 3) {
        g_system_settings = 0xE9;
    } else {
        g_system_settings = 0xE0;
    }
    g_game_settings = 0;
    Eeprom_Format();
}

void Eeprom_Load(void) {
    u32 i;
    s32 *buf;
    char *id;

    i = 0;
    buf = (s32 *)HW_PTR(0x1F800000);
    g_sys.eeprom_busy = 1;
    while (1) {
        id = (char *)&buf[14];
        ZnEepromRead(id, 8, 0);
        if (strncmp(id, (char *)&buf[15], 4) == 0) {
            if (strncmp(id, (char *)HW_PTR(0x1FBFFFF8), 4) != 0) {
                Settings_ResetInline();
            }
            break;
        }
        if (++i >= 100) {
            Settings_ResetInline();
            break;
        }
    }

    i = 0;
    while (1) {
        ZnEepromRead(&((s16 *)buf)[0], 4, 8);
        if (((s16 *)buf)[0] == ((s16 *)buf)[1]) {
            g_system_settings = ((s16 *)buf)[0];
            break;
        }
        if (++i >= 100) {
            g_system_settings = 0xE0;
            break;
        }
    }

    i = 0;
    while (1) {
        ZnEepromRead(&((s16 *)buf)[2], 4, 0xC);
        if ((u16)((s16 *)buf)[2] == (u16)((s16 *)buf)[3]) {
            g_game_settings = ((s16 *)buf)[2];
            break;
        }
        if (++i >= 100) {
            g_game_settings = 0;
            break;
        }
    }

    i = 0;
    while (1) {
        ZnEepromRead(&buf[8], 8, 0x30);
        if (buf[8] == buf[9]) {
            g_random_seed = buf[8];
            break;
        }
        if (++i >= 100) {
            g_random_seed = rand();
            break;
        }
    }

    i = 0;
    while (1) {
        ZnEepromRead(&buf[10], 8, 0x40);
        if (buf[10] == buf[11]) {
            g_play_count = buf[10];
            break;
        }
        if (++i >= 100) {
            g_play_count = 0;
            break;
        }
    }

    i = 0;
    while (1) {
        ZnEepromRead(&buf[12], 8, 0x38);
        if (buf[12] == buf[13]) {
            g_play_time = buf[12];
            break;
        }
        if (++i >= 100) {
            g_play_time = 0;
            break;
        }
    }

    i = 0;
    while (1) {
        ZnEepromRead(&buf[10], 8, 0x50);
        if (buf[10] == buf[11]) {
            g_vs_play_count = buf[10];
            break;
        }
        if (++i >= 100) {
            g_vs_play_count = 0;
            break;
        }
    }

    i = 0;
    while (1) {
        ZnEepromRead(&buf[12], 8, 0x48);
        if (buf[12] == buf[13]) {
            g_vs_play_time = buf[12];
            break;
        }
        if (++i >= 100) {
            g_vs_play_time = 0;
            break;
        }
    }

    Coin_LoadCounters();
    g_sys.eeprom_busy = 0;
}

void Eeprom_LoadRandomSeed(void) {
    u32 retry = 0;
    u32 *buf = (u32 *)HW_PTR(0x1F800000);

    g_sys.eeprom_busy = 1;
    for (;;) {
        ZnEepromRead(buf, 8, 0x30);
        if (buf[0] == buf[1]) {
            g_random_seed = buf[0];
            break;
        }
        if (++retry >= 100) {
            g_random_seed = rand();
            break;
        }
    }
    g_sys.eeprom_busy = 0;
}

void Stats_Load(void) {
    u32 i;
    s32 *buf;

    i = 0;
    buf = (s32 *)HW_PTR(0x1F800000);
    g_sys.eeprom_busy = 1;
    while (1) {
        ZnEepromRead(&buf[0], 8, 0x40);
        if (buf[0] == buf[1]) {
            g_play_count = buf[0];
            break;
        }
        if (++i >= 100) {
            g_play_count = 0;
            break;
        }
    }

    i = 0;
    while (1) {
        ZnEepromRead(&buf[2], 8, 0x38);
        if (buf[2] == buf[3]) {
            g_play_time = buf[2];
            break;
        }
        if (++i >= 100) {
            g_play_time = 0;
            break;
        }
    }

    i = 0;
    while (1) {
        ZnEepromRead(&buf[0], 8, 0x50);
        if (buf[0] == buf[1]) {
            g_vs_play_count = buf[0];
            break;
        }
        if (++i >= 100) {
            g_vs_play_count = 0;
            break;
        }
    }

    i = 0;
    while (1) {
        ZnEepromRead(&buf[2], 8, 0x48);
        if (buf[2] == buf[3]) {
            g_vs_play_time = buf[2];
            break;
        }
        if (++i >= 100) {
            g_vs_play_time = 0;
            break;
        }
    }

    Coin_LoadCounters();
    g_sys.eeprom_busy = 0;
}

void Coin_LoadCounters(void) {
    u32 i;
    s32 *buf;

    i = 0;
    buf = (s32 *)HW_PTR(0x1F800000);
    g_sys.eeprom_busy = 1;
    while (1) {
        ZnEepromRead(&buf[0], 8, 0x10);
        if (buf[0] == buf[1]) {
            g_coin.coin_counter = buf[0];
            break;
        }
        if (++i >= 10) {
            g_coin.coin_counter = 0;
            break;
        }
    }

    i = 0;
    while (1) {
        ZnEepromRead(&buf[2], 8, 0x18);
        if (buf[2] == buf[3]) {
            g_coin.service_counter = buf[2];
            break;
        }
        if (++i >= 10) {
            g_coin.service_counter = 0;
            break;
        }
    }

    i = 0;
    while (1) {
        ZnEepromRead(&buf[4], 8, 0x20);
        if (buf[4] == buf[5]) {
            g_coin.freeplay_counter = buf[4];
            break;
        }
        if (++i >= 10) {
            g_coin.freeplay_counter = 0;
            break;
        }
    }

    g_sys.eeprom_busy = 0;
}

void Coin_Reset(void) {
    g_coin.flags = g_coin.service_state = g_coin.state.both = g_coin.coins[0] =
        g_coin.coins[1] = g_coin.credits[0] = g_coin.credits[1] = g_coin.meter_state =
            g_coin.meter_timer = g_coin.meter_pending = g_coin.timer.both = 0;
}

void Eeprom_Format(void) {
    s32 zero;
    s32 i;
    s32 retry;
    char *buf;

    buf = (char *)HW_PTR(0x1F800200);
    g_sys.eeprom_busy = 1;
    zero = 0;
    for (i = 0; i < 0x200; i++) {
        retry = 0;
        while (1) {
            if (ZnEepromWrite(&zero, 4, i * 4) == 4) {
                break;
            }
            if (++retry >= 10) {
                return;
            }
        }
    }
    strcpy(buf, (char *)HW_PTR(0x1FBFFFF8));
    retry = 0;
    while (1) {
        if (ZnEepromWrite(buf, 4, 0) == 4) {
            break;
        }
        if (++retry >= 10) {
            return;
        }
    }
    retry = 0;
    while (1) {
        if (ZnEepromWrite(buf, 4, 4) == 4) {
            break;
        }
        if (++retry >= 10) {
            return;
        }
    }
    retry = 0;
    while (1) {
        if (ZnEepromWrite(&g_system_settings, 2, 8) == 2) {
            break;
        }
        if (++retry >= 10) {
            *(Str5 *)buf = *(Str5 *)"NGNG";
            ZnEepromWrite(buf, 4, 0);
            return;
        }
    }
    retry = 0;
    while (1) {
        if (ZnEepromWrite(&g_system_settings, 2, 0xA) == 2) {
            break;
        }
        if (++retry >= 10) {
            *(Str5 *)buf = *(Str5 *)"NGNG";
            ZnEepromWrite(buf, 4, 0);
            return;
        }
    }
    retry = 0;
    while (1) {
        if (ZnEepromWrite(&g_game_settings, 2, 0xC) == 2) {
            break;
        }
        if (++retry >= 10) {
            *(Str5 *)buf = *(Str5 *)"NGNG";
            ZnEepromWrite(buf, 4, 0);
            return;
        }
    }
    retry = 0;
    while (1) {
        if (ZnEepromWrite(&g_game_settings, 2, 0xE) == 2) {
            break;
        }
        if (++retry >= 10) {
            *(Str5 *)buf = *(Str5 *)"NGNG";
            ZnEepromWrite(buf, 4, 0);
            return;
        }
    }
    Ranking_Init(-1);
    Ranking_Save();
    g_coin.freeplay_counter = 0;
    g_coin.service_counter = 0;
    g_coin.coin_counter = 0;
    Coin_SaveCounters();
    g_sys.eeprom_busy = 0;
}
