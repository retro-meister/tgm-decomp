#include "game.h"

extern char *D_8007A2A0[];

extern char *D_8007A0E4[3];
extern TimPos D_8007A0F0[3];
void func_80052F18(void);
void func_80029D44(u32 *addr, TimPos *pos);
typedef struct {
    u16 x;
    u16 y;
    s16 unk_04;
    s16 unk_06;
} Unk8007A0F0;
typedef struct {
    s32 unk_00;
    s16 unk_04;
    s16 unk_06;
} Unk8007A0F0_2;
u16 func_80058678(s32 a, s32 b);
extern u32 D_80160290[];
typedef struct {
    u8 grade;
    u8 pad_01[7];
    u32 time;
    u8 pad_0C[8];
} RankEntry;
extern RankEntry D_80170330[3];
extern RankEntry D_80171198[3];
extern u8 D_8007A108[2][3];
typedef struct {
    u8 state;
    u8 pad_01[3];
    s16 timer;
    s16 holdL;
    s16 holdR;
    s16 rptL;
    s16 rptR;
    char name[5];
    u8 unk_13;
    u8 pad_14[2];
    s16 cursor;
    s16 idx;
} NameEntry;
s32 func_800469F0(s32 value);
void func_80045088(void);
typedef struct {
    u8 pad_00[0x0E];
    char name[6];
} NameEntry_2;
s32 func_8005610C(const char *a, const char *b, s32 n);
typedef struct {
    u8 grade;
    char name[7];
    s32 score;
    u16 time;
    u8 unk_0E;
    u8 pad_0F[5];
} RankEntry_2;
typedef struct {
    RankEntry_2 e[3];
} RankTable;
typedef struct {
    u8 pad_00[0xE];
    char name[6];
    u8 rank;
} NameEntry_3;
typedef struct {
    u8 state;
    u8 pad_01[3];
    u16 unk_04;
    u16 unk_06;
    u8 pad_08[6];
    u8 name[8];
    s16 cursor;
} NameEntry_4;
typedef struct {
    u16 w;
} Str2;
typedef struct {
    s16 x;
    s16 y;
    u8 pad[0x18];
} Unk8007A188;
extern Unk8007A188 D_8007A188[4];
void func_80046524(u16 x, u16 y, char *str, s32 color);
s32 sprintf(char *buf, const char *fmt, ...);
typedef struct {
    s16 w;
    s16 h;
    s16 u;
    s16 v;
} SprtSpec;
typedef struct {
    SPRT sprt[2][13];
    DR_TPAGE tpage[2];
} Unk801602A0;
extern Unk801602A0 D_801602A0[2];
void func_80058844(SPRT *p, s32 abe);
void func_80058A40(DR_TPAGE *p, s32 dfe, s32 dtd, s32 tpage);
typedef struct {
    u8 pad_00[0x14];
    u8 unk_14;
} Unk52D1CArg0;
typedef struct {
    s16 x;
    s16 y;
} Pos2D;
extern u32 *D_80179768;
char *func_800295B8(u32 val);
void func_8005018C(u32 *ot, void *prim);

void func_800526CC(NameEntry_2 *e, PlayerState *arg1);
void func_800527B0(NameEntry_3 *n, PlayerState *p);
void func_80052A88(NameEntry_4 *entry, u8 player);
void func_80052BF8(s32 arg0);
void func_80052D1C(Unk52D1CArg0 *arg0, PlayerState *p);

void func_80051D44(void) {
    s32 i;

    func_80052F18();
    for (i = 0; i < 3;) {
        if (func_8003F4F4((void *)0x801C9000, D_8007A0E4[i]) >= 0) {
            func_80029D44((u32 *)0x801C9000, &D_8007A0F0[i]);
            i++;
        }
    }
}

u16 func_80051DCC(s32 arg0) {
    s16 x = ((Unk8007A0F0 *)&D_8007A0F0)[arg0].x;
    s16 y = ((Unk8007A0F0 *)&D_8007A0F0)[arg0].y;
    return ((0 & 3) << 7) | ((1 & 3) << 5) | ((y & 0x100) >> 4) | ((x & 0x3FF) >> 6) | ((y & 0x200) << 2);
}

u16 func_80051E10(s32 arg0) {
    return func_80058678(((Unk8007A0F0_2 *)&D_8007A0F0)[arg0].unk_04, ((Unk8007A0F0_2 *)&D_8007A0F0)[arg0].unk_06);
}

u16 func_80051E48(s32 arg0, s32 arg1) {
    return func_80058678(((Unk8007A0F0_2 *)&D_8007A0F0)[arg0].unk_04, ((Unk8007A0F0_2 *)&D_8007A0F0)[arg0].unk_06 + arg1);
}

