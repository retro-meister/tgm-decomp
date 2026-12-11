#include "game.h"
TextPrims g_status_text[2];
u16 g_status_tpage;

typedef struct {
    SPRT a[10];
    SPRT b[10];
    SPRT c;
    SPRT d[2];
    DR_TPAGE tpage0;
    DR_TPAGE tpage1;
    DR_TPAGE tpage2;
} Panel;

Panel g_status_prims[2];
u16 g_status_clut;
u16 g_status_small_count[2];
u16 g_status_big_count[2];
typedef struct {
    s16 w;
    s16 h;
    s16 u;
    s16 v;
} SprDef;

u16 Tex_GetTPage(s32 a);
u16 Tex_GetClutRow(s32 a, s32 b);
typedef struct {
    u16 active;
    s16 x;
    s16 y;
} PanelPos;

s16 g_status_layout_mode;
char g_time_str[16];
u16 GetClut(s32 x, s32 y);
extern u8 g_gm_check1_section;
extern u8 g_gm_check1_grade;
extern u32 g_gm_check1_time;
extern u8 g_gm_check2_section;
extern u8 g_gm_check2_grade;
extern u32 g_gm_check2_time;
extern s16 g_section_levels[];
#ifdef __psyz
/* The native player layout follows the host pointer size. */
typedef PlayerState SectionView;
#else
typedef struct {
    u8 pad_00[0x62];
    u16 level;
    u8 pad_64[2];
    u16 section;
} SectionView;
#endif

extern u32 g_gm_time_limit;
extern s32 g_grade_score_table[];
POLY_G4 g_level_bar_prims[2][4];
typedef struct {
    u16 enable;
    u16 x;
    u16 y;
} HudPos;

void Status_LayoutLabels(u8 mode);
char *Str_FromTime(u32 frames);
void Status_DrawWinStreak(u8 mode, s32 alt);
void Grade_CheckGmCheckpoints(PlayerState *p);
s32 Section_Crossed(SectionView *p);
s32 Grade_RequiredScore(s16 grade);
void Grade_ShowPromotion(PlayerState *p);
void Status_InitLevelBars(void);

SprDef g_status_label_defs[10] = {
    { 20, 8, 0, 68 },
    { 20, 8, 40, 60 },
    { 28, 26, 0, 0 },
    { 52, 6, 80, 52 },
    { 42, 16, 144, 52 },
    { 24, 8, 0, 52 },
    { 24, 8, 0, 52 },
    { 20, 8, 0, 60 },
    { 14, 6, 40, 52 },
    { 42, 16, 144, 68 },
};

PanelPos g_status_label_pos[2][2][10] = {
    {
        {
            { 1, 113, 14 },
            { 0, 246, 45 },
            { 1, 83, 22 },
            { 0, 246, 56 },
            { 1, 69, 52 },
            { 1, 86, 79 },
            { 1, 86, 123 },
            { 1, 89, 161 },
            { 0, 211, 210 },
            { 0, 210, 55 },
        },
        {
            { 1, 113, 14 },
            { 0, 246, 45 },
            { 1, 210, 22 },
            { 0, 246, 56 },
            { 0, 0, 55 },
            { 1, 210, 79 },
            { 1, 210, 123 },
            { 1, 210, 161 },
            { 0, 211, 210 },
            { 1, 210, 52 },
        },
    },
    {
        {
            { 1, 12, 14 },
            { 0, 280, 20 },
            { 0, 107, 25 },
            { 0, 280, 40 },
            { 0, 107, 55 },
            { 0, 107, 85 },
            { 0, 107, 170 },
            { 0, 109, 158 },
            { 0, 12, 202 },
            { 0, 0, 0 },
        },
        {
            { 1, 216, 14 },
            { 0, 280, 20 },
            { 0, 186, 25 },
            { 0, 280, 40 },
            { 0, 172, 55 },
            { 0, 190, 85 },
            { 0, 190, 170 },
            { 0, 190, 158 },
            { 0, 216, 202 },
            { 0, 0, 0 },
        },
    },
};

PanelPos g_status_label_pos_vs[2][10] = {
    {
        { 1, 12, 14 },
        { 0, 280, 20 },
        { 1, 107, 22 },
        { 0, 280, 40 },
        { 0, 107, 55 },
        { 1, 108, 79 },
        { 1, 108, 123 },
        { 1, 108, 161 },
        { 0, 12, 202 },
        { 1, 108, 52 },
    },
    {
        { 1, 216, 14 },
        { 0, 280, 20 },
        { 1, 186, 22 },
        { 0, 280, 40 },
        { 1, 171, 52 },
        { 1, 189, 79 },
        { 1, 189, 123 },
        { 1, 192, 161 },
        { 0, 235, 202 },
        { 0, 172, 55 },
    },
};

