#include "game.h"


extern char *g_tex_files[3];
extern TimPos g_tex_pages[3];
void StaffRoll_Init(void);
void Tim_LoadAt(u32 *addr, TimPos *pos);
typedef struct {
    u16 x;
    u16 y;
    s16 unk_04;
    s16 unk_06;
} Unk8007A0F0;
u16 GetClut(s32 a, s32 b);
NameEntry *g_name_entries[4];
typedef struct {
    u8 grade;
    char name[7];
    s32 time;
    u16 level;
    u8 bravos;
    u8 pad_0F[5];
} RankEntry;
typedef struct {
    RankEntry e[3];
} RankTable;
extern RankTable g_ranking;
extern RankTable g_ranking_today;
extern u8 g_ranking_place_bits[2][3];
s32 Ranking_SetShaded(s32 value);
void Ranking_Save(void);
typedef struct {
    u16 w;
} Str2;
typedef struct {
    s16 w;
    s16 h;
    s16 u;
    s16 v;
} SprtSpec;
typedef struct {
    SPRT sprt[2][13];
    DR_TPAGE tpage[2];
} NameEntrySprites;
NameEntrySprites g_name_entry_sprites[2];
typedef struct {
    s16 x;
    s16 y;
} Pos2D;
char *Str_FromTime(u32 val);

void NameEntry_Sanitize(NameEntry *e, PlayerState *p);
void Ranking_Insert(NameEntry *n, PlayerState *p);
void NameEntry_DrawName(NameEntry *entry, u8 player);
void NameEntry_InitSprites(s32 player);
void NameEntry_DrawPanel(NameEntry *e, PlayerState *p);

void Tex_LoadAll(void) {
    s32 i;

    StaffRoll_Init();
    for (i = 0; i < 3;) {
        if (File_Load((void *)RAM_PTR(0x801C9000), g_tex_files[i]) >= 0) {
            Tim_LoadAt((u32 *)RAM_PTR(0x801C9000), &g_tex_pages[i]);
            i++;
        }
    }
}

u16 Tex_GetTPage(s32 id) {
    s16 x = ((Unk8007A0F0 *)&g_tex_pages)[id].x;
    s16 y = ((Unk8007A0F0 *)&g_tex_pages)[id].y;
    return ((0 & 3) << 7) | ((1 & 3) << 5) | ((y & 0x100) >> 4) | ((x & 0x3FF) >> 6) | ((y & 0x200) << 2);
}

u16 Tex_GetClut(s32 id) {
    return GetClut(((Unk8007A0F0 *)&g_tex_pages)[id].unk_04, ((Unk8007A0F0 *)&g_tex_pages)[id].unk_06);
}

u16 Tex_GetClutRow(s32 id, s32 row) {
    return GetClut(((Unk8007A0F0 *)&g_tex_pages)[id].unk_04, ((Unk8007A0F0 *)&g_tex_pages)[id].unk_06 + row);
}

NameEntry *NameEntry_Get(s32 player) {
    g_name_entries[0] = (NameEntry *)RAM_PTR(0x801DC000);
    g_name_entries[1] = (NameEntry *)RAM_PTR(0x801DC022);
    return g_name_entries[player];
}

u8 Ranking_FindPlaces(PlayerState *p) {
    u8 flags;
    s32 i;
    RankEntry *e;
    u8 *f;
    u32 grade;

    flags = 0;
    for (i = 0, grade = p->grade, f = g_ranking_place_bits[0], e = g_ranking.e; i < 3; f++, i++, e++) {
        if (e->grade < grade) {
            flags |= *f;
            break;
        }
        if (grade == e->grade && p->grade_time < e->time) {
            flags |= *f;
            break;
        }
    }
    for (i = 0, grade = p->grade, f = g_ranking_place_bits[1], e = g_ranking_today.e; i < 3; f++, i++, e++) {
        if (e->grade < grade) {
            flags |= *f;
            break;
        }
        if (grade == e->grade && p->grade_time < e->time) {
            flags |= *f;
            break;
        }
    }
    return flags;
}

char *g_tex_files[3] = { "TIM/T_FONT1.TIM", "TIM/T_FONT2.TIM", "TIM/T_FONT3.TIM" };

TimPos g_tex_pages[3] = { { 384, 0, 0, 487 }, { 448, 0, 64, 487 }, { 512, 0, 128, 487 } };

u8 g_ranking_place_bits[2][3] = { { 1, 2, 4 }, { 0x10, 0x20, 0x40 } };

