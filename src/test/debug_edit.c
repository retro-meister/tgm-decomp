#include "game.h"
#include "gtemac.h"

typedef struct {
    char name[12];
    void (*fn)(void);
} DebugMenuItem;

u16 Task_Create(void (*fn)(void), s32 pool, u16 *done);
s32 g_play_count;
char g_debug_edit_label[16];
u16 g_pad_repeat[2];
SVECTOR *g_scratch_svec;
void Str_FromInt(char *buf, s32 x, s32 len);
void Task_Sleep(s32 frames);
void SetTile(TILE *p);

void Debug_DrawBox(TILE *tiles, s32 x, s32 y, s32 w, s32 h, s16 z);

void Debug_FieldEdit(s16 *done);

DebugMenuItem g_debug_menu[] = {
    { "FIELD EDIT", Debug_FieldEdit },
    { "", NULL },
};

void Debug_MenuTask(void) {
    TILE tiles[2];
    u16 done;
    s32 prev;
    u8 active;
    s16 sel;
    s32 pad;
    s32 now;
    s32 i;
    s32 color;

    active = 0;
    sel = 0;
    done = 0;
    prev = 0;
    while (1) {
        Task_Yield();
        if (!(g_debug_flags & 2)) {
            continue;
        }
        pad = g_pad_pressed[0] | g_pad_pressed[1];
        now = ZnSystemRead();
        if ((~prev & now & 1) && (g_pad_history[0].u.p[0] & 0x800)) {
            active ^= 1;
            if (active == 1) {
                g_mode_flags |= 2;
            } else {
                g_mode_flags &= ~2;
            }
            g_mode_flags_latched = g_mode_flags;
        }
        prev = now;
        if (!active) {
            continue;
        }
        if (pad & 0x1000) {
            sel--;
            if (sel < 0) {
                sel = 0;
                while (g_debug_menu[sel + 1].fn != NULL) {
                    sel++;
                }
            }
        }
        if (pad & 0x4000) {
            sel++;
            if (g_debug_menu[sel].fn == NULL) {
                sel = 0;
            }
        }
        for (i = 0; g_debug_menu[i].fn != NULL; i++) {
            color = (i == sel) * 2;
            Text_Print(0xA0 - strlen(g_debug_menu[i].name) * 4, 0x80 + i * 8, g_debug_menu[i].name, color);
        }
        Debug_DrawBox(tiles, 0x74, 0x80, 0x58, (s16)(i * 8), 5);
        if (!(pad & 0x20)) {
            continue;
        }
        done = Task_Create(g_debug_menu[sel].fn, 1, &done);
        if (!done) {
            continue;
        }
        while (done != 0) {
            Task_Yield();
        }
    }
}