u32 func_80051E80(s32 arg0) {
    D_80160290[0] = 0x801DC000;
    D_80160290[1] = 0x801DC022;
    return D_80160290[arg0];
}

u8 func_80051EB4(PlayerState *p) {
    u8 flags;
    s32 i;
    RankEntry *e;
    u8 *f;
    u32 grade;

    flags = 0;
    for (i = 0, grade = p->grade, f = D_8007A108[0], e = D_80170330; i < 3; f++, i++, e++) {
        if (e->grade < grade) {
            flags |= *f;
            break;
        }
        if (grade == e->grade && p->unk_58 < e->time) {
            flags |= *f;
            break;
        }
    }
    for (i = 0, grade = p->grade, f = D_8007A108[1], e = D_80171198; i < 3; f++, i++, e++) {
        if (e->grade < grade) {
            flags |= *f;
            break;
        }
        if (grade == e->grade && p->unk_58 < e->time) {
            flags |= *f;
            break;
        }
    }
    return flags;
}

char *D_8007A0E4[3] = { "TIM/T_FONT1.TIM", "TIM/T_FONT2.TIM", "TIM/T_FONT3.TIM" };

TimPos D_8007A0F0[3] = { { 384, 0, 0, 487 }, { 448, 0, 64, 487 }, { 512, 0, 128, 487 } };

u8 D_8007A108[2][3] = { { 1, 2, 4 }, { 0x10, 0x20, 0x40 } };

