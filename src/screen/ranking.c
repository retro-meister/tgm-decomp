#include "game.h"

typedef struct {
    u8 grade;
    char name[7];
    s32 time;
    u16 level;
    u8 bravos;
    u8 pad_0F[5];
} RankEntry;

RankEntry g_ranking[3];
RankEntry g_ranking_today[3];
typedef struct {
    POLY_G4 bg[2];
    POLY_G4 shadeA[6];
    POLY_G4 shadeB[6];
    SPRT spr[2];
    SPRT row[2][3];
    DR_TPAGE tpage[2];
} HudShades;

typedef struct {
    s16 x, y;
} Pos16;

typedef struct {
    s16 w, h;
    s16 u, v;
    s16 x, y;
} SprDef;

HudShades g_ranking_shades[2];
SPRT g_ranking_text_sprites[2][96];
u16 g_ranking_text_count[2];
SPRT g_ranking_grade_sprites[2][8];
u16 g_ranking_grade_count[2];
u16 g_ranking_cluts[16];
u16 g_ranking_tpage;
DR_TPAGE g_ranking_tpage_sub1[2];
DR_TPAGE g_ranking_tpage_add1[2];
DR_TPAGE g_ranking_tpage_sub2[2];
DR_TPAGE g_ranking_tpage_add2[2];
u16 Tex_GetTPage(s32 id);
u16 Tex_GetClutRow(s32 x, s32 y);
u16 GetClut(s32 x, s32 y);
s32 ZnEepromRead(void *buf, s32 size, s32 addr);
s32 ZnEepromWrite(void *buf, s32 size, s32 offset);
OT_TYPE *g_ranking_ot;
u8 g_ranking_anim[16];
typedef struct {
    s16 state;
    s16 timer;
    s16 pos;
    s16 pad_06;
    u8 flags;
} RankAnim;

void Background_Draw(void);
char *Str_FromTime(u32 val);
typedef struct {
    char s[4];
} Name4;

extern u8 *g_ranking_symbols;
typedef struct {
    SPRT sprt[6];
    DR_TPAGE tpage;
} SprtGroup6;

SprtGroup6 g_ranking_bravo_icons[2];

s32 Section_FromLevel(s16 level);
void Ranking_InitSprites(void);
void Ranking_Load(void);
s32 Ranking_FilterName(char *name);
void Ranking_Draw(void);
void Ranking_PrintGrade(u16 x, u16 y, u8 *str, u8 color);
s32 Ranking_GlyphUV(u8 *u, u8 *v, u8 c);
s32 Ranking_SetShaded(s32 value);
void Ranking_InitBravoIcons(void);
void Ranking_DrawBravos(void);

u8 g_ranking_shade = 0x80;

RankEntry g_ranking_defaults[6] = {
    { 0x0B, { 83, 65, 75, 0, 0, 0, 0 }, 32400, 0x012C, 0, { 0, 0, 0, 0, 0 } },
    { 0x0A, { 67, 72, 73, 0, 0, 0, 0 }, 28800, 0x00C8, 0, { 0, 0, 0, 0, 0 } },
    { 9, { 78, 65, 73, 0, 0, 0, 0 }, 25200, 0x0064, 0, { 0, 0, 0, 0, 0 } },
    { 6, { 77, 73, 90, 0, 0, 0, 0 }, 21600, 0x012C, 0, { 0, 0, 0, 0, 0 } },
    { 5, { 75, 65, 82, 0, 0, 0, 0 }, 18000, 0x00C8, 0, { 0, 0, 0, 0, 0 } },
    { 4, { 78, 65, 71, 0, 0, 0, 0 }, 14400, 0x0064, 0, { 0, 0, 0, 0, 0 } },
};

s32 g_ranking_ordinals[] = { 5526321, 0, 4476466, 0, 4477491, 0 };

SprDef g_ranking_header_defs[2] = { { 208, 16, 0, 76, 20, 30 }, { 152, 16, 0, 60, 150, 130 } };

SprDef g_ranking_column_defs[3] = { { 26, 6, 0, 92, 78, 0 }, { 28, 6, 40, 92, 135, 0 }, { 22, 6, 80, 92, 235, 0 } };