SprtSpec g_name_entry_sprite_specs[13] = {
    { 62, 16, 0, 98 },
    { 32, 16, 80, 98 },
    { 24, 8, 120, 98 },
    { 75, 16, 0, 130 },
    { 75, 16, 75, 130 },
    { 75, 16, 150, 130 },
    { 75, 16, 0, 114 },
    { 75, 16, 0, 130 },
    { 75, 16, 75, 130 },
    { 75, 16, 150, 130 },
    { 75, 16, 0, 114 },
    { 44, 16, 160, 98 },
    { 75, 2, 74, 128 },
};

Pos2D g_name_entry_layout[4][7] = {
    {
        { 122, 44 },
        { 122, 64 },
        { 122, 90 },
        { 122, 110 },
        { 122, 188 },
        { 122, 136 },
        { 122, 171 },
    },
    {
        { 122, 44 },
        { 122, 64 },
        { 122, 90 },
        { 122, 110 },
        { 122, 188 },
        { 122, 136 },
        { 122, 171 },
    },
    { { 19, 44 }, { 19, 64 }, { 19, 90 }, { 19, 110 }, { 19, 188 }, { 19, 136 }, { 19, 171 } },
    {
        { 225, 44 },
        { 225, 64 },
        { 225, 90 },
        { 225, 110 },
        { 225, 188 },
        { 225, 136 },
        { 225, 171 },
    },
};

char *g_name_chars[48] = {
    "A", "B", "C", "D", "E", "F", "G", "H", "I", "J", "K", "L", "M", "N", "O", "P", "Q", "R", "S",
    "T", "U", "V", "W", "X", "Y", "Z", "#", "$", "%", "&", "'", ".", "!", "?", "*", "_", "0", "1",
    "2", "3", "4", "5", "6", "7", "8", "9", "y", "z",
};

char *g_name_default = "ARK";

char *g_name_banned[] = {
    " ", "  ", "   ", "A", "AA", "AAA", "666", "AHO", "ASS", "AUM", "DIE", "ETA", "FUC", "FUK",
    "HIV", "IRA", "KKK", "OSI", "PEE", "PIS", "PLO", "SEX", "end",
};

u8 g_name_entry_slots[7] = { 0, 6, 1, 0x0A, 2, 0x0B, 0x0C };

s32 NameEntry_Update(NameEntry *e, PlayerState *p) {
    if (e->state != 0) {
        NameEntry_DrawPanel(e, p);
        NameEntry_DrawName(e, p->index);
        if (e->state == 1) {
            if (--e->timer == 0) {
                e->name[e->cursor] = 'y';
                e->state = 2;
            }
        }
    }
    switch (e->state) {
    case 0:
        Ranking_SetShaded(0);
        if (g_mode_flags_latched & 8) {
            e->active = 0;
            return 0;
        }
        Sound_Play(0, 9, -1);
        NameEntry_InitSprites(p->index);
        e->timer = 1800;
        *(Str2 *)e->name = *(Str2 *)"A";
        e->hold_right = !e->hold_left;
        e->repeat_right = !e->repeat_left;
        e->cursor = 0;
        e->idx = 0;
        e->state++;
        break;
    case 1:
        if (!(g_pad_history[0].u.p[p->index] & 0x10)) {
            if (g_pad_pressed[p->index] & 0x80) {
                if (e->name[e->cursor] == 'y') {
                    e->state++;
                    break;
                }
                if (e->name[e->cursor] == 'z') {
                    if (e->cursor > 0) {
                        e->name[e->cursor] = 0;
                        if (--e->cursor == 0) {
                            e->idx = 0;
                            e->name[e->cursor] = *g_name_chars[0];
                        }
                    }
                } else if (e->cursor < 3) {
                    e->cursor++;
                }
                if (e->cursor == 3) {
                    e->idx = 46;
                    e->name[e->cursor] = *g_name_chars[46];
                } else {
                    e->name[e->cursor] = *g_name_chars[e->idx];
                }
                e->name[e->cursor + 1] = 0;
            }
        }
        if (!(g_pad_history[0].u.p[p->index] & 0x80)) {
            if (g_pad_pressed[p->index] & 0x10) {
                if (e->cursor > 0 && e->cursor < 4) {
                    e->name[e->cursor] = 0;
                    e->cursor--;
                }
            }
        }
        if (g_pad_history[0].u.p[p->index] & 0x2000) {
            if (e->hold_right < 30) {
                e->hold_right++;
            }
        } else {
            e->hold_right = 0;
        }
        if ((g_pad_history[0].u.p[p->index] & 0x2000) && e->hold_right >= 30) {
            if (e->repeat_right < 5) {
                e->repeat_right++;
            }
        }
        if ((g_pad_pressed[p->index] & 0x2000) ||
            ((g_pad_history[0].u.p[p->index] & 0x2000) && e->hold_right >= 30)) {
            if ((g_pad_history[0].u.p[p->index] & 0x2000) && e->hold_right >= 30) {
                if (e->repeat_right < 5) {
                    break;
                }
                e->repeat_right = 0;
            }
            if (e->cursor == 3) {
                e->idx = (e->idx == 47) ? 46 : 47;
            } else {
                if (++e->idx >= 48) {
                    e->idx = 0;
                }
                if (e->cursor == 0 && e->idx == 47) {
                    e->idx = 0;
                }
            }
            e->name[e->cursor] = *g_name_chars[e->idx];
            e->name[e->cursor + 1] = 0;
        }
        if (g_pad_history[0].u.p[p->index] & 0x8000) {
            if (e->hold_left < 30) {
                e->hold_left++;
            }
        } else {
            e->hold_left = 0;
        }
        if ((g_pad_history[0].u.p[p->index] & 0x8000) && e->hold_left >= 30) {
            if (e->repeat_left < 5) {
                e->repeat_left++;
            }
        }
        if ((g_pad_pressed[p->index] & 0x8000) ||
            ((g_pad_history[0].u.p[p->index] & 0x8000) && e->hold_left >= 30)) {
            if ((g_pad_history[0].u.p[p->index] & 0x8000) && e->hold_left >= 30) {
                if (e->repeat_left < 5) {
                    break;
                }
                e->repeat_left = 0;
            }
            if (e->cursor == 3) {
                e->idx = (e->idx == 47) ? 46 : 47;
            } else {
                if (--e->idx < 0) {
                    e->idx = 47;
                }
                if (e->cursor == 0 && e->idx == 47) {
                    e->idx = 46;
                }
            }
            e->name[e->cursor] = *g_name_chars[e->idx];
            e->name[e->cursor + 1] = 0;
        }
        break;
    case 2:
        NameEntry_Sanitize(e, p);
        Ranking_Insert(e, p);
        e->state++;
        break;
    case 3:
        Ranking_Save();
        e->hold_right = 120;
        e->state++;
        break;
    case 4:
        if (--e->hold_right == 0) {
            e->active = 0;
            return 0;
        }
        break;
    }
    return 1;
}