PanelPos g_status_value_pos[2][2][4] = {
    {
        {
            { 1, 0x006E, 0x0043 },
            { 0, 0x011D, 0x008A },
            { 1, 0x006E, 0x0085 },
            { 1, 0x0079, 0x00CB },
        },
        {
            { 1, 0x00D2, 0x0043 },
            { 0, 0x011D, 0x008A },
            { 1, 0x00D2, 0x0085 },
            { 1, 0x0079, 0x00CB },
        },
    },
    {
        {
            { 0, 0x006B, 0x0046 },
            { 0, 0x006B, 0x008C },
            { 0, 0x006B, 0x00B4 },
            { 1, 0x0079, 0x00CA },
        },
        {
            { 0, 0x00D6, 0x0046 },
            { 0, 0x00D6, 0x008C },
            { 0, 0x00D6, 0x00B4 },
            { 0, 0x00EB, 0x00CA },
        },
    },
};

PanelPos g_status_value_pos_vs[2][4] = {
    {
        { 1, 108, 67 },
        { 0, 107, 140 },
        { 1, 108, 133 },
        { 1, 18, 202 },
    },
    {
        { 1, 213, 67 },
        { 0, 214, 140 },
        { 1, 213, 133 },
        { 1, 223, 202 },
    },
};

PanelPos g_bravo_icon_pos[2] = { { 1, 93, 102 }, { 1, 210, 102 } };

s32 g_status_unused_pos[] = { 0, 0, 0 };

PanelPos g_bravo_icon_pos_vs[2] = { { 1, 108, 102 }, { 1, 196, 102 } };

PanelPos g_win_streak_pos[][2] = {
    { { 1, 50, 215 }, { 1, 280, 215 } },
    { { 1, 30, 217 }, { 1, 290, 217 } },
    { { 1, 90, 25 }, { 1, 290, 25 } },
};

s32 g_section_stop_level1 = -1;
s32 g_section_stop_level2 = -1;

HudPos g_level_bar_pos[][2][3] = {
    {
        { { 1, 0x0055, 0x00B6 }, { 1, 0x0056, 0x00C1 }, { 1, 0x0055, 0x00C6 } },
        { { 1, 0x00D0, 0x00B6 }, { 1, 0x00D1, 0x00C1 }, { 1, 0x00D0, 0x00C6 } },
    },
    {
        { { 1, 0x006B, 0x00B3 }, { 1, 0x006C, 0x00BE }, { 1, 0x006B, 0x00C3 } },
        { { 1, 0x00BC, 0x00B3 }, { 1, 0x00BD, 0x00BE }, { 1, 0x00BC, 0x00C3 } },
    },
    {
        { { 1, 0x006B, 0x00B6 }, { 1, 0x006C, 0x00C1 }, { 1, 0x006B, 0x00C6 } },
        { { 1, 0x00BC, 0x00B6 }, { 1, 0x00BD, 0x00C1 }, { 1, 0x00BC, 0x00C6 } },
    },
};

s16 g_level_bar_flash = 0;

void Status_Flush(void) {
    SPRT *p;
    s32 n;
    OT_TYPE *ot;

    p = g_status_text[g_db_index].small;
    n = g_status_small_count[g_db_index];
    ot = &g_db->ot[0x44];
    while (n-- > 0) {
        Ot_AddPrim(ot, p++);
    }
    Ot_AddPrim(ot, &g_status_prims[g_db_index].tpage0);
    n = g_status_big_count[g_db_index];
    p = g_status_text[g_db_index].big;
    while (n-- > 0) {
        Ot_AddPrim(ot, p++);
    }
    Ot_AddPrim(ot, &g_status_prims[g_db_index].tpage1);
    g_status_big_count[g_db_index] = 0;
    g_status_small_count[g_db_index] = 0;
}

void Status_PrintSmall(s32 x, s32 y, u8 *str, PlayerState *ps) {
    SPRT *p;
    s16 cx;
    s16 cy;
    s32 left;

    cx = x;
    cy = y;
    p = &g_status_text[g_db_index].small[g_status_small_count[g_db_index]];
    left = x;
    while (*str != 0) {
        if (*str == '\n') {
            cx = left;
            cy += 9;
            str++;
        } else {
            if ((*str >= '0' && *str <= '9') || *str == '?') {
                p->x0 = cx;
                p->y0 = cy;
                if (*str == '?') {
                    p->u0 = 0x50;
                } else {
                    p->u0 = (*str - '0') * 8;
                }
                p->v0 = 0x7B;
                p->clut = g_status_clut;
                if (ps != NULL) {
                    if (g_gravity_table[ps->level] / 0x10000 >= 20 || (ps->flags & 0x800000)) {
                        p->clut = 0x43E;
                    }
                }
                p++;
                g_status_small_count[g_db_index]++;
            }
            str++;
            cx += 8;
        }
    }
}

