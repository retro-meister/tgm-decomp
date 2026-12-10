#include "game.h"
#include "psyq.h"

typedef struct {
    LINE_F2 line[2];
} GridLine;

typedef struct {
    GridLine lines[49];
    s32 seq;
} Grid;

#define GRID ((Grid *)RAM_PTR(0x801E6000))
typedef struct {
    POLY_F4 poly[2];
} Bar;

#define BARS ((Bar *)RAM_PTR(0x801E6000))
extern u8 g_sfx_entries[];
extern u8 g_vab_header[];
extern u8 g_vab_body[];
void Sound_LoadVab(s32 i, void *header, void *body, void *table);
extern u32 g_play_count;
extern u32 g_vs_play_time;
extern u32 g_vs_play_count;
extern u32 g_play_time;
void RotTrans(SVECTOR *v0, VECTOR *v1, s32 *flag);
typedef struct {
    s16 x;
    s16 y;
} LeverPos;

void ZnCoinOutSet2(s32);
void ZnCoinOutClear2(s32);

u16 g_debug_unlock_code[] = {
    0x0010, 0x0010, 0x0020, 0x0040, 8, 0x0010, 8, 0x0010, 8, 8, 0x0080, 0x0010, 0x0080, 0x0020,
    0x0020, 0x0080, 2, 0x0010, 0x0010, 0x0020, 0x0040, 8, 0x0010, 8, 0x0010, 8, 8, 0x0080, 0x0010,
    0x0080, 0x0020, 0x0020, 0x0080, 2, 0xFFFF, 0,
};

s16 g_sound_test_codes[9] = { 0x408, 0x409, 0x400, 0x410, 0x411, 0x420, 0x421, 0x422, 0x423 };

u32 g_lever_masks[8] = { 0x1000, 0x4000, 0x8000, 0x2000, 0x9000, 0x3000, 0xC000, 0x6000 };

s32 g_shot_bits[3] = { 128, 16, 8 };

s32 g_unused_shot_bits[] = { 64, 32, 2 };

LeverPos g_lever_layout[8] = { { 0, 0 }, { 0, 2 }, { -1, 1 }, { 1, 1 }, { -1, 0 }, { 1, 0 }, { -1, 2 }, { 1, 2 } };