Pos16 g_ranking_pos[6] = { { 30, 63 }, { 35, 80 }, { 40, 97 }, { 30, 162 }, { 25, 179 }, { 20, 196 } };

Pos16 g_ranking_slide_start[2] = { { 330, 63 }, { -270, 162 } };

u16 g_ranking_blink = 0;

void Ranking_Init(s32 cmd) {
    s32 i;

    switch (cmd) {
    case -1:
        for (i = 0; i < 3; i++) {
            g_ranking_defaults[i].level = g_section_levels[2 - i];
            g_ranking_defaults[i + 3].level = g_section_levels[2 - i];
            g_ranking[i] = g_ranking_defaults[i];
            g_ranking_today[i] = g_ranking_defaults[i + 3];
        }
        break;
    case 0:
        for (i = 0; i < 3; i++) {
            g_ranking_defaults[i].level = g_section_levels[2 - i];
            g_ranking_defaults[i + 3].level = g_section_levels[2 - i];
            g_ranking[i] = g_ranking_defaults[i];
            g_ranking_today[i] = g_ranking_defaults[i + 3];
        }
        Ranking_Load();
        break;
    case 1:
        Background_Load(Section_FromLevel((s16)g_ranking_today[0].level) | 0x100);
        break;
    case 2:
        Ranking_InitSprites();
        break;
    }
}

s32 Section_FromLevel(s16 level) {
    s32 i;
    for (i = 0; i < 9; i++) {
        if (g_section_levels[i] >= level) {
            return i;
        }
        if (i < 9 && level < g_section_levels[i + 1]) {
            return i + 1;
        }
    }
    return 9;
}