void Status_PrintBig(s32 x, s32 y, u8 *str, PlayerState *ps) {
    SPRT *p;
    s16 cx;
    s16 cy;
    s32 left;

    cx = x;
    cy = y;
    p = &g_status_text[g_db_index].big[g_status_big_count[g_db_index]];
    left = x;
    while (*str != 0) {
        if (*str == '\n') {
            cx = left;
            cy += 14;
        } else {
            if (*str >= '0' && *str <= ':') {
                p->x0 = cx;
                p->y0 = cy;
                if (*str == ':') {
                    p->u0 = 0x65;
                    p->w = 8;
                    p->h = 13;
                } else {
                    p->u0 = (*str - '0') * 10;
                    p->w = 10;
                    p->h = 13;
                }
                p->v0 = 0x6D;
                p->clut = g_status_clut;
                if (ps != NULL) {
                    if (g_gravity_table[ps->level] / 0x10000 >= 20 || (ps->flags & 0x800000)) {
                        p->clut = 0x43E;
                    }
                }
                p++;
                g_status_big_count[g_db_index]++;
            }
            if (*str == ':') {
                cx += 8;
            } else {
                cx += 10;
            }
        }
        str++;
    }
}

void Status_Init(void) {
    RECT rect;
    TIM_IMAGE tim;
    SPRT *a;
    SPRT *b;
    s32 i;
    s32 j;

    g_status_tpage = Tex_GetTPage(0);
    g_status_clut = Tex_GetClutRow(0, 0);
    memset(g_status_text, 0, sizeof(g_status_text));

    a = g_status_text[0].small;
    b = g_status_text[1].small;
    for (i = 0; i < 32; i++, a++, b++) {
        SetSprt(a);
        SetSprt(b);
        SetShadeTex(a, 1);
        SetShadeTex(b, 1);
        a->w = b->w = 8;
        a->h = b->h = 9;
        b->r0 = b->g0 = b->b0 = 0x80;
        a->r0 = a->g0 = a->b0 = 0x80;
        a->clut = b->clut = g_status_clut;
    }

    a = g_status_text[0].big;
    b = g_status_text[1].big;
    for (i = 0; i < 32; i++, a++, b++) {
        SetSprt(a);
        SetSprt(b);
        SetShadeTex(a, 1);
        SetShadeTex(b, 1);
        a->w = b->w = 10;
        a->h = b->h = 13;
        b->r0 = b->g0 = b->b0 = 0x80;
        a->r0 = a->g0 = a->b0 = 0x80;
        a->clut = b->clut = g_status_clut;
    }

    for (j = 0; j < 2; j++) {
        g_status_small_count[j] = 0;
        g_status_big_count[j] = 0;
        a = g_status_prims[j].a;
        b = g_status_prims[j].b;
        for (i = 0; i < 10; i++, a++, b++) {
            SetSprt(a);
            SetSprt(b);
            SetShadeTex(a, 1);
            SetShadeTex(b, 1);
            a->w = b->w = g_status_label_defs[i].w;
            a->h = b->h = g_status_label_defs[i].h;
            a->u0 = g_status_label_defs[i].u;
            a->v0 = g_status_label_defs[i].v;
            b->u0 = g_status_label_defs[i].u;
            b->v0 = g_status_label_defs[i].v;
            b->r0 = b->g0 = b->b0 = 0x80;
            a->r0 = a->g0 = a->b0 = 0x80;
            a->clut = b->clut = g_status_clut;
        }
    }

    for (j = 0; j < 2; j++) {
        a = &g_status_prims[j].c;
        SetSprt(a);
        SetShadeTex(a, 1);
        a->w = 0x14;
        a->u0 = 0x28;
        a->v0 = 0x44;
        a->r0 = a->g0 = a->b0 = 0x80;
        a->h = 8;
        a->clut = g_status_clut;
    }

    for (j = 0; j < 2; j++) {
        a = &g_status_prims[j].d[0];
        b = &g_status_prims[j].d[1];
        SetSprt(a);
        SetSprt(b);
        SetShadeTex(a, 1);
        SetShadeTex(b, 1);
        b->w = b->h = a->w = a->h = 0x10;
        a->u0 = 0;
        a->v0 = 0xCF;
        b->u0 = 0;
        b->v0 = 0xCF;
        a->r0 = a->g0 = a->b0 = 0x80;
        b->r0 = b->g0 = b->b0 = 0x80;
        a->clut = Tex_GetClutRow(0, 0);
        b->clut = Tex_GetClutRow(0, 0);
    }

    Status_LayoutLabels(0);
    Status_InitLevelBars();
    SetDrawTPage(&g_status_prims[0].tpage0, 0, 1, g_status_tpage);
    SetDrawTPage(&g_status_prims[1].tpage0, 0, 1, g_status_tpage);
    SetDrawTPage(&g_status_prims[0].tpage1, 0, 1, g_status_tpage);
    SetDrawTPage(&g_status_prims[1].tpage1, 0, 1, g_status_tpage);
    SetDrawTPage(&g_status_prims[0].tpage2, 0, 1, g_status_tpage);
    SetDrawTPage(&g_status_prims[1].tpage2, 0, 1, g_status_tpage);

    for (i = 0; i < 10; i++) {
        if (File_Load((u32 *)RAM_PTR(0x801C9000), "TIM/COL.TIM") >= 0) {
            break;
        }
    }
    OpenTIM((u32 *)RAM_PTR(0x801C9000));
    ReadTIM(&tim);
    tim.crect->x = 0xC0;
    tim.crect->y = 0x1E7;
    LoadImage(tim.crect, tim.caddr);
}