void Test_UnusedIo(void) {
    s32 i;

    SetDispMask(1);
    Text_Print(0xBC, 0x18, "**** I/O TEST ****", 0);
    Text_Print(0x94, 0xE0, "Exit .. Push Start & Select", 6);
    sprintf((char *)HW_PTR(0x1F800000), "LEVER");
    Text_Print(0x78, 0x28, (char *)HW_PTR(0x1F800000), 6);
    sprintf((char *)HW_PTR(0x1F800000), "%d", (g_pad_history[0].u.p[0] >> 12) & 1);
    Text_Print(0x78, 0x30, (char *)HW_PTR(0x1F800000), 0);
    sprintf((char *)HW_PTR(0x1F800000), "%d", (g_pad_history[0].u.p[0] >> 14) & 1);
    Text_Print(0x78, 0x40, (char *)HW_PTR(0x1F800000), 0);
    sprintf((char *)HW_PTR(0x1F800000), "%d", (g_pad_history[0].u.p[0] >> 13) & 1);
    Text_Print(0x80, 0x38, (char *)HW_PTR(0x1F800000), 0);
    sprintf((char *)HW_PTR(0x1F800000), "%d", g_pad_history[0].u.p[0] >> 15);
    Text_Print(0x70, 0x38, (char *)HW_PTR(0x1F800000), 0);
    sprintf((char *)HW_PTR(0x1F800000), "SHOT");
    Text_Print(0x78, 0x58, (char *)HW_PTR(0x1F800000), 6);
    sprintf((char *)HW_PTR(0x1F800000), "UP     %d", (g_pad_history[0].u.p[0] >> 4) & 1);
    Text_Print(0x78, 0x60, (char *)HW_PTR(0x1F800000), 0);
    sprintf((char *)HW_PTR(0x1F800000), "DOWN   %d", (g_pad_history[0].u.p[0] >> 6) & 1);
    Text_Print(0x78, 0x68, (char *)HW_PTR(0x1F800000), 0);
    sprintf((char *)HW_PTR(0x1F800000), "RIGHT  %d", (g_pad_history[0].u.p[0] >> 5) & 1);
    Text_Print(0x78, 0x70, (char *)HW_PTR(0x1F800000), 0);
    sprintf((char *)HW_PTR(0x1F800000), "LEFT   %d", (g_pad_history[0].u.p[0] >> 7) & 1);
    Text_Print(0x78, 0x78, (char *)HW_PTR(0x1F800000), 0);
    sprintf((char *)HW_PTR(0x1F800000), "R1     %d", (g_pad_history[0].u.p[0] >> 3) & 1);
    Text_Print(0x78, 0x80, (char *)HW_PTR(0x1F800000), 0);
    sprintf((char *)HW_PTR(0x1F800000), "R2     %d", (g_pad_history[0].u.p[0] >> 1) & 1);
    Text_Print(0x78, 0x88, (char *)HW_PTR(0x1F800000), 0);
    sprintf((char *)HW_PTR(0x1F800000), "L1     %d", (g_pad_history[0].u.p[0] >> 2) & 1);
    Text_Print(0x78, 0x90, (char *)HW_PTR(0x1F800000), 0);
    sprintf((char *)HW_PTR(0x1F800000), "L2     %d", g_pad_history[0].u.p[0] & 1);
    Text_Print(0x78, 0x98, (char *)HW_PTR(0x1F800000), 0);
    sprintf((char *)HW_PTR(0x1F800000), "SELECT %d", (g_pad_history[0].u.p[0] >> 8) & 1);
    Text_Print(0x78, 0xA0, (char *)HW_PTR(0x1F800000), 0);
    sprintf((char *)HW_PTR(0x1F800000), "START  %d", (g_pad_history[0].u.p[0] >> 11) & 1);
    Text_Print(0x78, 0xA8, (char *)HW_PTR(0x1F800000), 0);
    sprintf((char *)HW_PTR(0x1F800000), "LEVER");
    Text_Print(0xC8, 0x28, (char *)HW_PTR(0x1F800000), 6);
    sprintf((char *)HW_PTR(0x1F800000), "UP     %d", (g_pad_history[0].u.p[1] >> 12) & 1);
    Text_Print(0xC8, 0x30, (char *)HW_PTR(0x1F800000), 0);
    sprintf((char *)HW_PTR(0x1F800000), "DOWN   %d", (g_pad_history[0].u.p[1] >> 14) & 1);
    Text_Print(0xC8, 0x38, (char *)HW_PTR(0x1F800000), 0);
    sprintf((char *)HW_PTR(0x1F800000), "RIGHT  %d", (g_pad_history[0].u.p[1] >> 13) & 1);
    Text_Print(0xC8, 0x40, (char *)HW_PTR(0x1F800000), 0);
    sprintf((char *)HW_PTR(0x1F800000), "LEFT   %d", g_pad_history[0].u.p[1] >> 15);
    Text_Print(0xC8, 0x48, (char *)HW_PTR(0x1F800000), 0);
    sprintf((char *)HW_PTR(0x1F800000), "SHOT");
    Text_Print(0xC8, 0x58, (char *)HW_PTR(0x1F800000), 6);
    sprintf((char *)HW_PTR(0x1F800000), "UP     %d", (g_pad_history[0].u.p[1] >> 4) & 1);
    Text_Print(0xC8, 0x60, (char *)HW_PTR(0x1F800000), 0);
    sprintf((char *)HW_PTR(0x1F800000), "DOWN   %d", (g_pad_history[0].u.p[1] >> 6) & 1);
    Text_Print(0xC8, 0x68, (char *)HW_PTR(0x1F800000), 0);
    sprintf((char *)HW_PTR(0x1F800000), "RIGHT  %d", (g_pad_history[0].u.p[1] >> 5) & 1);
    Text_Print(0xC8, 0x70, (char *)HW_PTR(0x1F800000), 0);
    sprintf((char *)HW_PTR(0x1F800000), "LEFT   %d", (g_pad_history[0].u.p[1] >> 7) & 1);
    Text_Print(0xC8, 0x78, (char *)HW_PTR(0x1F800000), 0);
    sprintf((char *)HW_PTR(0x1F800000), "R1     %d", (g_pad_history[0].u.p[1] >> 3) & 1);
    Text_Print(0xC8, 0x80, (char *)HW_PTR(0x1F800000), 0);
    sprintf((char *)HW_PTR(0x1F800000), "R2     %d", (g_pad_history[0].u.p[1] >> 1) & 1);
    Text_Print(0xC8, 0x88, (char *)HW_PTR(0x1F800000), 0);
    sprintf((char *)HW_PTR(0x1F800000), "L1     %d", (g_pad_history[0].u.p[1] >> 2) & 1);
    Text_Print(0xC8, 0x90, (char *)HW_PTR(0x1F800000), 0);
    sprintf((char *)HW_PTR(0x1F800000), "L2     %d", g_pad_history[0].u.p[1] & 1);
    Text_Print(0xC8, 0x98, (char *)HW_PTR(0x1F800000), 0);
    sprintf((char *)HW_PTR(0x1F800000), "SELECT %d", (g_pad_history[0].u.p[1] >> 8) & 1);
    Text_Print(0xC8, 0xA0, (char *)HW_PTR(0x1F800000), 0);
    sprintf((char *)HW_PTR(0x1F800000), "START  %d", (g_pad_history[0].u.p[1] >> 11) & 1);
    Text_Print(0xC8, 0xA8, (char *)HW_PTR(0x1F800000), 0);

    if ((g_pad_history[0].u.p[0] & 0x900) == 0x900 || (g_pad_history[0].u.p[1] & 0x900) == 0x900) {
        g_cur_thread->state[0]--;
        for (i = 1; i < 7; i++) {
            g_cur_thread->state[i] = 0;
        }
    }
}