void NameEntry_Sanitize(NameEntry *e, PlayerState *p) {
    s32 i;

    for (i = 0; i < 5; i++) {
        if (e->name[i] == 'y') {
            e->name[i] = 0;
            break;
        }
        if (e->name[i] == '_') {
            e->name[i] = ' ';
        }
    }
    for (i = 0; strncmp(g_name_banned[i], "end", 3) != 0; i++) {
        if (strncmp(g_name_banned[i], e->name, 3) == 0) {
            strcpy(e->name, g_name_default);
            break;
        }
    }
    if (strlen(e->name) == 0) {
        strcpy(e->name, g_name_default);
    }
}

void Ranking_Insert(NameEntry *n, PlayerState *p) {
    RankTable tmp;
    s32 i;
    u8 pos;

    pos = n->rank & 7;
    if (pos) {
        tmp = g_ranking;
        for (i = 0, pos >>= 1; i < 3; i++) {
            if (i == pos) {
                g_ranking.e[i].grade = p->grade;
                strcpy(g_ranking.e[i].name, n->name);
                g_ranking.e[i].time = p->grade_time;
                g_ranking.e[i].level = p->level;
                g_ranking.e[i].bravos = p->bravos;
            } else if (i > pos) {
                g_ranking.e[i] = tmp.e[i - 1];
            } else {
                g_ranking.e[i] = tmp.e[i];
            }
        }
    }
    pos = n->rank & 0x70;
    if (pos) {
        tmp = g_ranking_today;
        for (i = 0, pos >>= 5; i < 3; i++) {
            if (i == pos) {
                g_ranking_today.e[i].grade = p->grade;
                strcpy(g_ranking_today.e[i].name, n->name);
                g_ranking_today.e[i].time = p->grade_time;
                g_ranking_today.e[i].level = p->level;
                g_ranking_today.e[i].bravos = p->bravos;
            } else if (i > pos) {
                g_ranking_today.e[i] = tmp.e[i - 1];
            } else {
                g_ranking_today.e[i] = tmp.e[i];
            }
        }
    }
}