void Status_LayoutLabels(u8 mode) {
    s32 j;
    s32 i;
    PanelPos *p1;
    PanelPos *p2;
    SPRT *a;
    SPRT *b;

    for (j = 0; j < 2; j++) {
        p1 = g_status_label_pos[mode][0];
        p2 = g_status_label_pos[mode][1];
        if (mode == 0 && (g_mode_flags_latched & 0x400)) {
            p1 = g_status_label_pos[mode][1];
        }
        a = g_status_prims[j].a;
        b = g_status_prims[j].b;
        for (i = 0; i < 10; i++, a++, b++, p1++, p2++) {
            if (p1->active != 0) {
                if (i == 0 && (g_players[0].flags & 0x10000000)) {
                    a->x0 = p1->x;
                    a->y0 = p1->y + 0xC3;
                } else {
                    a->x0 = p1->x;
                    a->y0 = p1->y + 0xA;
                }
            }
            if (mode != 0 && p2->active != 0) {
                if (i == 0 && ((g_players + 1)->flags & 0x10000000)) {
                    b->x0 = p2->x;
                    b->y0 = p2->y + 0xC3;
                } else {
                    b->x0 = p2->x;
                    b->y0 = p2->y + 0xA;
                }
            }
        }
    }
    g_status_layout_mode = mode;
}

void Status_DrawValues(u8 mode) {
    char buf1[64];
    char buf2[64];
    PlayerState *p1;
    PlayerState *p2;
    PanelPos *pos1;
    PanelPos *pos2;
    s32 i;
    s32 x;

    pos1 = g_status_value_pos[mode][0];
    pos2 = g_status_value_pos[mode][1];
    p1 = &g_players[0];
    p2 = &g_players[1];
    if (mode == 0 && (g_mode_flags_latched & 0x400)) {
        p1 = p2;
        pos1 = g_status_value_pos[0][1];
    }
    if (g_scene.win_streak != 0) {
        Status_DrawWinStreak(mode, ((u32)g_mode_flags_latched >> 12) & 1);
    }
    for (i = 0; i < 4; i++, pos1++, pos2++) {
        switch (i) {
        case 0:
            if (p1->grade >= 17) {
                memcpy(buf1, "??????", 7);
            } else {
                sprintf(buf1, "%d", p1->next_grade_score);
            }
            if (p2->grade >= 17) {
                memcpy(buf2, "??????", 7);
            } else {
                sprintf(buf2, "%d", p2->next_grade_score);
            }
            break;
        case 1:
            sprintf(buf1, "%d", (u16)p1->lines);
            sprintf(buf2, "%d", (u16)p2->lines);
            break;
        case 2:
            sprintf(buf1, "%d", p1->score);
            sprintf(buf2, "%d", p2->score);
            break;
        case 3:
            strcpy(buf1, Str_FromTime(p1->time));
            strcpy(buf2, Str_FromTime(p2->time));
            break;
        }
        if (pos1->active != 0) {
            if (i == 3) {
                if (p1->flags & 0x10000000) {
                    Status_PrintBig((u16)pos1->x, (u16)(pos1->y - 0xBB), buf1, p1);
                } else {
                    Status_PrintBig((u16)pos1->x, (u16)(pos1->y + 0xA), buf1, p1);
                }
            } else {
                if (mode == 0 && (g_mode_flags_latched & 0x200)) {
                    x = (u16)pos1->x - strlen(buf1) * 8;
                    Status_PrintSmall((u16)x, (u16)(pos1->y + 0xA), buf1, p1);
                } else {
                    Status_PrintSmall((u16)pos1->x, (u16)(pos1->y + 0xA), buf1, p1);
                }
            }
        }
        if (mode != 0 && pos2->active != 0) {
            if (i == 3) {
                if (p2->flags & 0x10000000) {
                    Status_PrintBig((u16)pos2->x, (u16)(pos2->y - 0xBB), buf2, p2);
                } else {
                    Status_PrintBig((u16)pos2->x, (u16)(pos2->y + 0xA), buf2, p2);
                }
            } else {
                x = (u16)pos2->x - strlen(buf2) * 8;
                Status_PrintSmall((u16)x, (u16)(pos2->y + 0xA), buf2, p2);
            }
        }
    }
}