void Test_CrossHatch(void) {
    OT_TYPE *ot;
    s32 i;
    LINE_F2 *l;
    Grid *g;
    GridLine *p;

    g = GRID;
    p = GRID->lines;
    ot = &g_db->ot[0x405];
    switch (g_cur_thread->state[2]) {
    case 0:
        g_cur_thread->state[2] = 1;
        setRGB0(&DB_BUF[0].draw, 0, 0, 0);
        setRGB0(&DB_BUF[1].draw, 0, 0, 0);
        SetLineF2(&g->lines[47].line[0]);
        g->lines[47].line[0].r0 = 0xFF;
        g->lines[47].line[0].g0 = 0;
        g->lines[47].line[0].b0 = 0;
        g->lines[47].line[0].x0 = 0x1FF;
        g->lines[47].line[0].y0 = 0;
        g->lines[47].line[0].x1 = 0x1FF;
        g->lines[47].line[0].y1 = 0xF0;
        g->lines[47].line[1] = g->lines[47].line[0];
        SetLineF2(&g->lines[48].line[0]);
        g->lines[48].line[0].r0 = 0xFF;
        g->lines[48].line[0].g0 = 0;
        g->lines[48].line[0].b0 = 0;
        g->lines[48].line[0].x0 = 0;
        g->lines[48].line[0].y0 = 0xEF;
        g->lines[48].line[0].x1 = 0x1FF;
        g->lines[48].line[0].y1 = 0xEF;
        g->lines[48].line[1] = g->lines[48].line[0];
        for (i = 0; i < 15; i++) {
            l = &p[i].line[0];
            SetLineF2(l);
            if (i == 0 || i == 15 || i == 2 || i == 13) {
                l->r0 = 0xFF;
                l->g0 = 0;
                l->b0 = 0;
            } else {
                l->r0 = 0xFF;
                l->g0 = 0xFF;
                l->b0 = 0xFF;
            }
            l->x0 = 0;
            l->y0 = i * 16;
            l->x1 = 0x200;
            l->y1 = i * 16;
            p[i].line[1] = *l;
        }
        for (i = 15; i < 47; i++) {
            l = &p[i].line[0];
            SetLineF2(l);
            if (i == 15 || i == 47 || i == 17 || i == 45) {
                l->r0 = 0xFF;
                l->g0 = 0;
                l->b0 = 0;
            } else {
                l->r0 = 0xFF;
                l->g0 = 0xFF;
                l->b0 = 0xFF;
            }
            l->x0 = (i - 15) * 16;
            l->y0 = 0;
            l->x1 = (i - 15) * 16;
            l->y1 = 0xF0;
            p[i].line[1] = *l;
        }
        g->seq = 0;
    case 1:
        for (i = 0; i < 49; i++, p++) {
            Ot_AddPrim(ot, &p->line[g_db_index]);
        }
        i = g_pad_pressed[0] & 0xF0FA;
        if (i != 0) {
            if (i == g_debug_unlock_code[g->seq]) {
                g->seq++;
            } else {
                g->seq = 0;
            }
        }
        if (g_debug_unlock_code[g->seq] == 0xFFFF) {
            g_debug_flags |= 2;
        }
        break;
    }
    Text_Print(0xA0, 0x18, "5. D O T  C R O S S  H A T C H", 0);
    Text_Print(0xA0, 0xD8, "EXIT = 1P START & SHOT1", 0);
    if (g_debug_flags & 2) {
        Text_Print(0x14, 0xBD, "PUB ON", 6);
    }
    if ((g_pad_history[0].u.p[0] & 0x880) == 0x880) {
        g_cur_thread->state[0]--;
        for (i = 1; i < 7; i++) {
            g_cur_thread->state[i] = 0;
        }
    }
}