SprtSpec D_8007A110[13] = {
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

Pos2D D_8007A178[4][7] = {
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

char *D_8007A1E8[48] = {
    "A", "B", "C", "D", "E", "F", "G", "H", "I", "J", "K", "L", "M", "N", "O", "P", "Q", "R", "S",
    "T", "U", "V", "W", "X", "Y", "Z", "#", "$", "%", "&", "'", ".", "!", "?", "*", "_", "0", "1",
    "2", "3", "4", "5", "6", "7", "8", "9", "y", "z",
};

char *D_8007A2A8 = "ARK";

char *D_8007A2AC[] = {
    " ", "  ", "   ", "A", "AA", "AAA", "666", "AHO", "ASS", "AUM", "DIE", "ETA", "FUC", "FUK",
    "HIV", "IRA", "KKK", "OSI", "PEE", "PIS", "PLO", "SEX", "end",
};

u8 D_8007A308[7] = { 0, 6, 1, 0x0A, 2, 0x0B, 0x0C };

s32 func_80051F98(NameEntry *e, PlayerState *p) {
    if (e->state != 0) {
        func_80052D1C(e, p);
        func_80052A88(e, p->unk_34);
        if (e->state == 1) {
            if (--e->timer == 0) {
                e->name[e->cursor] = 'y';
                e->state = 2;
            }
        }
    }
    switch (e->state) {
    case 0:
        func_800469F0(0);
        if (D_801C1208 & 8) {
            e->unk_13 = 0;
            return 0;
        }
        func_8003F028(0, 9, -1);
        func_80052BF8(p->unk_34);
        e->timer = 1800;
        *(Str2 *)e->name = *(Str2 *)"A";
        e->holdL = !e->holdR;
        e->rptL = !e->rptR;
        e->cursor = 0;
        e->idx = 0;
        e->state++;
        break;
    case 1:
        if (!(D_801C2128[p->unk_34] & 0x10)) {
            if (D_801C2120[p->unk_34] & 0x80) {
                if (e->name[e->cursor] == 'y') {
                    e->state++;
                    break;
                }
                if (e->name[e->cursor] == 'z') {
                    if (e->cursor > 0) {
                        e->name[e->cursor] = 0;
                        if (--e->cursor == 0) {
                            e->idx = 0;
                            e->name[e->cursor] = *D_8007A1E8[0];
                        }
                    }
                } else if (e->cursor < 3) {
                    e->cursor++;
                }
                if (e->cursor == 3) {
                    e->idx = 46;
                    e->name[e->cursor] = *D_8007A2A0[0];
                } else {
                    e->name[e->cursor] = *D_8007A1E8[e->idx];
                }
                e->name[e->cursor + 1] = 0;
            }
        }
        if (!(D_801C2128[p->unk_34] & 0x80)) {
            if (D_801C2120[p->unk_34] & 0x10) {
                if (e->cursor > 0 && e->cursor < 4) {
                    e->name[e->cursor] = 0;
                    e->cursor--;
                }
            }
        }
        if (D_801C2128[p->unk_34] & 0x2000) {
            if (e->holdL < 30) {
                e->holdL++;
            }
        } else {
            e->holdL = 0;
        }
        if ((D_801C2128[p->unk_34] & 0x2000) && e->holdL >= 30) {
            if (e->rptL < 5) {
                e->rptL++;
            }
        }
        if ((D_801C2120[p->unk_34] & 0x2000) ||
            ((D_801C2128[p->unk_34] & 0x2000) && e->holdL >= 30)) {
            if ((D_801C2128[p->unk_34] & 0x2000) && e->holdL >= 30) {
                if (e->rptL < 5) {
                    break;
                }
                e->rptL = 0;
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
            e->name[e->cursor] = *D_8007A1E8[e->idx];
            e->name[e->cursor + 1] = 0;
        }
        if (D_801C2128[p->unk_34] & 0x8000) {
            if (e->holdR < 30) {
                e->holdR++;
            }
        } else {
            e->holdR = 0;
        }
        if ((D_801C2128[p->unk_34] & 0x8000) && e->holdR >= 30) {
            if (e->rptR < 5) {
                e->rptR++;
            }
        }
        if ((D_801C2120[p->unk_34] & 0x8000) ||
            ((D_801C2128[p->unk_34] & 0x8000) && e->holdR >= 30)) {
            if ((D_801C2128[p->unk_34] & 0x8000) && e->holdR >= 30) {
                if (e->rptR < 5) {
                    break;
                }
                e->rptR = 0;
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
            e->name[e->cursor] = *D_8007A1E8[e->idx];
            e->name[e->cursor + 1] = 0;
        }
        break;
    case 2:
        func_800526CC(e, p);
        func_800527B0(e, p);
        e->state++;
        break;
    case 3:
        func_80045088();
        e->holdL = 120;
        e->state++;
        break;
    case 4:
        if (--e->holdL == 0) {
            e->unk_13 = 0;
            return 0;
        }
        break;
    }
    return 1;
}

void func_800526CC(NameEntry_2 *e, PlayerState *arg1) {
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
    for (i = 0; func_8005610C(D_8007A2AC[i], "end", 3) != 0; i++) {
        if (func_8005610C(D_8007A2AC[i], e->name, 3) == 0) {
            strcpy(e->name, D_8007A2A8);
            break;
        }
    }
    if (strlen(e->name) == 0) {
        strcpy(e->name, D_8007A2A8);
    }
}

void func_800527B0(NameEntry_3 *n, PlayerState *p) {
    RankTable tmp;
    s32 i;
    u8 pos;

    pos = n->rank & 7;
    if (pos) {
        tmp = (*(RankTable *)&D_80170330);
        for (i = 0, pos >>= 1; i < 3; i++) {
            if (i == pos) {
                (*(RankTable *)&D_80170330).e[i].grade = p->grade;
                strcpy((*(RankTable *)&D_80170330).e[i].name, n->name);
                (*(RankTable *)&D_80170330).e[i].score = p->unk_58;
                (*(RankTable *)&D_80170330).e[i].time = p->unk_62;
                (*(RankTable *)&D_80170330).e[i].unk_0E = p->unk_35;
            } else if (i > pos) {
                (*(RankTable *)&D_80170330).e[i] = tmp.e[i - 1];
            } else {
                (*(RankTable *)&D_80170330).e[i] = tmp.e[i];
            }
        }
    }
    pos = n->rank & 0x70;
    if (pos) {
        tmp = (*(RankTable *)&D_80171198);
        for (i = 0, pos >>= 5; i < 3; i++) {
            if (i == pos) {
                (*(RankTable *)&D_80171198).e[i].grade = p->grade;
                strcpy((*(RankTable *)&D_80171198).e[i].name, n->name);
                (*(RankTable *)&D_80171198).e[i].score = p->unk_58;
                (*(RankTable *)&D_80171198).e[i].time = p->unk_62;
                (*(RankTable *)&D_80171198).e[i].unk_0E = p->unk_35;
            } else if (i > pos) {
                (*(RankTable *)&D_80171198).e[i] = tmp.e[i - 1];
            } else {
                (*(RankTable *)&D_80171198).e[i] = tmp.e[i];
            }
        }
    }
}

void func_80052A88(NameEntry_4 *entry, u8 player) {
    char buf[8];
    u16 timer;
    s32 x;
    s32 y;
    s32 i;
    s32 mode;
    Unk8007A188 *pos;

    if (entry->state != 1 && entry->state != 4) {
        return;
    }
    if (entry->state == 1) {
        timer = entry->unk_04;
    } else {
        timer = entry->unk_06;
    }

    mode = ((D_801C1208 & 0x100) != 0) ? 2 : 0;
    pos = &D_8007A188[mode + player];
    x = pos->x + 25;
    y = pos->y - 3;

    if (entry->state == 4) {
        func_80046524(x, y, (char *)entry->name, (timer & 2) ? 8 : 15);
        return;
    }

    for (i = 0; i < 4; i++) {
        u8 c = entry->name[i];
        if (c != 0) {
            sprintf(buf, "%c", c);
            if (i == entry->cursor) {
                func_80046524(x + i * 12, y, buf, (timer & 4) ? 8 : 15);
            } else {
                func_80046524(x + i * 12, y, buf, 8);
            }
        }
    }
}

void func_80052BF8(s32 arg0) {
    s32 i;
    s32 j;
    Unk801602A0 *p;
    SPRT *sp;
    SprtSpec *spec;

    for (i = 0; i < 2; i++) {
        p = &D_801602A0[i];
        func_80058A40(&p->tpage[arg0], 0, 1, func_80051DCC(1));
        for (j = 0; j < 13; j++) {
            spec = &D_8007A110[j];
            sp = &p->sprt[arg0][j];
            func_80058934(sp);
            func_80058844(sp, 1);
            sp->w = spec->w;
            sp->h = spec->h;
            sp->u0 = spec->u;
            sp->v0 = spec->v;
            sp->r0 = 0x80;
            sp->g0 = 0x80;
            sp->b0 = 0x80;
            sp->clut = func_80051E48(0, 0);
        }
    }
}

void func_80052D1C(Unk52D1CArg0 *arg0, PlayerState *p) {
    char buf[64];
    s32 i;
    s32 mode;
    u32 *ot;
    Unk801602A0 *hud;
    Pos2D *pos;
    SPRT *sp;

    ot = &D_80179768[0x1D];
    mode = ((D_801C1208 & 0x100) != 0) ? 2 : 0;
    hud = &D_801602A0[D_80179770];

    for (i = 0; i < 7; i++) {
        pos = &D_8007A178[mode + p->unk_34][i];
        if (i == 1) {
            if (arg0->unk_14 & 7) {
                D_8007A308[1] = ((arg0->unk_14 & 7) >> 1) + 3;
            } else {
                D_8007A308[1] = 6;
            }
        }
        if (i == 3) {
            if (arg0->unk_14 & 0x70) {
                D_8007A308[3] = ((arg0->unk_14 & 0x70) >> 5) + 7;
            } else {
                D_8007A308[3] = 10;
            }
        }
        sp = &hud->sprt[p->unk_34][D_8007A308[i]];
        sp->x0 = pos->x;
        sp->y0 = pos->y;
        func_8005018C(ot, sp);
    }
    func_8005018C(ot, &hud->tpage[p->unk_34]);

    pos = &D_8007A178[mode + p->unk_34][0];
    strcpy(buf, func_800295B8(p->unk_58));
    func_80046524(pos->x, 158, buf, 0xFF);
}

char *D_8007A310[] = {
    "\n", "\n",
    "\201@\203\214\203o\201[\215\266\211E\202\305\227\216\202\277\202\304\202\255\202\351\n",
    "\201@\203u\203\215\203b\203N\202\360\210\332\223\256\202\263\202\271\202\334\202\267\201B",
    NULL,
};

char *D_8007A324[] = { "\n", "The Tetraminos are\n", "moved horizontally\n", "by the lever.\n", NULL };

char *D_8007A338[] = {
    "\n", "\n", "\201@\203{\203^\203\223\202\305\203u\203\215\203b\203N\202\360\211\361\223]\n",
    "\201@\202\263\202\271\202\334\202\267\201B", NULL,
};

char *D_8007A34C[] = { "\n", "\n", "The Tetraminos are\n", "rotated by the buttons.\n", NULL };

char *D_8007A360[] = {
    "\n", "\n", "\201@\203\214\203o\201[\202\360\211\272\202\311\223\374\202\352\202\351\202\306\n",
    "\201@\221\201\202\255\227\216\202\277\202\334\202\267\201B", NULL,
};

char *D_8007A374[] = { "\n", "You can drop the blocks\n", "quickly by putting the\n", "lever down. \n", NULL };

char *D_8007A388[] = {
    "\n", "\n", "\201@\203\211\203C\203\223\202\360\202\273\202\353\202\246\202\351\202\306\201A\n",
    "\201@\203u\203\215\203b\203N\202\252\217\301\202\246\202\334\202\267\201B", NULL,
};

char *D_8007A39C[] = {
    "When an entire\n", "horizontal line is\n", "filled with blocks,\n", "the line clears from\n",
    "the screen.\n", NULL,
};

char *D_8007A3B4[] = {
    "\n", "\n",
    "\201@\203u\203\215\203b\203N\202\252\220\317\202\337\202\310\202\255\202\310\202\301\n",
    "\201@\202\275\202\347\203Q\201[\203\200\203I\201[\203o\201[\202\305\202\267\201B", NULL,
};

char *D_8007A3C8[] = { "\n", "If the stack of the\n", "blocks reaches the top,\n", "the game is over !\n", NULL };

char *D_8007A3DC[] = {
    "\n", "\n",
    "\201@\203u\203\215\203b\203N\202\252\212\256\221S\202\311\214\305\222\350\202\267\n",
    "\201@\202\351\202\334\202\305\202\311\216\236\212\324\202\252\202\240\202\350\202\334\202\267\201B",
    NULL,
};

char *D_8007A3F0[] = { "\n", "There is some time\n", "before the Tetramino\n", "becomes fixed.\n", NULL };

char *D_8007A404[] = {
    "\n", "\n",
    "\201@\214\305\222\350\202\263\202\352\202\351\202\334\202\305\202\314\216\236\212\324\202\311\n",
    "\201@\211\361\223]\202\340\202\305\202\253\202\334\202\267\201B", NULL,
};

char *D_8007A418[] = { "\n", "The Tetramino can be\n", "rotated before it\n", "becomes fixed.\n", NULL };

char *D_8007A42C[] = {
    "\n", "\201@\203u\203\215\203b\203N\202\252\227\216\202\277\202\304\202\255\202\351\221O\n",
    "\201@\202\311\201A\203{\203^\203\223\202\360\211\237\202\265\202\275\202\334\202\334\n",
    "\201@\202\311\202\265\202\304\202\250\202\255\202\306\201A\211\361\223]\202\265\202\275\n",
    "\201@\214`\202\305\227\216\202\277\202\304\202\253\202\334\202\267\201B\n", NULL,
};

char *D_8007A444[] = { "\n", "Hold the button to\n", "rotate the Tetramino\n", "before it starts falling.\n", NULL };

char *D_8007A458[] = {
    "\n",
    "\201@\214\305\222\350\202\263\202\352\202\351\202\334\202\305\202\314\212\324\202\311\201A\n",
    "\201@\202\244\202\334\202\255\211\361\223]\202\267\202\352\202\316\214\204\212\324\202\360\n",
    "\201@\226\204\202\337\202\351\202\261\202\306\202\252\202\305\202\253\202\334\202\267\201B\n",
    NULL,
};

char *D_8007A46C[] = {
    "If you can rotate\n", "properly before the\n", "Tetramino becomes\n", "fixed, then it is\n",
    "possible to put it\n", "in a tight spot.\n", NULL,
};

char *D_8007A488[] = {
    "\n", "\201@\203\214\203o\201[\202\306\211\361\223]\202\360\221g\202\335\215\207\202\355\n",
    "\201@\202\271\202\351\202\261\202\306\202\311\202\346\202\350\201A\214\204\212\324\202\360\n",
    "\201@\226\204\202\337\202\351\202\261\202\306\202\340\202\305\202\253\202\334\202\267\201B\n",
    NULL,
};

char *D_8007A49C[] = {
    "To fill tight spots,\n", "use the combination\n", "of the lever and\n", "rotation buttons.\n",
    NULL,
};

char **D_8007A4B0[] = { D_8007A310 };

char **D_8007A4B4 = D_8007A338;

char **D_8007A4B8 = D_8007A360;

char **D_8007A4BC = D_8007A388;

char **D_8007A4C0 = D_8007A3B4;

void *D_8007A4C4[] = { D_8007A3DC };

void *D_8007A4C8[] = { D_8007A404 };

char **D_8007A4CC = D_8007A42C;

void *D_8007A4D0[] = { D_8007A458 };

void *D_8007A4D4[] = { D_8007A488 };

char **D_8007A4D8[] = { D_8007A324 };

char **D_8007A4DC = D_8007A34C;

char **D_8007A4E0 = D_8007A374;

char **D_8007A4E4 = D_8007A39C;

char **D_8007A4E8 = D_8007A3C8;

void *D_8007A4EC[] = { D_8007A3F0 };

void *D_8007A4F0[] = { D_8007A418 };

char **D_8007A4F4 = D_8007A444;

void *D_8007A4F8[] = { D_8007A46C };

void *D_8007A4FC[] = { D_8007A49C };