void Debug_FieldEdit(s16 *done) {
    TILE box[2];
    TILE cursor[2];
    u8 sel;
    u8 who;
    u16 edit;
    u16 held;
    PlayerState *p;
    TILE *t;
    u8 row;
    u8 col;
    u8 mode;
    u16 trg;
    u16 rep;
    s32 i;
    s32 x;
    s32 y;
    s32 cur;
    s32 c;
    u8 color;

    for (cur = 0; cur < 2; cur++) {
        SetLineF2(&cursor[cur]);
        c = 0x96 + cur * 0x69;
        cursor[cur].r0 = c;
        cursor[cur].g0 = c;
        cursor[cur].b0 = 0xFF;
    }
    col = 1;
    row = 1;
    sel = 0;
    who = 0;
    edit = 0;
    while (g_mode_flags_latched & 2) {
        Task_Yield();
        if ((g_pad_pressed[0] | g_pad_pressed[1]) & 0x100) {
            p->field[row][col] = held;
            who = 1 - who;
            held = ((PlayerState *)p->other)->field[row][col];
        }
        trg = g_pad_history[0].u.p[0] | g_pad_history[0].u.p[1];
        mode = (trg >> 3) & 1;
        p = &g_players[who];
        if (trg & 2) {
            mode = 2;
        }
        if (trg & 0x10) {
            mode = 3;
        }
        if (mode != 3) {
            p->field[row][col] = held;
        }
        rep = g_pad_repeat[0] | g_pad_repeat[1];
        if (mode != 0) {
            if (rep & 0x1000) {
                sel += 2;
            }
            if (rep & 0x4000) {
                sel += 1;
            }
            sel %= 3;
            switch (mode) {
            case 1:
                x = p->next_piece;
                break;
            case 2:
                x = p->piece;
                break;
            default:
                x = edit;
                break;
            }
            y = x;
            switch (sel) {
            case 0:
                y &= 0xF;
                if (rep & 0x2000) {
                    y++;
                }
                if (rep & 0x8000) {
                    y--;
                }
                if (y < 0) {
                    y = 8;
                }
                if (y == 9) {
                    y = 0;
                }
                x = (x & ~0xF) | y;
                break;
            case 1:
                y &= 0xF0;
                if (rep & 0x2000) {
                    y += 0x10;
                }
                if (rep & 0x8000) {
                    y -= 0x10;
                }
                if (y < 0) {
                    y = 0x60;
                }
                if (y == 0x70) {
                    y = 0;
                }
                x = (x & ~0xF0) | y;
                break;
            case 2:
                if (rep & 0xA000) {
                    x ^= 0x100;
                }
                break;
            }
            switch (mode) {
            case 1:
                p->next_piece = x;
                break;
            case 2:
                p->piece = x;
                break;
            default:
                edit = x;
                break;
            }
        } else {
            if ((rep & 0x1000) && row < 20) {
                row++;
            }
            if ((rep & 0x4000) && row >= 2) {
                row--;
            }
            if ((rep & 0x8000) && col >= 2) {
                col--;
            }
            if ((rep & 0x2000) && col < 10) {
                col++;
            }
            if ((g_pad_history[0].u.p[0] | g_pad_history[0].u.p[1]) & 0x20) {
                p->field[row][col] = edit;
            }
            if ((g_pad_history[0].u.p[0] | g_pad_history[0].u.p[1]) & 0x80) {
                p->field[row][col] = 0;
            }
        }
        if (mode == 3) {
            p->field[row][col] = edit;
        } else {
            held = p->field[row][col];
        }
        SetRotMatrix(&p->mat);
        SetTransMatrix(&p->mat);
        switch (mode) {
        case 1:
            x = 5;
            y = 22;
            break;
        case 2:
            x = p->x.w.hi + 1;
            y = p->y.w.hi - 2;
            break;
        default:
            x = col;
            y = row;
            break;
        }
        if (mode != 3) {
            g_scratch_svec->vz = 5;
            g_scratch_svec->vy = y * 14 + 7;
            g_scratch_svec->vx = (x - 6) * 14 + 7;
            t = &cursor[g_db_index];
            gte_ldv0(g_scratch_svec);
            gte_rtps();
            gte_stsxy(&t->x0);
            if (g_mode_flags_latched & 0x100) {
                t->w = 0xA0;
            } else if (g_mode_flags_latched & 8) {
                t->w = 0xA0;
            } else {
                t->w = 0x3C;
            }
            if (who) {
                t->w += 0x22;
            } else {
                t->w -= 0x22;
            }
            t->h = 0x8E;
            addPrim(&g_db->ot[5], t);
        }
        switch (mode) {
        case 1:
            cur = p->next_piece;
            break;
        case 2:
            cur = p->piece;
            break;
        case 3:
            cur = edit;
            break;
        default:
            cur = p->field[row][col];
            break;
        }
        if (g_mode_flags_latched & 0x100) {
            x = 0xA0;
        } else {
            x = 0x3C;
            if (g_mode_flags_latched & 8) {
                x = 0xA0;
            }
        }
        x -= 0x1E;
        y = 0x90;
        for (i = 0; i < 3; i++) {
            switch (i) {
            case 0:
                strcpy(g_debug_edit_label, "KIND:");
                Str_FromInt(g_debug_edit_label + 5, cur & 0xF, 2);
                break;
            case 1:
                strcpy(g_debug_edit_label, "ATTR:");
                Str_FromInt(g_debug_edit_label + 5, (cur & 0xF0) >> 4, 2);
                break;
            case 2:
                strcpy(g_debug_edit_label, "ITEM:");
                if (cur & 0x100) {
                    strcat(g_debug_edit_label, "ON");
                } else {
                    strcat(g_debug_edit_label, "OFF");
                }
                break;
            }
            color = sel == i ? (mode != 0) * 2 : 0;
            Text_Print(x, y + i * 8, g_debug_edit_label, color);
        }
        Debug_DrawBox(box, (s16)x, (s16)y, 0x40, 0x18, 5);
        if ((g_pad_pressed[0] | g_pad_pressed[1]) & 0x40) {
            break;
        }
    }
    Task_Sleep(2);
    *done = 0;
}

void Debug_DrawBox(TILE *tiles, s32 x, s32 y, s32 w, s32 h, s16 z) {
    TILE *p = &tiles[g_db_index];
    s16 x0 = x - 2;
    s16 y0 = y - 2;
    s16 tw = w + 4;
    s16 th = h + 4;

    SetTile(p);
    p->b0 = 0x78;
    p->r0 = 0;
    p->g0 = 0;
    p->x0 = x0;
    p->y0 = y0;
    p->w = tw;
    p->h = th;
    addPrim(&g_db->ot[z], p);
}