void Test_Color(void) {
    OT_TYPE *ot;
    s32 i;
    POLY_F4 *q;
    Bar *p;

    p = BARS;
    ot = &g_db->ot[0x405];
    switch (g_cur_thread->state[2]) {
    case 0:
        g_cur_thread->state[2] = 1;
        setRGB0(&DB_BUF[0].draw, 0, 0, 0);
        setRGB0(&DB_BUF[1].draw, 0, 0, 0);
        for (i = 0; i < 32; i++) {
            q = &p[i].poly[0];
            SetPolyF4(q);
            q->x0 = 0x60 + i * 10;
            q->y0 = 0x3B;
            q->x1 = 0x6A + i * 10;
            q->y1 = 0x3B;
            q->x2 = 0x60 + i * 10;
            q->y2 = 0x53;
            q->x3 = 0x6A + i * 10;
            q->y3 = 0x53;
            if (i == 31) {
                p[i].poly[0].r0 = 0xFF;
                p[i].poly[0].g0 = 0;
                p[i].poly[0].b0 = 0;
            } else {
                q->r0 = i * 8;
                q->g0 = 0;
                q->b0 = 0;
            }
            p[i].poly[1] = p[i].poly[0];
        }
        for (i = 0; i < 32; i++) {
            q = &(p + i)[32].poly[0];
            SetPolyF4(q);
            q->x0 = 0x60 + i * 10;
            q->y0 = 0x57;
            q->x1 = 0x6A + i * 10;
            q->y1 = 0x57;
            q->x2 = 0x60 + i * 10;
            q->y2 = 0x6F;
            q->x3 = 0x6A + i * 10;
            q->y3 = 0x6F;
            if (i == 31) {
                p[i + 32].poly[0].r0 = 0;
                p[i + 32].poly[0].g0 = 0xFF;
                p[i + 32].poly[0].b0 = 0;
            } else {
                q->r0 = 0;
                q->g0 = i * 8;
                q->b0 = 0;
            }
            p[i + 32].poly[1] = p[i + 32].poly[0];
        }
        for (i = 0; i < 32; i++) {
            q = &(p + i)[64].poly[0];
            SetPolyF4(q);
            q->x0 = 0x60 + i * 10;
            q->y0 = 0x73;
            q->x1 = 0x6A + i * 10;
            q->y1 = 0x73;
            q->x2 = 0x60 + i * 10;
            q->y2 = 0x8B;
            q->x3 = 0x6A + i * 10;
            q->y3 = 0x8B;
            if (i == 31) {
                p[i + 64].poly[0].r0 = 0;
                p[i + 64].poly[0].g0 = 0;
                p[i + 64].poly[0].b0 = 0xFF;
            } else {
                q->r0 = 0;
                q->g0 = 0;
                q->b0 = i * 8;
            }
            p[i + 64].poly[1] = p[i + 64].poly[0];
        }
        for (i = 0; i < 32; i++) {
            q = &(p + i)[96].poly[0];
            SetPolyF4(q);
            q->x0 = 0x60 + i * 10;
            q->y0 = 0x8F;
            q->x1 = 0x6A + i * 10;
            q->y1 = 0x8F;
            q->x2 = 0x60 + i * 10;
            q->y2 = 0xA7;
            q->x3 = 0x6A + i * 10;
            q->y3 = 0xA7;
            if (i == 31) {
                p[i + 96].poly[0].r0 = 0xFF;
                p[i + 96].poly[0].g0 = 0xFF;
                p[i + 96].poly[0].b0 = 0xFF;
            } else {
                q->r0 = i * 8;
                q->g0 = i * 8;
                q->b0 = i * 8;
            }
            p[i + 96].poly[1] = p[i + 96].poly[0];
        }
    case 1:
        for (i = 0; i < 128; i++, p++) {
            Ot_AddPrim(ot, &p->poly[g_db_index]);
        }
        for (i = 0; i < 16; i++) {
            sprintf((char *)HW_PTR(0x1F800000), "%x", i);
            Text_Print(0x6A + i * 20, 0x32, (char *)HW_PTR(0x1F800000), 0);
        }
        for (i = 0; i < 15; i++) {
            sprintf((char *)HW_PTR(0x1F800000), "+", i);
            Text_Print(0x74 + i * 20, 0x32, (char *)HW_PTR(0x1F800000), 0);
        }
        break;
    }
    Text_Print(0xB8, 0x18, "4. C O L O R  T E S T", 0);
    Text_Print(0xA0, 0xD8, "EXIT = 1P START & SHOT1", 0);
    Text_Print(0x30, 0x43, "RED", 2);
    Text_Print(0x30, 0x5F, "GREEN", 6);
    Text_Print(0x30, 0x7B, "BLUE", 4);
    Text_Print(0x30, 0x97, "WHITE", 0);
    if ((g_pad_history[0].u.p[0] & 0x880) == 0x880) {
        g_cur_thread->state[0]--;
        for (i = 1; i < 7; i++) {
            g_cur_thread->state[i] = 0;
        }
    }
}