void Ranking_InitSprites(void) {
    HudShades *h;
    POLY_G4 *g;
    SPRT *s;
    s32 i, j, k;

    g_ranking_tpage = Tex_GetTPage(1);
    for (j = 0; j < 16; j++) {
        if (j == 0) {
            g_ranking_cluts[0] = Tex_GetClutRow(0, 0);
        } else if (j == 8 || j == 15) {
            g_ranking_cluts[j] = GetClut(0x3E0, j == 8 ? 0x10 : 0x11);
        } else {
            g_ranking_cluts[j] = GetClut(0x3E0, j);
        }
    }

    for (i = 0; i < 2; i++) {
        h = &g_ranking_shades[i];
        SetDrawTPage(&h->tpage[0], 0, 1, g_ranking_tpage);
        SetDrawTPage(&h->tpage[1], 0, 1, g_ranking_tpage);

        g = &h->bg[0];
        SetPolyG4(g);
        g->r0 = 0x80;
        g->g0 = 0x80;
        g->b0 = 0x80;
        g->r1 = 0x80;
        g->g1 = 0x80;
        g->b1 = 0x80;
        g->r2 = 0xFF;
        g->g2 = 0xFF;
        g->b2 = 0xFF;
        g->r3 = 0xFF;
        g->g3 = 0xFF;
        g->b3 = 0xFF;
        g->x0 = 0xF;
        g->y0 = 0x2D;
        g->x1 = 0x140;
        g->y1 = 0x2D;
        g->x2 = 0xF;
        g->y2 = 0x2F;
        g->x3 = 0x140;
        g->y3 = 0x2F;

        g = &h->bg[1];
        SetPolyG4(g);
        g->r0 = 0x80;
        g->g0 = 0x80;
        g->b0 = 0x80;
        g->r1 = 0x80;
        g->g1 = 0x80;
        g->b1 = 0x80;
        g->r2 = 0xFF;
        g->g2 = 0xFF;
        g->b2 = 0xFF;
        g->r3 = 0xFF;
        g->g3 = 0xFF;
        g->b3 = 0xFF;
        g->x0 = 0;
        g->y0 = 0x91;
        g->x1 = 0x12C;
        g->y1 = 0x91;
        g->x2 = 0;
        g->y2 = 0x93;
        g->x3 = 0x12C;
        g->y3 = 0x93;

        k = GetTPage(0, 2, 0, 0);
        SetDrawTPage(&g_ranking_tpage_sub1[i], 0, 1, k);
        k = GetTPage(1, 1, 0, 0);
        SetDrawTPage(&g_ranking_tpage_add1[i], 0, 1, k);
        k = GetTPage(0, 2, 0, 0);
        SetDrawTPage(&g_ranking_tpage_sub2[i], 0, 1, k);
        k = GetTPage(1, 1, 0, 0);
        SetDrawTPage(&g_ranking_tpage_add2[i], 0, 1, k);

        for (j = 0; j < 6; j++) {
            g = &h->shadeA[j];
            SetPolyG4(g);
            SetSemiTrans(g, 1);
            g->r0 = 8;
            g->g0 = 8;
            g->b0 = 8;
            g->r1 = 8;
            g->g1 = 8;
            g->b1 = 8;
            g->r2 = 0x80;
            g->g2 = 0x80;
            g->b2 = 0x80;
            g->r3 = 0x80;
            g->g3 = 0x80;
            g->b3 = 0x80;
            g->x0 = g_ranking_pos[j].x;
            g->y0 = g_ranking_pos[j].y;
            g->x1 = g_ranking_pos[j].x + 0x10A;
            g->y1 = g_ranking_pos[j].y;
            g->x2 = g_ranking_pos[j].x;
            g->y2 = g_ranking_pos[j].y + 0xC;
            g->x3 = g_ranking_pos[j].x + 0x10A;
            g->y3 = g_ranking_pos[j].y + 0xC;

            g = &h->shadeB[j];
            SetPolyG4(g);
            SetSemiTrans(g, 1);
            g->r0 = 8;
            g->g0 = 8;
            g->b0 = 8;
            g->r1 = 8;
            g->g1 = 8;
            g->b1 = 8;
            g->r2 = 0x80;
            g->g2 = 0x80;
            g->b2 = 0x80;
            g->r3 = 0x80;
            g->g3 = 0x80;
            g->b3 = 0x80;
            g->x0 = g_ranking_pos[j].x;
            g->y0 = g_ranking_pos[j].y;
            g->x1 = g_ranking_pos[j].x + 0x10A;
            g->y1 = g_ranking_pos[j].y;
            g->x2 = g_ranking_pos[j].x;
            g->y2 = g_ranking_pos[j].y + 0xC;
            g->x3 = g_ranking_pos[j].x + 0x10A;
            g->y3 = g_ranking_pos[j].y + 0xC;
        }

        for (k = 0; k < 2; k++) {
            s = &h->spr[k];
            SetSprt(s);
            SetShadeTex(s, 1);
            s->w = g_ranking_header_defs[k].w;
            s->h = g_ranking_header_defs[k].h;
            s->u0 = g_ranking_header_defs[k].u;
            s->v0 = g_ranking_header_defs[k].v;
            s->r0 = 0x80;
            s->g0 = 0x80;
            s->b0 = 0x80;
            s->x0 = g_ranking_header_defs[k].x;
            s->y0 = g_ranking_header_defs[k].y;
            s->clut = g_ranking_cluts[0];
        }

        for (j = 0; j < 2; j++) {
            for (k = 0; k < 3; k++) {
                s = &h->row[j][k];
                SetSprt(s);
                SetShadeTex(s, 1);
                s->w = g_ranking_column_defs[k].w;
                s->h = g_ranking_column_defs[k].h;
                s->u0 = g_ranking_column_defs[k].u;
                s->v0 = g_ranking_column_defs[k].v;
                s->r0 = 0x80;
                s->g0 = 0x80;
                s->b0 = 0x80;
                s->x0 = g_ranking_column_defs[k].x;
                s->y0 = j ? 0x98 : 0x34;
                s->clut = g_ranking_cluts[0];
            }
        }

        g_ranking_text_count[1] = 0;
        g_ranking_text_count[0] = 0;
        for (j = 0; j < 96; j++) {
            s = &g_ranking_text_sprites[i][j];
            SetSprt(s);
            SetShadeTex(s, 0);
            s->w = 0xC;
            s->h = 0xC;
            s->b0 = 0x80;
            s->g0 = 0x80;
            s->r0 = 0x80;
            s->clut = g_ranking_cluts[0];
        }

        g_ranking_grade_count[1] = 0;
        g_ranking_grade_count[0] = 0;
        for (j = 0; j < 8; j++) {
            s = &g_ranking_grade_sprites[i][j];
            SetSprt(s);
            SetShadeTex(s, 0);
            s->w = 0x10;
            s->h = 0xC;
            s->b0 = 0x80;
            s->g0 = 0x80;
            s->r0 = 0x80;
            s->clut = g_ranking_cluts[0];
        }
    }
    Ranking_InitBravoIcons();
}