void Status_DrawBravos(u8 mode) {
    char buf[8];
    s16 i;
    s16 x;
    s16 w;
    OT_TYPE *ot;
    SPRT *s;
    PanelPos *pos;
    PanelPos *pos2;
    PlayerState *p;
    PlayerState *p2;

    ot = &g_db->ot[0x48];
    p = &g_players[0];
    p2 = &g_players[1];
    if (mode == 0) {
        for (i = 0; i < 2; i++) {
            p = &g_players[i];
            pos = &g_bravo_icon_pos[i];
            if (p->bravos != 0) {
                break;
            }
        }
        if (i < 2) {
            s = &g_status_prims[g_db_index].d[0];
            s->x0 = pos->x;
            s->y0 = pos->y;
            Ot_AddPrim(ot, s);
            sprintf(buf, "%d", p->bravos);
            if (i == 0) {
                w = strlen(buf) * 8 + 1;
                x = pos->x - w;
            } else {
                x = pos->x + s->w + 2;
            }
            Status_PrintSmall((u16)x, (u16)(pos->y + 6), buf, p);
        }
    } else {
        pos = &g_bravo_icon_pos_vs[0];
        sprintf(buf, "%d", 2);
        pos2 = &g_bravo_icon_pos_vs[1];
        if (p->bravos != 0) {
            s = &g_status_prims[g_db_index].d[0];
            s->x0 = pos->x;
            s->y0 = pos->y;
            Ot_AddPrim(ot, s);
            sprintf(buf, "%d", p->bravos);
            x = pos->x + s->w + 2;
            Status_PrintSmall((u16)x, (u16)(pos->y + 6), buf, p);
        }
        if (p2->bravos != 0) {
            s = &g_status_prims[g_db_index].d[1];
            s->x0 = pos2->x;
            s->y0 = pos2->y;
            Ot_AddPrim(ot, s);
            sprintf(buf, "%d", p2->bravos);
            w = strlen(buf) * 8 + 1;
            x = pos2->x - w;
            Status_PrintSmall((u16)x, (u16)(pos2->y + 6), buf, p2);
        }
    }
}

char *Str_FromTime(u32 frames) {
    s32 cs;

    frames %= 216000;
    cs = frames % 3600 % 60;
    if (cs != 0) {
        cs = cs * 5 / 3;
    }
    sprintf(g_time_str, "%02d:%02d:%02d", frames / 3600, frames % 3600 / 60, cs);
    return g_time_str;
}

void Status_DrawPanel(u8 mode) {
    PanelPos *pos1;
    PanelPos *pos2;
    SPRT *a;
    SPRT *b;
    OT_TYPE *ot;
    PlayerState *p;
    s32 i;
    u16 u;
    u16 v;
    PlayerState *p2;
    s32 m;
    s32 off;

    ot = &g_db->ot[0x48];
    Status_LayoutLabels(mode);
    pos1 = g_status_label_pos[0][mode << 1];
    pos2 = g_status_label_pos[0][(mode << 1) + 1];
    a = g_status_prims[g_db_index].a;
    p = &g_players[0];
    p2 = p + 1;
    b = g_status_prims[g_db_index].b;
    if (mode == 0 && (g_mode_flags_latched & 0x400)) {
        p = p2;
        pos1 = g_status_label_pos[0][1];
    }
    if (g_scene.win_streak != 0) {
        Ot_AddPrim(ot, &g_status_prims[g_db_index].c);
    }
    if (!(g_mode_flags_latched & 8)) {
        Status_DrawBravos(mode);
    }
    for (i = 0; i < 10; i++, a++, b++, pos1++, pos2++) {
        if (pos1->active != 0) {
            if (i == 2) {
                if (p->grade >= 18) {
                    u = 0xBE;
                    v = 0x41;
                    a->clut = 0x7C0C;
                } else {
                    off = 0;
                    if (p->grade != 0) {
                        off = (u16)(p->grade % 9) * 28;
                    }
                    v = g_status_label_defs[2].v;
                    u = g_status_label_defs[2].u + off;
                    m = p->grade % 9;
                    if (p->grade >= 9) {
                        v += 0x1A;
                        a->clut = ((m + 0x1E7) << 6) | 0xC;
                    } else {
                        a->clut = Tex_GetClutRow(0, m);
                    }
                    if (p->flags & 0x800000) {
                        a->clut = ((m + 0x1E7) << 6) | 0xC;
                    }
                }
                a->u0 = u;
                a->v0 = v;
            } else if (g_gravity_table[p->level] / 0x10000 >= 20 || (p->flags & 0x800000)) {
                a->clut = GetClut(0x3E0, 0x10);
            } else {
                a->clut = g_status_clut;
            }
            Ot_AddPrim(ot, a);
        }
        if (mode != 0 && pos2->active != 0) {
            if (i == 2) {
                if (p2->grade >= 18) {
                    u = 0xBE;
                    v = 0x41;
                    b->clut = 0x7C0C;
                } else {
                    off = 0;
                    if (p2->grade != 0) {
                        off = (u16)(p2->grade % 9) * 28;
                    }
                    v = g_status_label_defs[2].v;
                    u = g_status_label_defs[2].u + off;
                    m = p2->grade % 9;
                    if (p2->grade >= 9) {
                        v += 0x1A;
                        b->clut = ((m + 0x1E7) << 6) | 0xC;
                    } else {
                        b->clut = Tex_GetClutRow(0, m);
                    }
                    if (p2->flags & 0x800000) {
                        b->clut = ((m + 0x1E7) << 6) | 0xC;
                    }
                }
                b->u0 = u;
                b->v0 = v;
            } else if (g_gravity_table[p2->level] / 0x10000 >= 20 || (p2->flags & 0x800000)) {
                b->clut = GetClut(0x3E0, 0x10);
            } else {
                b->clut = g_status_clut;
            }
            Ot_AddPrim(ot, b);
        }
    }
    Ot_AddPrim(ot, &g_status_prims[g_db_index].tpage2);
}