void Test_Sound(void) {
    s32 i;

    Text_Print(0xA0, 0x18, "3. S O U N D  T E S T", 0);
    Text_Print(0xA0, 0xD8, "EXIT = 1P START & SHOT1", 0);
    Text_Print(0xA8, 0x64, "CODE +01 = 1P UP", 0);
    Text_Print(0xA8, 0x6E, "CODE -01 = 1P DOWN", 0);
    Text_Print(0xA8, 0x78, "CODE +10 = 1P RIGHT", 0);
    Text_Print(0xA8, 0x82, "CODE -10 = 1P LEFT", 0);
    Text_Print(0xA8, 0x8C, "REQUEST  = 1P SHOT1", 0);
    Text_Print(0xA8, 0x96, "STOP     = 1P SHOT2", 0);
    switch (g_cur_thread->state[1]) {
    case 0:
        g_cur_thread->state[1]++;
        g_cur_thread->work[0] = 0;
        g_cur_thread->work[1] = 0;
        Sound_LoadVab(0, g_vab_header, g_vab_body, g_sfx_entries);
    case 1:
        if ((g_pad_pressed[0] & 0x1000) && !(g_pad_history[0].u.p[0] & 0xE000)) {
            g_cur_thread->work[0]++;
            if (g_cur_thread->work[0] >= 9) {
                g_cur_thread->work[0] = 0;
            }
        }
        if ((g_pad_pressed[0] & 0x4000) && !(g_pad_history[0].u.p[0] & 0xB000)) {
            g_cur_thread->work[0]--;
            if (g_cur_thread->work[0] < 0) {
                g_cur_thread->work[0] = 8;
            }
        }
        if ((g_pad_pressed[0] & 0x2000) && !(g_pad_history[0].u.p[0] & 0xD000)) {
            g_cur_thread->work[0] += 10;
            if (g_cur_thread->work[0] >= 9) {
                g_cur_thread->work[0] = 8;
            }
        }
        if ((g_pad_pressed[0] & 0x8000) && !(g_pad_history[0].u.p[0] & 0x7000)) {
            g_cur_thread->work[0] -= 10;
            if (g_cur_thread->work[0] < 0) {
                g_cur_thread->work[0] = 0;
            }
        }
        if (g_pad_pressed[0] & 0x80) {
            Music_Queue(g_sound_test_codes[g_cur_thread->work[0]]);
        }
        if (g_pad_pressed[0] & 0x10) {
            Music_Queue(0);
        }
        sprintf((char *)HW_PTR(0x1F800000), "SOUND CODE No.  %d", g_cur_thread->work[0]);
        Text_Print(0xA8, 0x40, (char *)HW_PTR(0x1F800000), 0);
        break;
    }
    if ((g_pad_history[0].u.p[0] & 0x880) == 0x880) {
        g_cur_thread->state[0]--;
        for (i = 1; i < 7; i++) {
            g_cur_thread->state[i] = 0;
        }
        Music_Queue(0);
    }
}