void Ranking_Load(void) {
    s32 retry;
    s32 i;
    RankEntry *buf;

    buf = (RankEntry *)HW_PTR(0x1F800000);
    g_sys.eeprom_busy = 1;
    for (retry = 0; retry < 10; retry++) {
        if (ZnEepromRead(buf, 0x78, 0x58) == 0x78) {
            break;
        }
    }
    for (i = 0; i < 3; i++) {
        if (memcmp(&buf[i], &buf[i + 3], 0x14) == 0) {
            g_ranking[i] = buf[i];
        }
    }
    g_sys.eeprom_busy = 0;
}

void Ranking_Save(void) {
    u32 i;
    s32 size;

    g_sys.eeprom_busy = 1;
    size = 0x3C;
    for (i = 0; i < 3; i++) {
        if (ZnEepromWrite((u8 *)g_ranking, size, 0x58) == size) {
            break;
        }
    }
    for (i = 0; i < 3; i++) {
        if (ZnEepromWrite((u8 *)g_ranking, size, 0x58 + size) == size) {
            break;
        }
    }
    g_sys.eeprom_busy = 0;
}

void Ranking_FlushText(void) {
    SPRT *s;
    s32 i;
    HudShades *h;

    s = g_ranking_text_sprites[g_db_index];
    i = g_ranking_text_count[g_db_index];
    g_ranking_ot = &g_db->ot[0x44];
    h = &g_ranking_shades[g_db_index];
    while (i-- > 0) {
        Ot_AddPrim(g_ranking_ot, s++);
    }
    i = g_ranking_grade_count[g_db_index];
    s = g_ranking_grade_sprites[g_db_index];
    while (i-- > 0) {
        Ot_AddPrim(g_ranking_ot, s++);
    }
    Ot_AddPrim(g_ranking_ot, &h->tpage[0]);
    g_ranking_text_count[g_db_index] = 0;
    g_ranking_grade_count[g_db_index] = 0;
}

void Ranking_ResetAnim(void) {
    Ranking_SetShaded(0);
    memset(g_ranking_anim, 0, 10);
}

void Ranking_DrawFrame(void) {
    HudShades *h;
    s16 i;
    s16 j;

    g_ranking_ot = &g_db->ot[0x44];
    h = &g_ranking_shades[g_db_index];
    Ot_AddPrim(g_ranking_ot, &h->spr[0]);
    Ot_AddPrim(g_ranking_ot, &h->spr[1]);
    Ot_AddPrim(g_ranking_ot, &h->bg[0]);
    Ot_AddPrim(g_ranking_ot, &h->bg[1]);
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 3; j++) {
            Ot_AddPrim(g_ranking_ot, &h->row[i][j]);
        }
    }
    Ot_AddPrim(g_ranking_ot, &h->tpage[1]);
}