void NameEntry_DrawName(NameEntry *entry, u8 player) {
    char buf[8];
    u16 timer;
    s32 x;
    s32 y;
    s32 i;
    s32 mode;
    Pos2D *pos;

    if (entry->state != 1 && entry->state != 4) {
        return;
    }
    if (entry->state == 1) {
        timer = entry->timer;
    } else {
        timer = entry->hold_right;
    }

    mode = ((g_mode_flags_latched & 0x100) != 0) ? 2 : 0;
    pos = &g_name_entry_layout[mode + player][4];
    x = pos->x + 25;
    y = pos->y - 3;

    if (entry->state == 4) {
        Ranking_Print(x, y, (char *)entry->name, (timer & 2) ? 8 : 15);
        return;
    }

    for (i = 0; i < 4; i++) {
        u8 c = entry->name[i];
        if (c != 0) {
            sprintf(buf, "%c", c);
            if (i == entry->cursor) {
                Ranking_Print(x + i * 12, y, buf, (timer & 4) ? 8 : 15);
            } else {
                Ranking_Print(x + i * 12, y, buf, 8);
            }
        }
    }
}

void NameEntry_InitSprites(s32 player) {
    s32 i;
    s32 j;
    NameEntrySprites *p;
    SPRT *sp;
    SprtSpec *spec;

    for (i = 0; i < 2; i++) {
        p = &g_name_entry_sprites[i];
        SetDrawTPage(&p->tpage[player], 0, 1, Tex_GetTPage(1));
        for (j = 0; j < 13; j++) {
            spec = &g_name_entry_sprite_specs[j];
            sp = &p->sprt[player][j];
            SetSprt(sp);
            SetShadeTex(sp, 1);
            sp->w = spec->w;
            sp->h = spec->h;
            sp->u0 = spec->u;
            sp->v0 = spec->v;
            sp->r0 = 0x80;
            sp->g0 = 0x80;
            sp->b0 = 0x80;
            sp->clut = Tex_GetClutRow(0, 0);
        }
    }
}

void NameEntry_DrawPanel(NameEntry *e, PlayerState *p) {
    char buf[64];
    s32 i;
    s32 mode;
    OT_TYPE *ot;
    NameEntrySprites *hud;
    Pos2D *pos;
    SPRT *sp;

    ot = &g_db->ot[1];
    mode = ((g_mode_flags_latched & 0x100) != 0) ? 2 : 0;
    hud = &g_name_entry_sprites[g_db_index];

    for (i = 0; i < 7; i++) {
        pos = &g_name_entry_layout[mode + p->index][i];
        if (i == 1) {
            if (e->rank & 7) {
                g_name_entry_slots[1] = ((e->rank & 7) >> 1) + 3;
            } else {
                g_name_entry_slots[1] = 6;
            }
        }
        if (i == 3) {
            if (e->rank & 0x70) {
                g_name_entry_slots[3] = ((e->rank & 0x70) >> 5) + 7;
            } else {
                g_name_entry_slots[3] = 10;
            }
        }
        sp = &hud->sprt[p->index][g_name_entry_slots[i]];
        sp->x0 = pos->x;
        sp->y0 = pos->y;
        Ot_AddPrim(ot, sp);
    }
    Ot_AddPrim(ot, &hud->tpage[p->index]);

    pos = &g_name_entry_layout[mode + p->index][0];
    strcpy(buf, Str_FromTime(p->grade_time));
    Ranking_Print(pos->x, 158, buf, 0xFF);
}

char *g_caption_move_ja[] = {
    "\n", "\n",
    "\201@\203\214\203o\201[\215\266\211E\202\305\227\216\202\277\202\304\202\255\202\351\n",
    "\201@\203u\203\215\203b\203N\202\360\210\332\223\256\202\263\202\271\202\334\202\267\201B",
    NULL,
};

char *g_caption_move_en[] = { "\n", "The Tetraminos are\n", "moved horizontally\n", "by the lever.\n", NULL };

char *g_caption_rotate_ja[] = {
    "\n", "\n", "\201@\203{\203^\203\223\202\305\203u\203\215\203b\203N\202\360\211\361\223]\n",
    "\201@\202\263\202\271\202\334\202\267\201B", NULL,
};

char *g_caption_rotate_en[] = { "\n", "\n", "The Tetraminos are\n", "rotated by the buttons.\n", NULL };

char *g_caption_drop_ja[] = {
    "\n", "\n", "\201@\203\214\203o\201[\202\360\211\272\202\311\223\374\202\352\202\351\202\306\n",
    "\201@\221\201\202\255\227\216\202\277\202\334\202\267\201B", NULL,
};

char *g_caption_drop_en[] = { "\n", "You can drop the blocks\n", "quickly by putting the\n", "lever down. \n", NULL };