void Test_GameData(void) {
    u16 *sp = (u16 *)HW_PTR(0x1F800000);
    s32 i;

    Text_Print(0xA8, 0x18, "6 . G A M E   D A T A", 0);
    Text_Print(0xA0, 0xD8, "EXIT = 1P START & SHOT1", 0);
    if (g_play_count != 0) {
        sp[0] = g_play_time / g_play_count;
    } else {
        sp[0] = 0;
    }
    sp[2] = sp[0] / 3600;
    sp[1] = (sp[0] - sp[2] * 3600) / 60;
    sp[0] = sp[0] - sp[2] * 3600 - sp[1] * 60;
    sprintf((char *)HW_PTR(0x1F800000), "AVERAGE  TIME     %02d:%02d:%02d", sp[2], sp[1], sp[0]);
    Text_Print(0x98, 0x30, (char *)HW_PTR(0x1F800000), 0);
    if (g_vs_play_count != 0) {
        sp[0] = g_vs_play_time / g_vs_play_count;
    } else {
        sp[0] = 0;
    }
    sp[2] = sp[0] / 3600;
    sp[1] = (sp[0] - sp[2] * 3600) / 60;
    sp[0] = sp[0] - sp[2] * 3600 - sp[1] * 60;
    sprintf((char *)HW_PTR(0x1F800000), "AVERAGE  TIME(VS) %02d:%02d:%02d", sp[2], sp[1], sp[0]);
    Text_Print(0x98, 0x40, (char *)HW_PTR(0x1F800000), 0);
    sprintf((char *)HW_PTR(0x1F800000), "COIN     COUNTER    %06d", g_coin.coin_counter);
    Text_Print(0x98, 0x50, (char *)HW_PTR(0x1F800000), 0);
    sprintf((char *)HW_PTR(0x1F800000), "SERVICE  COUNTER    %06d", g_coin.service_counter);
    Text_Print(0x98, 0x60, (char *)HW_PTR(0x1F800000), 0);
    if (g_sys.region != 4 && g_sys.region != 5) {
        sprintf((char *)HW_PTR(0x1F800000), "FREEPLAY COUNTER    %06d", g_coin.freeplay_counter);
        Text_Print(0x98, 0x70, (char *)HW_PTR(0x1F800000), 0);
    }
    if ((g_pad_history[0].u.p[0] & 0x880) == 0x880) {
        g_cur_thread->state[0]--;
        for (i = 1; i < 7; i++) {
            g_cur_thread->state[i] = 0;
        }
    }
}

void Test_UnusedRotTrans(void) {
    SVECTOR rot;
    SVECTOR pos;
    VECTOR out;
    MATRIX mat;
    s32 flag;
    s32 i;

    switch (g_cur_thread->state[3]) {
    case 0:
        g_cur_thread->state[3]++;
        break;
    case 1:
        out.vx = 0;
        out.vy = 0;
        out.vz = -0x3C;
        rot.vz = 0;
        rot.vy = 0;
        rot.vx = 0;
        mat.t[2] = 0;
        mat.t[1] = 0;
        mat.t[0] = 0;
        sprintf((char *)HW_PTR(0x1F800000), "%04X, %04X, %04X", (u16)out.vx, (u16)out.vy, (u16)out.vz);
        Text_PrintTop(0x20, 0x30, (char *)HW_PTR(0x1F800000), 0);
        pos.vy = 0x18;
        pos.vx = 0;
        pos.vz = -0x38;
        for (i = 0; i < 8; i++) {
            rot.vz = i * 0x200;
            RotMatrix(&rot, &mat);
            SetRotMatrix(&mat);
            SetTransMatrix(&mat);
            RotTrans(&pos, &out, &flag);
            sprintf((char *)HW_PTR(0x1F800000), "%04X, %04X, %04X", (u16)out.vx, (u16)out.vy, (u16)out.vz);
            Text_Print(0x20, 0x40 + i * 8, (char *)HW_PTR(0x1F800000), 0);
        }
        pos.vy = 0x38;
        pos.vx = 0;
        pos.vz = -0x18;
        for (i = 0; i < 8; i++) {
            rot.vz = i * 0x200;
            RotMatrix(&rot, &mat);
            SetRotMatrix(&mat);
            SetTransMatrix(&mat);
            RotTrans(&pos, &out, &flag);
            sprintf((char *)HW_PTR(0x1F800000), "%04X, %04X, %04X", (u16)out.vx, (u16)out.vy, (u16)out.vz);
            Text_Print(0xB8, 0x40 + i * 8, (char *)HW_PTR(0x1F800000), 0);
        }
        pos.vy = 0x4E;
        pos.vx = 0;
        pos.vz = 0x9C;
        for (i = 0; i < 8; i++) {
            rot.vz = i * 0x200;
            RotMatrix(&rot, &mat);
            SetRotMatrix(&mat);
            SetTransMatrix(&mat);
            RotTrans(&pos, &out, &flag);
            sprintf((char *)HW_PTR(0x1F800000), "%04X, %04X, %04X", (u16)out.vx, (u16)out.vy, (u16)out.vz);
            Text_Print(0x150, 0x40 + i * 8, (char *)HW_PTR(0x1F800000), 0);
        }
        break;
    }
    if (((g_pad_history[0].u.p[0] & 0x900) == 0x900) || ((g_pad_history[0].u.p[1] & 0x900) == 0x900)) {
        g_cur_thread->state[0]--;
        for (i = 1; i < 7; i++) {
            g_cur_thread->state[i] = 0;
        }
    }
}