s32 Ranking_Update(void) {
    HudShades *h;
    RankAnim *s;
    POLY_G4 *p;
    s16 i, j;
    s16 x, y;
    s16 a, b;
    s32 k;
    s16 t;

    h = &g_ranking_shades[g_db_index];
    s = &g_ranking_anim;
    if (s->state >= 5) {
        Ranking_Draw();
    } else {
        Ranking_DrawFrame();
        Background_Draw();
    }
    switch (s->state) {
    case 0:
        for (j = 0; j < 2; j++) {
            h = &g_ranking_shades[j];
            for (i = 0; i < 6; i++) {
                p = &h->shadeB[i];
                SetSemiTrans(p, 1);
                p->r0 = 0x1E;
                p->g0 = 0x1E;
                p->b0 = 0x1E;
                p->r1 = 0x1E;
                p->g1 = 0x1E;
                p->b1 = 0x1E;
                p->r2 = 0xB4;
                p->g2 = 0xB4;
                p->b2 = 0xB4;
                p->r3 = 0xB4;
                p->g3 = 0xB4;
                p->b3 = 0xB4;
            }
        }
        break;
    case 1:
        s->timer++;
        for (j = 0; j < 2; j++) {
            for (i = 0; i < 3; i++) {
                p = &h->shadeB[j * 3 + i];
                k = g_ranking_slide_start[j].x;
                if (j == 0) {
                    x = k - s->timer * 3;
                } else {
                    x = k + s->timer * 3;
                }
                y = g_ranking_slide_start[j].y;
                p->x0 = x;
                p->x1 = x + 0x10A;
                p->x2 = x;
                p->x3 = x + 0x10A;
                p->y0 = y;
                p->y1 = y;
                p->y2 = y + 0xC;
                p->y3 = y + 0xC;
            }
        }
        if (g_ranking_slide_start[0].x - s->timer * 3 == g_ranking_pos[0].x) {
            g_ranking_shades[g_db_index ^ 1] = g_ranking_shades[g_db_index];
            Sound_Play(0, 3, -1);
            s->timer = 40;
            s->state++;
        }
        break;
    case 2:
        if (--s->timer == 0) {
            s->pos = 0;
            s->state++;
        }
        break;
    case 3:
        s->pos++;
        for (i = 1; i < 3; i++) {
            p = &h->shadeB[i];
            x = g_ranking_pos[i].x;
            t = g_ranking_pos[0].x + s->pos;
            if (t < x) {
                x = t;
            } else {
                s->flags |= (i == 1) ? 1 : 2;
            }
            y = g_ranking_pos[i].y;
            t = g_ranking_pos[0].y + s->pos;
            if (t < y) {
                y = t;
            } else {
                s->flags |= (i == 1) ? 4 : 8;
            }
            setXY4(p, x, y, x + 0x10A, y, x, y + 0xC, x + 0x10A, y + 0xC);
        }
        for (i = 4; i < 6; i++) {
            p = &h->shadeB[i];
            x = g_ranking_pos[i].x;
            k = s->pos;
            t = g_ranking_pos[3].x - k;
            if (x < t) {
                x = t;
            } else {
                s->flags |= (i == 4) ? 0x10 : 0x20;
            }
            y = g_ranking_pos[i].y;
            t = g_ranking_pos[3].y + s->pos;
            if (t < y) {
                y = t;
            } else {
                s->flags |= (i == 4) ? 0x40 : 0x80;
            }
            setXY4(p, x, y, x + 0x10A, y, x, y + 0xC, x + 0x10A, y + 0xC);
        }
        if (s->flags == 0xFF) {
            s->flags = 0;
            s->pos = 30;
            g_ranking_shades[g_db_index ^ 1] = g_ranking_shades[g_db_index];
            s->state++;
        }
        break;
    case 4:
        if (--s->pos == 0) {
            s->timer = 0;
            s->pos = 0;
            s->state++;
        }
        break;
    case 5:
        s->timer++;
        b = 0xFF;
        a = b - s->timer * 4;
        if (a < 0) {
            a = 0;
        }
        b = b - s->timer * 2;
        if (b < 0) {
            b = 0;
        }
        for (i = 0; i < 6; i++) {
            p = &h->shadeB[i];
            SetSemiTrans(p, 1);
            p->r0 = a;
            p->g0 = a;
            p->b0 = a;
            p->r1 = a;
            p->g1 = a;
            p->b1 = a;
            p->r2 = b;
            p->g2 = b;
            p->b2 = b;
            p->r3 = b;
            p->g3 = b;
            p->b3 = b;
        }
        if (a <= 0 && b <= 0) {
            g_ranking_shades[g_db_index ^ 1] = g_ranking_shades[g_db_index];
            s->timer = 0;
            s->pos = 0;
            s->state++;
        }
        break;
    case 6:
    default:
        return 0;
    }
    g_ranking_ot = &g_db->ot[0x42];
    if (s->state != 0) {
        for (i = 0; i < 6; i++) {
            Ot_AddPrim(g_ranking_ot, &h->shadeB[i]);
        }
        if (s->state >= 5) {
            Ot_AddPrim(g_ranking_ot, &g_ranking_tpage_add2[g_db_index]);
        } else {
            Ot_AddPrim(g_ranking_ot, &g_ranking_tpage_sub2[g_db_index]);
        }
    } else {
        s->state++;
    }
    return 1;
}