void Status_DrawWinStreak(u8 mode, s32 alt) {
    char buf[8];
    PanelPos *pos;
    SPRT *s;
    s32 i;
    u16 x;

    if (mode == 0) {
        alt = 0;
        if (g_mode_flags_latched & 0x400) {
            alt = 1;
        }
    }
    pos = &g_win_streak_pos[mode][alt];
    for (i = 0; i < 2; i++) {
        s = &g_status_prims[i].c;
        s->x0 = pos->x;
        s->y0 = pos->y;
        if (g_scene.win_streak >= 2) {
            s->u0 = 0x50;
            s->v0 = 0x44;
        } else {
            s->u0 = 0x28;
            s->v0 = 0x44;
        }
    }
    sprintf(buf, "%d", g_scene.win_streak);
    if (mode != 0) {
        x = pos->x - 3 - strlen(buf) * 8;
        Status_PrintSmall((u16)x, (u16)(pos->y - 3), buf, NULL);
    } else {
        x = pos->x - 3 - strlen(buf) * 10;
        Status_PrintBig((u16)x, (u16)(pos->y - 7), buf, NULL);
    }
}

void Tim_LoadAt(u32 *addr, TimPos *pos) {
    TIM_IMAGE img;

    OpenTIM(addr);
    ReadTIM(&img);
    img.prect->x = pos->px;
    img.prect->y = pos->py;
    LoadImage(img.prect, img.paddr);
    img.crect->x = pos->cx;
    img.crect->y = pos->cy;
    LoadImage(img.crect, img.caddr);
    DrawSync(0);
}

s32 Section_Update(void) {
    PlayerState *p1;
    PlayerState *p2;
    u8 active;
    s16 lv1;
    s16 lv2;

    active = 0;
    p1 = &g_players[0];
    p2 = &g_players[1];
    if ((p1->flags & 0x100001) == 1) {
        active = 1;
    } else {
        g_section_stop_level1 = -1;
    }
    if ((p2->flags & 0x100001) == 1) {
        active |= 0x10;
    } else {
        g_section_stop_level2 = -1;
    }
    if (active == 0) {
        return 0;
    }
    lv1 = Section_Crossed(p1);
    lv2 = Section_Crossed(p2);
    if (active & 1) {
        if (active & 0x10) {
            if (lv1 == 0 && lv2 == 0) {
                return 0;
            }
            if (lv1 != 0) {
                if (g_section_stop_level1 == p1->level) {
                    return 0;
                }
                if (p1->clear_rows == 0 && !(g_mode_flags_latched & 8)) {
                    p1->level = g_section_levels[lv1 - 1] - 1;
                    g_section_stop_level1 = p1->level;
                } else {
                    if (p1->section >= 9) {
                        return 0;
                    }
                    p1->section++;
                    Grade_CheckGmCheckpoints(p1);
                    if (!(g_mode_flags_latched & 8)) {
                        Sound_Play(0, 0x1B, -1);
                    }
                    g_section_stop_level1 = p1->level;
                    if (p1->level >= p2->level) {
                        return p1->section;
                    }
                    goto end;
                }
            }
            if (lv2 != 0) {
                if (g_section_stop_level2 == p2->level) {
                    return 0;
                }
                if (p2->clear_rows == 0 && !(g_mode_flags_latched & 8)) {
                    p2->level = g_section_levels[lv2 - 1] - 1;
                    g_section_stop_level2 = p2->level;
                } else {
                    if (p2->section >= 9) {
                        return 0;
                    }
                    p2->section++;
                    Grade_CheckGmCheckpoints(p2);
                    if (!(g_mode_flags_latched & 8)) {
                        Sound_Play(0, 0x1B, -1);
                    }
                    g_section_stop_level2 = p2->level;
                    if (p2->level >= p1->level) {
                        return p2->section;
                    }
                }
            }
        end:
            return 0;
        } else {
            if (g_section_stop_level1 == p1->level) {
                return 0;
            }
            if (lv1 == 0) {
                return 0;
            }
            if (p1->clear_rows == 0 && !(g_mode_flags_latched & 8)) {
                p1->level = g_section_levels[lv1 - 1] - 1;
                g_section_stop_level1 = p1->level;
            } else {
                if (p1->section < 9) {
                    p1->section++;
                    Grade_CheckGmCheckpoints(p1);
                    if (!(g_mode_flags_latched & 8)) {
                        Sound_Play(0, 0x1B, -1);
                    }
                }
                g_section_stop_level1 = p1->level;
                return p1->section;
            }
        }
    } else if (active & 0x10) {
        if (g_section_stop_level2 == p2->level) {
            return 0;
        }
        if (lv2 == 0) {
            return 0;
        }
        if (p2->clear_rows == 0 && !(g_mode_flags_latched & 8)) {
            p2->level = g_section_levels[lv2 - 1] - 1;
            g_section_stop_level2 = p2->level;
        } else if (p2->section < 9) {
            p2->section++;
            Grade_CheckGmCheckpoints(p2);
            if (!(g_mode_flags_latched & 8)) {
                Sound_Play(0, 0x1B, -1);
            }
            g_section_stop_level2 = p2->level;
            return p2->section;
        }
        return 0;
    }
    return 0;
}