void Test_Input(void) {
    u8 lever[8];
    u32 dip;
    s32 bit;
    s32 pad;
    s32 i;
    s32 on;
    u8 up, down, left, right;
    u8 up2, down2, left2, right2;

    SetDispMask(1);
    Text_Print(0xA0, 0x18, "1 . I N P U T   T E S T", 0);
    Text_Print(0xA0, 0xD8, "EXIT = 1P START & SHOT1", 0);
    Text_Print(0x40, 0x28, "SERVICE", 6);
    Text_Print(0x40, 0x30, "TEST", 6);
    Text_Print(0xC0, 0x40, "1P", 2);
    Text_Print(0x160, 0x40, "2P", 2);
    Text_Print(0x40, 0x48, "COIN", 6);
    Text_Print(0x40, 0x50, "START", 6);
    Text_Print(0x40, 0x60, "LEVER", 6);
    Text_Print(0x40, 0x80, "SHOT", 6);
    dip = ZnSystemRead();
    sprintf((char *)HW_PTR(0x1F800000), "%d", (dip & 0x20) != 0);
    Text_Print(0xC8, 0x28, (char *)HW_PTR(0x1F800000), ((dip & 0x20) != 0) * 2);
    sprintf((char *)HW_PTR(0x1F800000), "%d", (dip & 0x10) != 0);
    Text_Print(0xC8, 0x30, (char *)HW_PTR(0x1F800000), ((dip & 0x10) != 0) * 2);
    bit = dip & 1;
    sprintf((char *)HW_PTR(0x1F800000), "%d", bit);
    Text_Print(0xC8, 0x48, (char *)HW_PTR(0x1F800000), bit * 2);
    sprintf((char *)HW_PTR(0x1F800000), "%d", (dip >> 1) & 1);
    Text_Print(0x168, 0x48, (char *)HW_PTR(0x1F800000), dip & 2);

    pad = g_pad_history[0].u.p[0];
    up = (pad & 0x1000) != 0;
    down = (pad & 0x4000) != 0;
    left = (pad & 0x8000) != 0;
    right = (pad & 0x2000) != 0;
    lever[0] = up;
    lever[1] = down;
    lever[2] = left;
    lever[3] = right;
    lever[4] = up & left;
    up = lever[5] = up & right;
    left = lever[6] = down & left;
    down = lever[7] = down & right;
    if (lever[4]) {
        lever[0] = lever[2] = 0;
    }
    if (lever[5]) {
        lever[0] = lever[3] = 0;
    }
    if (lever[6]) {
        lever[1] = lever[2] = 0;
    }
    if (lever[7]) {
        lever[1] = lever[3] = 0;
    }
    for (i = 0; i < 8; i++) {
        sprintf((char *)HW_PTR(0x1F800000), "%d", lever[i]);
        Text_Print((g_lever_layout[i].x + 0x18) * 8, (g_lever_layout[i].y + 0xC) * 8,
                   (char *)HW_PTR(0x1F800000), (lever[i] != 0) * 2);
    }

    pad = g_pad_history[0].u.p[1];
    up2 = (pad & 0x1000) != 0;
    down2 = (pad & 0x4000) != 0;
    left2 = (pad & 0x8000) != 0;
    right2 = (pad & 0x2000) != 0;
    lever[0] = up2;
    lever[1] = down2;
    lever[2] = left2;
    lever[3] = right2;
    lever[4] = up2 & left2;
    up2 = lever[5] = up2 & right2;
    left2 = lever[6] = down2 & left2;
    down2 = lever[7] = down2 & right2;
    if (lever[4]) {
        lever[0] = lever[2] = 0;
    }
    if (lever[5]) {
        lever[0] = lever[3] = 0;
    }
    if (lever[6]) {
        lever[1] = lever[2] = 0;
    }
    if (lever[7]) {
        lever[1] = lever[3] = 0;
    }
    for (i = 0; i < 8; i++) {
        sprintf((char *)HW_PTR(0x1F800000), "%d", lever[i]);
        Text_Print((g_lever_layout[i].x + 0x2C) * 8, (g_lever_layout[i].y + 0xC) * 8,
                   (char *)HW_PTR(0x1F800000), (lever[i] != 0) * 2);
    }

    pad = g_pad_history[0].u.p[0] & 0xFA;
    for (i = 0; i < 3; i++) {
        on = (pad & g_shot_bits[i]) > 0;
        sprintf((char *)HW_PTR(0x1F800000), "%d", on);
        Text_Print((i % 3 + 0x17) * 8, (i / 3 + 0x10) * 8, (char *)HW_PTR(0x1F800000), on * 2);
    }
    on = (g_pad_history[0].u.p[0] >> 11) & 1;
    sprintf((char *)HW_PTR(0x1F800000), "%d", on);
    Text_Print(0xC8, 0x50, (char *)HW_PTR(0x1F800000), on * 2);

    pad = g_pad_history[0].u.p[1] & 0xFA;
    for (i = 0; i < 3; i++) {
        on = (pad & g_shot_bits[i]) > 0;
        sprintf((char *)HW_PTR(0x1F800000), "%d", on);
        Text_Print((i % 3 + 0x2B) * 8, (i / 3 + 0x10) * 8, (char *)HW_PTR(0x1F800000), on * 2);
    }
    on = (g_pad_history[0].u.p[1] >> 11) & 1;
    sprintf((char *)HW_PTR(0x1F800000), "%d", on);
    Text_Print(0x168, 0x50, (char *)HW_PTR(0x1F800000), on * 2);

    if ((g_pad_history[0].u.p[0] & 0x880) == 0x880) {
        g_cur_thread->state[0]--;
        for (pad = 1; pad < 7; pad++) {
            g_cur_thread->state[pad] = 0;
        }
    }
}