void Ranking_DrawEntries(void) {
    char buf[128];
    s32 i;
    u32 grade;

    g_ranking_blink++;
    for (i = 0; i < 3; i++) {
        sprintf(buf, "%d", i + 1);
        Ranking_Print(g_ranking_pos[i].x, g_ranking_pos[i].y + 1, buf, 0);
        sprintf(buf, "%s", g_ranking[i].name);
        if (Ranking_FilterName(buf)) {
            Ranking_Print(g_ranking_pos[i].x + 0x28, g_ranking_pos[i].y + 1, buf, (g_ranking_blink & 4) ? 8 : 15);
        } else {
            Ranking_Print(g_ranking_pos[i].x + 0x28, g_ranking_pos[i].y + 1, buf, 0);
        }
        grade = g_ranking[i].grade;
        if (grade < 9) {
            sprintf(buf, "%d", 9 - grade);
            Ranking_Print(g_ranking_pos[i].x + 0x6E, g_ranking_pos[i].y + 1, buf, 0);
        } else if (grade >= 9 && grade < 19) {
            buf[0] = grade + 0x58;
            buf[1] = 0;
            if (grade == 18) {
                Ranking_PrintGrade(g_ranking_pos[i].x + 0x6E, g_ranking_pos[i].y + 1,
                                   buf, (g_ranking_blink & 4) ? 8 : 15);
            } else {
                Ranking_PrintGrade(g_ranking_pos[i].x + 0x6E, g_ranking_pos[i].y + 1, buf, 8);
            }
        } else {
            Ranking_Print(g_ranking_pos[i].x + 0x6E, g_ranking_pos[i].y + 1, "?", 0);
        }
        Ranking_Print(g_ranking_pos[i].x + 0xB1, g_ranking_pos[i].y + 1, Str_FromTime(g_ranking[i].time), 0);
    }
    for (i = 0; i < 3; i++) {
        sprintf(buf, "%d", i + 1);
        Ranking_Print(g_ranking_pos[i + 3].x, g_ranking_pos[i + 3].y + 1, buf, 0);
        sprintf(buf, "%s", g_ranking_today[i].name);
        if (Ranking_FilterName(buf)) {
            Ranking_Print(g_ranking_pos[i + 3].x + 0x28, g_ranking_pos[i + 3].y + 1,
                          buf, (g_ranking_blink & 4) ? 8 : 15);
        } else {
            Ranking_Print(g_ranking_pos[i + 3].x + 0x28, g_ranking_pos[i + 3].y + 1, buf, 0);
        }
        grade = g_ranking_today[i].grade;
        if (grade < 9) {
            sprintf(buf, "%d", 9 - grade);
            Ranking_Print(g_ranking_pos[i + 3].x + 0x6E, g_ranking_pos[i + 3].y + 1, buf, 0);
        } else if (grade >= 9 && grade < 19) {
            buf[0] = grade + 0x58;
            buf[1] = 0;
            if (grade == 18) {
                Ranking_PrintGrade(g_ranking_pos[i + 3].x + 0x6E, g_ranking_pos[i + 3].y + 1,
                                   buf, (g_ranking_blink & 4) ? 8 : 15);
            } else {
                Ranking_PrintGrade(g_ranking_pos[i + 3].x + 0x6E, g_ranking_pos[i + 3].y + 1, buf, 8);
            }
        } else {
            Ranking_Print(g_ranking_pos[i + 3].x + 0x6E, g_ranking_pos[i + 3].y + 1, "?", 0);
        }
        Ranking_Print(g_ranking_pos[i + 3].x + 0xB1, g_ranking_pos[i + 3].y + 1,
                      Str_FromTime(g_ranking_today[i].time), 0);
    }
    Ranking_DrawBravos();
}

char *g_ranking_blink_names[] = { "NIN", "KRB", "MEG", "AYA", "J99", "end" };