void Grade_CheckGmCheckpoints(PlayerState *p) {
    if (p->section == g_gm_check1_section && p->time <= g_gm_check1_time && p->grade >= g_gm_check1_grade) {
        p->gm_checks |= 1;
    }
    if (p->section == g_gm_check2_section && p->time <= g_gm_check2_time && p->grade >= g_gm_check2_grade) {
        p->gm_checks |= 2;
    }
}

s32 Section_Crossed(SectionView *p)
{
    s32 i;

    for (i = p->section; i < 10; i++) {
        if (p->level >= g_section_levels[i]) {
            return i + 1;
        }
    }
    return 0;
}

s16 Section_Level(s16 level)
{
    if (level >= 10) {
        level = 9;
    }
    return g_section_levels[level];
}

s32 Grade_Update(PlayerState *p) {
    u8 promoted;

    if (p->flags & 0x300000) {
        return 0;
    }
    promoted = 0;
    if (p->grade > 16) {
        p->grade = 17;
        return 0;
    }
    while (p->score >= Grade_RequiredScore(p->grade)) {
        promoted = 1;
        p->grade++;
    }
    if (p->grade > 17) {
        p->grade = 17;
        return 0;
    }
    if (promoted) {
        Grade_ShowPromotion(p);
        Sound_Play(0, 0x1D, -1);
        p->grade_time = p->time;
        p->next_grade_score = Grade_RequiredScore(p->grade);
        return 1;
    }
    return 0;
}

void Grade_CheckGm(PlayerState *p) {
    if (p->flags & 0x300000) {
        return;
    }
    if (p->level < g_section_levels[9]) {
        return;
    }
    Ending_Start(p);
    p->flags |= 0x100000;
    if (p->grade > 16 && p->score >= Grade_RequiredScore(p->grade) && p->time <= g_gm_time_limit && p->gm_checks == 3) {
        Grade_ShowPromotion(p);
        Sound_Play(0, 0x1E, -1);
        p->grade = 18;
        p->grade_time = p->time;
    }
}

s32 Grade_RequiredScore(s16 grade)
{
    if (grade >= 18) {
        grade = 17;
    }
    return g_grade_score_table[grade];
}

void Grade_ShowPromotion(PlayerState *p) {
    PanelPos *e;
    Object *o;

    if (!(g_mode_flags_latched & 0x100)) {
        e = &g_status_label_pos[0][p->index][2];
    } else {
        e = &g_status_label_pos_vs[p->index][2];
    }
    o = Object_Alloc();
    if (o != NULL) {
        o->active = 1;
        o->type = 10;
        o->arg = p->grade;
        o->u.grade_up.x = e->x;
        o->u.grade_up.y = e->y;
        o->owner = p;
    }
}