void Test_Output(void) {
    s32 i;

    Text_Print(0x98, 0x18, "2 . O U T P U T   T E S T", 0);
    Text_Print(0x90, 0x38, "COIN LOCK 1P      (1P SHOT1)", 0);
    Text_Print(0x90, 0x48, "COIN LOCK 2P      (2P SHOT1)", 0);
    Text_Print(0x90, 0x60, "ELECTRIC COUNTER  (1P SHOT2)", 0);
    Text_Print(0xA0, 0xD8, "EXIT = 1P START & SHOT1", 0);

    switch (g_cur_thread->state[2]) {
    case 0:
        g_cur_thread->state[2]++;
        ZnCoinOutSet2(2);
        ZnCoinOutSet2(0x20);
    case 1:
        if (g_pad_history[0].u.p[0] & 0x80) {
            ZnCoinOutClear2(2);
        } else {
            ZnCoinOutSet2(2);
        }
        if (g_pad_history[0].u.p[1] & 0x80) {
            ZnCoinOutClear2(0x20);
        } else {
            ZnCoinOutSet2(0x20);
        }
        switch (g_coin.state.p[0]) {
        case 0:
            if (g_pad_history[0].u.p[0] & 0x10) {
                g_coin.state.p[0] = 1;
                g_coin.timer.p[0] = 50;
            }
            break;
        case 1:
            if (!(g_pad_history[0].u.p[0] & 0x10)) {
                g_coin.state.p[0] = 0;
                g_coin.meter_pending++;
                if (g_coin.coins[0] < 0xFF) {
                    g_coin.coins[0]++;
                }
            }
            if (--g_coin.timer.p[0] == 0) {
                g_coin.state.p[0]++;
            }
            break;
        case 2:
            if (!(g_pad_history[0].u.p[0] & 0x10)) {
                g_coin.state.p[0] = 0;
            }
            break;
        }
        break;
    }

    if ((g_pad_history[0].u.p[0] & 0x880) == 0x880) {
        ZnCoinOutClear2(2);
        ZnCoinOutClear2(0x20);
        g_cur_thread->state[0]--;
        for (i = 1; i < 7; i++) {
            g_cur_thread->state[i] = 0;
        }
    }
}