char *g_ranking_alias_names[] = { "TZW", "B G", "B.G", "ART", "end" };

s32 Ranking_FilterName(char *name) {
    s16 i;

    for (i = 0; strncmp(g_ranking_blink_names[i], "end", 3) != 0; i++) {
        if (strncmp(g_ranking_blink_names[i], name, 3) == 0) {
            return 1;
        }
    }
    for (i = 0; strncmp(g_ranking_alias_names[i], "end", 3) != 0; i++) {
        if (strncmp(g_ranking_alias_names[i], name, 3) == 0) {
            *(Name4 *)name = *(Name4 *)"SZK";
            return 0;
        }
    }
    return 0;
}

void Ranking_Draw(void) {
    HudShades *h = &g_ranking_shades[g_db_index];
    POLY_G4 *p;
    s32 i;
    s32 hit;

    Ranking_DrawFrame();
    Ranking_DrawEntries();
    g_ranking_ot = &g_db->ot[0x44];
    for (i = 0; i < 6; i++) {
        hit = 0;
        if (i < 3) {
            if (g_ranking[i].level >= g_section_levels[9]) {
                hit = 1;
            }
        } else if (g_ranking_today[i - 3].level >= g_section_levels[9]) {
            hit = 1;
        }
        p = &h->shadeA[i];
        if (hit) {
            SetSemiTrans(p, 1);
            p->g0 = 0x10;
            p->g1 = 0x10;
            p->g2 = 0x80;
            p->g3 = 0x80;
            p->r0 = 0;
            p->b0 = 0;
            p->r1 = 0;
            p->b1 = 0;
            p->r2 = 0;
            p->b2 = 0;
            p->r3 = 0;
            p->b3 = 0;
            Ot_AddPrim(g_ranking_ot + 1, p);
        }
    }
    Ot_AddPrim(g_ranking_ot + 1, &g_ranking_tpage_add1[g_db_index]);
    for (i = 0; i < 6; i++) {
        hit = 0;
        if (i < 3) {
            if (g_ranking[i].level >= g_section_levels[9]) {
                hit = 1;
            }
        } else if (g_ranking_today[i - 3].level >= g_section_levels[9]) {
            hit = 1;
        }
        p = &h->shadeA[i];
        if (!hit) {
            SetSemiTrans(p, 1);
            p->r0 = 8;
            p->g0 = 8;
            p->b0 = 8;
            p->r1 = 8;
            p->g1 = 8;
            p->b1 = 8;
            p->r2 = 0x80;
            p->g2 = 0x80;
            p->b2 = 0x80;
            p->r3 = 0x80;
            p->g3 = 0x80;
            p->b3 = 0x80;
            Ot_AddPrim(g_ranking_ot + 1, p);
        }
    }
    Ot_AddPrim(g_ranking_ot + 1, &g_ranking_tpage_sub1[g_db_index]);
    Background_Draw();
}

void Ranking_Print(u16 x, u16 y, u8 *str, u8 color) {
    u8 u;
    u8 v;
    SPRT *s;
    s16 start_x;
    s16 step;
    u8 c;

    s = &g_ranking_text_sprites[g_db_index][g_ranking_text_count[g_db_index]];
    start_x = x;
    step = 12;
    if (color == 0xFF) {
        step = 10;
        color = 0;
    }
    while (*str != 0) {
        if (*str == '\n') {
            x = start_x;
            y += 12;
            str++;
            continue;
        }
        c = *str;
        if (Ranking_GlyphUV(&u, &v, c) != 0 && c != ' ') {
            s->u0 = u;
            s->x0 = x;
            s->y0 = y;
            s->v0 = v;
            s->clut = g_ranking_cluts[color];
            if (Ranking_SetShaded(-1) == 0) {
                s->r0 = 0x80;
                s->g0 = 0x80;
                s->b0 = 0x80;
            } else {
                s->r0 = g_ranking_shade;
                s->g0 = g_ranking_shade;
                s->b0 = g_ranking_shade;
            }
            s++;
            g_ranking_text_count[g_db_index]++;
        }
        if (c == ':') {
            s16 narrow = step - 4;

            x += narrow;
        } else {
            x += step;
        }
        str++;
    }
}