char *g_caption_line_clear_ja[] = {
    "\n", "\n", "\201@\203\211\203C\203\223\202\360\202\273\202\353\202\246\202\351\202\306\201A\n",
    "\201@\203u\203\215\203b\203N\202\252\217\301\202\246\202\334\202\267\201B", NULL,
};

char *g_caption_line_clear_en[] = {
    "When an entire\n", "horizontal line is\n", "filled with blocks,\n", "the line clears from\n",
    "the screen.\n", NULL,
};

char *g_caption_game_over_ja[] = {
    "\n", "\n",
    "\201@\203u\203\215\203b\203N\202\252\220\317\202\337\202\310\202\255\202\310\202\301\n",
    "\201@\202\275\202\347\203Q\201[\203\200\203I\201[\203o\201[\202\305\202\267\201B", NULL,
};

char *g_caption_game_over_en[] = { "\n", "If the stack of the\n", "blocks reaches the top,\n", "the game is over !\n", NULL };

char *g_caption_lock_delay_ja[] = {
    "\n", "\n",
    "\201@\203u\203\215\203b\203N\202\252\212\256\221S\202\311\214\305\222\350\202\267\n",
    "\201@\202\351\202\334\202\305\202\311\216\236\212\324\202\252\202\240\202\350\202\334\202\267\201B",
    NULL,
};

char *g_caption_lock_delay_en[] = { "\n", "There is some time\n", "before the Tetramino\n", "becomes fixed.\n", NULL };

char *g_caption_lock_rotate_ja[] = {
    "\n", "\n",
    "\201@\214\305\222\350\202\263\202\352\202\351\202\334\202\305\202\314\216\236\212\324\202\311\n",
    "\201@\211\361\223]\202\340\202\305\202\253\202\334\202\267\201B", NULL,
};

char *g_caption_lock_rotate_en[] = { "\n", "The Tetramino can be\n", "rotated before it\n", "becomes fixed.\n", NULL };

char *g_caption_irs_ja[] = {
    "\n", "\201@\203u\203\215\203b\203N\202\252\227\216\202\277\202\304\202\255\202\351\221O\n",
    "\201@\202\311\201A\203{\203^\203\223\202\360\211\237\202\265\202\275\202\334\202\334\n",
    "\201@\202\311\202\265\202\304\202\250\202\255\202\306\201A\211\361\223]\202\265\202\275\n",
    "\201@\214`\202\305\227\216\202\277\202\304\202\253\202\334\202\267\201B\n", NULL,
};

char *g_caption_irs_en[] = { "\n", "Hold the button to\n", "rotate the Tetramino\n", "before it starts falling.\n", NULL };

char *g_caption_tight_spot_ja[] = {
    "\n",
    "\201@\214\305\222\350\202\263\202\352\202\351\202\334\202\305\202\314\212\324\202\311\201A\n",
    "\201@\202\244\202\334\202\255\211\361\223]\202\267\202\352\202\316\214\204\212\324\202\360\n",
    "\201@\226\204\202\337\202\351\202\261\202\306\202\252\202\305\202\253\202\334\202\267\201B\n",
    NULL,
};

char *g_caption_tight_spot_en[] = {
    "If you can rotate\n", "properly before the\n", "Tetramino becomes\n", "fixed, then it is\n",
    "possible to put it\n", "in a tight spot.\n", NULL,
};

char *g_caption_tight_spot_lever_ja[] = {
    "\n", "\201@\203\214\203o\201[\202\306\211\361\223]\202\360\221g\202\335\215\207\202\355\n",
    "\201@\202\271\202\351\202\261\202\306\202\311\202\346\202\350\201A\214\204\212\324\202\360\n",
    "\201@\226\204\202\337\202\351\202\261\202\306\202\340\202\305\202\253\202\334\202\267\201B\n",
    NULL,
};

char *g_caption_tight_spot_lever_en[] = {
    "To fill tight spots,\n", "use the combination\n", "of the lever and\n", "rotation buttons.\n",
    NULL,
};

char **g_demo_captions_ja[] = {
    g_caption_move_ja, g_caption_rotate_ja, g_caption_drop_ja, g_caption_line_clear_ja, g_caption_game_over_ja,
    g_caption_lock_delay_ja, g_caption_lock_rotate_ja, g_caption_irs_ja, g_caption_tight_spot_ja, g_caption_tight_spot_lever_ja,
};

char **g_demo_captions_en[] = {
    g_caption_move_en, g_caption_rotate_en, g_caption_drop_en, g_caption_line_clear_en, g_caption_game_over_en,
    g_caption_lock_delay_en, g_caption_lock_rotate_en, g_caption_irs_en, g_caption_tight_spot_en, g_caption_tight_spot_lever_en,
};