void Status_InitLevelBars(void) {
    s16 i;
    s16 j;
    POLY_G4 *p;
    POLY_G4 *row;

    for (j = 0; j < 2; j++) {
        row = g_level_bar_prims[j];
        for (i = 0; i < 2; i++) {
            p = &row[i];
            SetPolyG4(p);
            p->r0 = 0xC8;
            p->g0 = 0xC8;
            p->b0 = 0xC8;
            p->r1 = 0xC8;
            p->g1 = 0xC8;
            p->b1 = 0xC8;
            p->r2 = 0;
            p->g2 = 0;
            p->b2 = 0;
            p->r3 = 0;
            p->g3 = 0;
            p->b3 = 0;
            p->x0 = 0;
            p->y0 = 0;
            p->x1 = 0;
            p->y1 = 0;
            p->x2 = 0;
            p->y2 = 0;
            p->x3 = 0;
            p->y3 = 0;
            p = &row[i + 2];
            SetPolyG4(p);
            p->r0 = 0x60;
            p->g0 = 0xC0;
            p->b0 = 0x60;
            p->r1 = 0x60;
            p->g1 = 0xC0;
            p->b1 = 0x60;
            p->r2 = 0;
            p->g2 = 0;
            p->b2 = 0;
            p->r3 = 0;
            p->g3 = 0;
            p->b3 = 0;
            p->x0 = 0;
            p->y0 = 0;
            p->x1 = 0;
            p->y1 = 0;
            p->x2 = 0;
            p->y2 = 0;
            p->x3 = 0;
            p->y3 = 0;
        }
    }
}

static inline s16 clamp(s16 v) {
    v = v < 0 ? 0 : v > 20 ? 20 : v;
    return v;
}

void Status_DrawLevel(u8 mode) {
    HudPos *pos[2];
    char buf[8];
    PlayerState *ps0;
    POLY_G4 *row;
    OT_TYPE *ot;
    PlayerState *ps;
    PlayerState *ps1;
    POLY_G4 *bg;
    POLY_G4 *bar;
    s16 i;
    s16 lv;
    s16 lim;
    s16 n;
    u16 x;
    u16 y;

    ps0 = g_players;
    ot = &g_db->ot[0x44];
    pos[0] = g_level_bar_pos[mode][0];
    pos[1] = g_level_bar_pos[mode][1];
    ps1 = &g_players[1];
    if (mode == 0 && (g_mode_flags_latched & 0x400)) {
        ps0 = ps1;
        pos[0] = g_level_bar_pos[0][1];
    }
    row = g_level_bar_prims[g_db_index];
    for (i = 0; i < 2; i++) {
        if (mode == 0 && i != 0) {
            continue;
        }
        ps = ps1;
        bg = &row[i];
        bar = &row[i + 2];
        if (i == 0) {
            ps = ps0;
        }
        if (ps->level > g_section_levels[9]) {
            ps->level = g_section_levels[9];
        }
        lv = clamp(g_gravity_table[(s16)ps->level] / 0x10000);
        if (ps->flags & 0x800000) {
            lv = 20;
        }
        if (pos[i][1].enable != 0) {
            x = pos[i][1].x;
            y = pos[i][1].y;
            bg->x0 = x;
            bg->y0 = y;
            bg->x1 = x + 22;
            bg->y1 = y;
            bg->x2 = x;
            bg->y2 = y + 2;
            bg->x3 = x + 22;
            bg->y3 = y + 2;
            x++;
            if (lv >= 20) {
                if (g_level_bar_flash < 2) {
                    bar->r0 = 0x60;
                    bar->g0 = 0xC0;
                    bar->b0 = 0x60;
                    bar->r1 = 0x60;
                    bar->g1 = 0xC0;
                    bar->b1 = 0x60;
                } else {
                    bar->r0 = 0xC0;
                    bar->g0 = 0xC0;
                    bar->b0 = 0;
                    bar->r1 = 0xC0;
                    bar->g1 = 0xC0;
                    bar->b1 = 0;
                }
                g_level_bar_flash = (g_level_bar_flash + 1) % 4;
            } else {
                bar->r0 = 0x60;
                bar->g0 = 0xC0;
                bar->b0 = 0x60;
                bar->r1 = 0x60;
                bar->g1 = 0xC0;
                bar->b1 = 0x60;
            }
            bar->x0 = x;
            bar->y0 = y;
            bar->x1 = x + lv;
            bar->y1 = y;
            bar->x2 = x;
            bar->y2 = y + 2;
            bar->x3 = x + lv;
            bar->y3 = y + 2;
            Ot_AddPrim(ot + 1, bg);
            Ot_AddPrim(ot, bar);
        }
        n = ps->section;
        if (g_section_levels[(s16)(n < 10 ? n : 9)] > g_section_levels[9]) {
            lim = g_section_levels[9];
        } else {
            lim = g_section_levels[(s16)(n < 10 ? n : 9)];
        }
        if (ps->level > lim) {
            ps->level = lim;
        }
        if (pos[i][0].enable != 0) {
            x = pos[i][0].x;
            y = pos[i][0].y;
            sprintf(buf, "%3d", ps->level);
            Status_PrintSmall(x, y, buf, ps);
        }
        if (pos[i][2].enable != 0) {
            x = pos[i][2].x;
            y = pos[i][2].y;
            sprintf(buf, "%3d", lim);
            Status_PrintSmall(x, y, buf, ps);
        }
    }
}