void Ranking_PrintGrade(u16 x, u16 y, u8 *str, u8 color) {
    SPRT *s;
    s16 start_x;
    u8 c;

    s = &g_ranking_grade_sprites[g_db_index][g_ranking_grade_count[g_db_index]];
    start_x = x;
    while ((c = *str) != 0) {
        if (c == '\n') {
            x = start_x;
            y += 12;
            str++;
        } else {
            if (c >= 'a' && c <= 'j') {
                s->u0 = (c - 'a') * 16;
                s->v0 = 0x30;
                s->x0 = x;
                s->y0 = y;
                s->clut = g_ranking_cluts[color];
                g_ranking_grade_count[g_db_index]++;
                if (Ranking_SetShaded(-1) == 0) {
                    s->r0 = 0x80;
                    s->g0 = 0x80;
                    s->b0 = 0x80;
                } else {
                    s->r0 = g_ranking_shade;
                    s->g0 = g_ranking_shade;
                    s->b0 = g_ranking_shade;
                }
                s++;
            }
            str++;
            x += 16;
        }
    }
}

s32 Ranking_GlyphUV(u8 *u, u8 *v, u8 c) {
    s32 i;

    *v = 0;
    *u = 0;
    if (c >= 'A' && c <= 'Z') {
        if (c < 'V') {
            *u = (c - 'A') * 12;
            *v = 0;
        } else {
            *u = (c - 'V') * 12;
            *v = 12;
        }
        return 1;
    }
    if (c >= '0' && c <= '9') {
        *u = (c - '0') * 12;
        *v = 36;
        return 1;
    }
    for (i = 0; i < 10; i++) {
        if (c == g_ranking_symbols[i]) {
            *u = i * 12;
            *v = 24;
            return 1;
        }
    }
    if (c == 'y' || c == 'z') {
        *u = (c == 'y') ? 0x3C : 0x48;
        *v = 12;
        return 1;
    }
    if (c == ':') {
        *u = 0x79;
        *v = 36;
        return 1;
    }
    return 0;
}

s32 Ranking_SetShaded(s32 value) {
    if (value != -1) {
        g_ranking_shaded = value;
    }
    return g_ranking_shaded;
}

void Ranking_InitBravoIcons(void) {
    s32 i;
    s32 j;
    SprtGroup6 *g;
    SPRT *s;

    for (i = 0; i < 2; i++) {
        g = &g_ranking_bravo_icons[i];
        SetDrawTPage(&g->tpage, 0, 1, Tex_GetTPage(0));
        for (j = 0; j < 6; j++) {
            s = &g->sprt[j];
            SetSprt(s);
            SetShadeTex(s, 1);
            s->h = 0xC;
            s->w = 0xC;
            s->u0 = 0x10;
            s->v0 = 0xCF;
            s->b0 = 0x80;
            s->g0 = 0x80;
            s->r0 = 0x80;
            s->clut = Tex_GetClutRow(0, 0);
        }
    }
}

void Ranking_DrawBravos(void) {
    char buf[8];
    SprtGroup6 *g;
    SPRT *s;
    s32 i;
    s32 count;
    u8 val;
    s32 x;
    s32 y;

    count = 0;
    g = &g_ranking_bravo_icons[g_db_index];
    g_ranking_ot = &g_db->ot[0x44];
    for (i = 0; i < 6; i++) {
        if (i < 3) {
            val = g_ranking[i].bravos;
        } else {
            val = g_ranking_today[i - 3].bravos;
        }
        if (val != 0) {
            s = &g->sprt[i];
            x = g_ranking_pos[i].x;
            y = g_ranking_pos[i].y;
            sprintf(buf, "%d", val);
            Status_PrintSmall((u16)(x + 0x94), (u16)(y + 4), buf, NULL);
            s->x0 = x + 0x87;
            s->y0 = y + 1;
            Ot_AddPrim(g_ranking_ot, s);
            count++;
        }
    }
    if (count != 0) {
        Ot_AddPrim(g_ranking_ot, &g->tpage);
    }
}

u8 *g_ranking_symbols = "#$%&'.!?*_";

s32 g_ranking_shaded = 0;
