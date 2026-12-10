#include "game.h"

typedef struct {
    SPRT sprt[2][38];
    DR_TPAGE tpage[2];
} StaffRollSprites;
typedef struct {
    u16 visible;
    u8 u;
    u8 pad_03;
    u8 v;
    u8 pad_05;
    u16 gap;
    u8 r;
    u8 g;
    u8 b;
    u8 pad_0B;
} StaffRollLine;
StaffRollSprites g_staff_roll_sprites[2];
void Tim_LoadAt(void *buf, TimPos *pos);
u16 GetClut(s32 x, s32 y);
typedef struct {
    u8 state;
    u8 pad_01[3];
    s16 timer;
    s16 count;
    s16 unused_08;
    s16 scroll;
    u16 layout;
    s16 x;
    s16 speed_div;
    u8 pad_12[2];
    POLY_G4 g4[4];
    DR_TPAGE tpage[2];
} EndingState;
EndingState *g_ending_states[2];
void SetSemiTrans(void *p, s32 abe);
#define CLAMP8(v) ((v) < 0 ? 0 : ((v) > 255 ? 255 : (v)))
#define SET_SPEED(s, p) if (g_pad_history[0].u.p[p->index] & 0x800) s->speed_div = 1; else s->speed_div = 3
extern char *g_ending_text[6];
extern u8 g_ending_text_colors[6];

s32 StaffRoll_Update(PlayerState *p);
s32 Ending_UpdateExcellent(PlayerState *p);
void Ending_SpawnFireworks(PlayerState *p);

TimPos g_staff_tim_pos = { 576, 0, 576, 128 };

StaffRollLine g_staff_roll_lines[38] = {
    { 1, 0, 0, 0, 0, 0, 0x33, 0xEE, 0xFF, 0 },
    { 1, 0, 0, 8, 0, 0x001A, 0, 0xEE, 0, 0 },
    { 1, 0, 0, 0x10, 0, 0x000C, 0x70, 0x70, 0x70, 0 },
    { 1, 0, 0, 0x18, 0, 6, 0x70, 0x70, 0x70, 0 },
    { 1, 0, 0, 0x20, 0, 6, 0x70, 0x70, 0x70, 0 },
    { 1, 0, 0, 0x28, 0, 0x001A, 0, 0xEE, 0, 0 },
    { 1, 0, 0, 0x30, 0, 0x000C, 0x70, 0x70, 0x70, 0 },
    { 1, 0, 0, 0x38, 0, 6, 0x70, 0x70, 0x70, 0 },
    { 1, 0, 0, 0x40, 0, 0x001A, 0, 0xEE, 0, 0 },
    { 1, 0, 0, 0x48, 0, 2, 0, 0xEE, 0, 0 },
    { 1, 0, 0, 0x50, 0, 2, 0, 0xEE, 0, 0 },
    { 1, 0, 0, 0x58, 0, 0x000C, 0x70, 0x70, 0x70, 0 },
    { 1, 0x50, 0, 0, 0, 0x001A, 0, 0xEE, 0, 0 },
    { 1, 0x50, 0, 8, 0, 0x000C, 0x70, 0x70, 0x70, 0 },
    { 1, 0x50, 0, 0x10, 0, 6, 0x70, 0x70, 0x70, 0 },
    { 1, 0x50, 0, 0x18, 0, 6, 0x70, 0x70, 0x70, 0 },
    { 1, 0x50, 0, 0x20, 0, 0x001A, 0, 0xEE, 0, 0 },
    { 1, 0x50, 0, 0x28, 0, 2, 0, 0xEE, 0, 0 },
    { 1, 0x50, 0, 0x30, 0, 0x000C, 0x70, 0x70, 0x70, 0 },
    { 1, 0x50, 0, 0x38, 0, 2, 0x70, 0x70, 0x70, 0 },
    { 1, 0x50, 0, 0x40, 0, 3, 0x70, 0x70, 0x70, 0 },
    { 1, 0x50, 0, 0x38, 0, 2, 0x70, 0x70, 0x70, 0 },
    { 1, 0x50, 0, 0x48, 0, 6, 0x70, 0x70, 0x70, 0 },
    { 1, 0x50, 0, 0x50, 0, 6, 0x70, 0x70, 0x70, 0 },
    { 1, 0x50, 0, 0x58, 0, 2, 0x70, 0x70, 0x70, 0 },
    { 1, 0x50, 0, 0x60, 0, 2, 0x70, 0x70, 0x70, 0 },
    { 1, 0x50, 0, 0x58, 0, 2, 0x70, 0x70, 0x70, 0 },
    { 1, 0xA0, 0, 0, 0, 2, 0x70, 0x70, 0x70, 0 },
    { 1, 0x50, 0, 0x58, 0, 2, 0x70, 0x70, 0x70, 0 },
    { 1, 0xA0, 0, 8, 0, 0x001A, 0, 0xEE, 0, 0 },
    { 1, 0xA0, 0, 0x10, 0, 2, 0, 0xEE, 0, 0 },
    { 1, 0xA0, 0, 0x18, 0, 2, 0, 0xEE, 0, 0 },
    { 1, 0xA0, 0, 0x20, 0, 6, 0x70, 0x70, 0x70, 0 },
    { 1, 0xA0, 0, 0x28, 0, 0x0032, 0, 0xEE, 0xEE, 0 },
    { 1, 0xA0, 0, 0x30, 0, 2, 0, 0xEE, 0xEE, 0 },
    { 1, 0xA0, 0, 0x38, 0, 6, 0, 0xEE, 0xEE, 0 },
    { 1, 0xA0, 0, 0x40, 0, 2, 0, 0xEE, 0xEE, 0 },
    { 1, 0xA0, 0, 0x48, 0, 0x006E, 0xFF, 0xEE, 0, 0 },
};

u16 g_ending_x[] = { 0x0078, 0x0011, 0x00DE, 0 };

void StaffRoll_Init(void) {
    s32 i;
    s32 j;
    StaffRollSprites *p;
    SPRT *sp0;
    SPRT *sp1;

    for (j = 0; j < 10; j++) {
        if (File_Load((void *)RAM_PTR(0x801C9000), "TIM/STAFF.TIM") >= 0) {
            break;
        }
    }
    Tim_LoadAt((void *)RAM_PTR(0x801C9000), &g_staff_tim_pos);
    DrawSync(0);

    for (i = 0; i < 2; i++) {
        p = &g_staff_roll_sprites[i];
        for (j = 0; j < 38; j++) {
            SetDrawTPage(&p->tpage[0], 0, 1, GetTPage(0, 1, g_staff_tim_pos.px, g_staff_tim_pos.py));
            SetDrawTPage(&p->tpage[1], 0, 1, GetTPage(0, 1, g_staff_tim_pos.px, g_staff_tim_pos.py));
            sp0 = &p->sprt[0][j];
            sp1 = &p->sprt[1][j];
            SetSprt(sp0);
            SetSprt(sp1);
            sp0->clut = GetClut(g_staff_tim_pos.cx, g_staff_tim_pos.cy);
            sp1->clut = GetClut(g_staff_tim_pos.cx, g_staff_tim_pos.cy);
            sp0->r0 = g_staff_roll_lines[j].r;
            sp0->g0 = g_staff_roll_lines[j].g;
            sp0->b0 = g_staff_roll_lines[j].b;
            sp1->r0 = g_staff_roll_lines[j].r;
            sp1->g0 = g_staff_roll_lines[j].g;
            sp1->b0 = g_staff_roll_lines[j].b;
            if (j == 37) {
                sp0->w = 80;
                sp0->h = 33;
                sp1->w = 80;
                sp1->h = 33;
            } else {
                sp0->w = 80;
                sp0->h = 8;
                sp1->w = 80;
                sp1->h = 8;
            }
            sp0->u0 = g_staff_roll_lines[j].u;
            sp0->v0 = g_staff_roll_lines[j].v;
            sp1->u0 = g_staff_roll_lines[j].u;
            sp1->v0 = g_staff_roll_lines[j].v;
        }
    }
}

inline EndingState *Ending_GetState(s32 idx) {
    g_ending_states[0] = (EndingState *)RAM_PTR(0x801DEFD0);
    g_ending_states[1] = (EndingState *)RAM_PTR(0x801E7400);
    return g_ending_states[idx];
}

void Ending_Start(PlayerState *p) {
    EndingState *s;
    s32 n;
    s32 idx;

    idx = p->index;
    g_ending_states[0] = (EndingState *)RAM_PTR(0x801DEFD0);
    g_ending_states[1] = (EndingState *)RAM_PTR(0x801E7400);
    s = g_ending_states[idx];
    memset(s, 0, sizeof(*s));
    n = 0;
    if (g_mode_flags_latched & 0x100) {
        n = p->index + 1;
    }
    s->layout = n;
    s->x = g_ending_x[n];
}

void Ending_Update(PlayerState *p) {
    if (p->grade < 18) {
        Ending_UpdateExcellent(p);
    } else {
        StaffRoll_Update(p);
    }
}

s32 StaffRoll_Update(PlayerState *p) {
    EndingState *s;
    StaffRollSprites *q;
    SPRT *sp;
    OT_TYPE *ot;
    OT_TYPE *ot2;
    s32 i;
    s32 j;
    sptr y;
    s32 h;
    s32 sum;
    s32 last;
    s32 r;
    s32 gr;
    s32 b;

    s = Ending_GetState(p->index);
    ot = &g_db->ot[0x59];
    ot2 = &g_db->ot[0x58];

    switch (s->state) {
    case 0:
        if (!(p->flags & 0x100000)) {
            return 0;
        }
        s->count = 200;
        s->timer = 0;
        s->unused_08 = 0;
        s->scroll = 0;
        s->speed_div = 3;
        for (j = 0; j < 2; j++) {
            q = &g_staff_roll_sprites[j];
            for (i = 37; i < 38; i++) {
                sp = &q->sprt[p->index][i];
                sp->r0 = g_staff_roll_lines[i].r;
                sp->g0 = g_staff_roll_lines[i].g;
                sp->b0 = g_staff_roll_lines[i].b;
            }
        }
        for (i = 0; i < 4; i++) {
            y = (sptr)&s->g4[i];
            SetPolyG4((POLY_G4 *)y);
            SetSemiTrans((POLY_G4 *)y, 1);
            SetShadeTex((POLY_G4 *)y, 0);
            if (i & 1) {
                setRGB0((POLY_G4 *)y, 0, 0, 0);
                setRGB1((POLY_G4 *)y, 0, 0, 0);
                setRGB2((POLY_G4 *)y, 255, 255, 255);
                setRGB3((POLY_G4 *)y, 255, 255, 255);
                setXY4((POLY_G4 *)y, s->x, 180, s->x + 80, 180, s->x, 200, s->x + 80, 200);
            } else {
                setRGB0((POLY_G4 *)y, 255, 255, 255);
                setRGB1((POLY_G4 *)y, 255, 255, 255);
                setRGB2((POLY_G4 *)y, 0, 0, 0);
                setRGB3((POLY_G4 *)y, 0, 0, 0);
                setXY4((POLY_G4 *)y, s->x, 35, s->x + 80, 35, s->x, 55, s->x + 80, 55);
            }
        }
        SetDrawTPage(&s->tpage[0], 0, 1, GetTPage(0, 2, 0, 0));
        SetDrawTPage(&s->tpage[1], 0, 1, GetTPage(0, 2, 0, 0));
        s->state++;
        break;
    case 1:
        SET_SPEED(s, p);
        if (!(g_mode_flags_latched & 3)) {
            if (++s->timer % s->speed_div == 0) {
                s->scroll++;
            }
            s->scroll += (3 - s->speed_div) * 2;
        }
        for (i = 0; i < 2; i++) {
            Ot_AddPrim(ot2, &s->g4[g_db_index * 2 + i]);
        }
        Ot_AddPrim(ot2, &s->tpage[g_db_index]);
        sum = 0;
        last = 0;
        q = &g_staff_roll_sprites[g_db_index];
        for (i = 0; i < 38; i++) {
            sp = &q->sprt[p->index][i];
            if (g_staff_roll_lines[i].visible != 0) {
                sum += g_staff_roll_lines[i].gap;
                y = i * 8 + (200 - s->scroll) + sum;
                if (y >= 36 && y < 200) {
                    if (i == 37) {
                        if (y < 100) {
                            y = 100;
                        }
                        h = 200 - y;
                        if (h < 33) {
                            sp->w = 80;
                            sp->h = h;
                        } else {
                            sp->w = 80;
                            sp->h = 33;
                        }
                        last = y;
                        setXY0(sp, s->x, last);
                        Ot_AddPrim(ot, sp);
                    } else {
                        setXY0(sp, s->x, y);
                        Ot_AddPrim(ot, sp);
                    }
                }
            }
        }
        Ot_AddPrim(ot, &q->tpage[p->index]);
        if (last == 100) {
            s->timer = 300;
            s->state++;
        }
        break;
    case 2:
        for (i = 0; i < 2; i++) {
            Ot_AddPrim(ot2, &s->g4[g_db_index * 2 + i]);
        }
        Ot_AddPrim(ot2, &s->tpage[g_db_index]);
        q = &g_staff_roll_sprites[g_db_index];
        sp = &q->sprt[p->index][37];
        y = 100;
        setXY0(sp, s->x, y);
        if (s->timer & 4) {
            setRGB0(sp, 0xEE, 0xEE, 0);
        } else {
            setRGB0(sp, 0, 0xFF, 0);
        }
        Ot_AddPrim(ot, sp);
        Ot_AddPrim(ot, &q->tpage[p->index]);
        if (g_mode_flags_latched & 3) {
            break;
        }
        SET_SPEED(s, p);
        s->timer += s->speed_div - 4;
        if (s->timer > 0) {
            break;
        }
        q = g_staff_roll_sprites;
        q->sprt[p->index][37].r0 = 0xEE;
        q->sprt[p->index][37].g0 = 0xEE;
        q->sprt[p->index][37].b0 = 0;
        q++;
        q->sprt[p->index][37].r0 = 0xEE;
        q->sprt[p->index][37].g0 = 0xEE;
        q->sprt[p->index][37].b0 = 0;
        s->state++;
        break;
    case 3:
        for (i = 0; i < 2; i++) {
            Ot_AddPrim(ot2, &s->g4[g_db_index * 2 + i]);
        }
        Ot_AddPrim(ot2, &s->tpage[g_db_index]);
        y = 100;
        q = &g_staff_roll_sprites[g_db_index];
        sp = &q->sprt[p->index][37];
        setXY0(sp, s->x, y);
        if (!(g_mode_flags_latched & 3)) {
            SET_SPEED(s, p);
            r = sp->r0;
            gr = sp->g0;
            b = sp->b0;
            i = 8 - s->speed_div;
            r -= i;
            gr -= i;
            b -= i;
            r = CLAMP8(r);
            gr = CLAMP8(gr);
            b = CLAMP8(b);
            sp->r0 = r;
            sp->g0 = gr;
            sp->b0 = b;
        }
        Ot_AddPrim(ot, sp);
        Ot_AddPrim(ot, &q->tpage[p->index]);
        if (r > 0 || gr > 0 || b > 0) {
            break;
        }
        s->state++;
        break;
    case 4:
        p->flags = (p->flags & ~0x100000) | 0x200000;
        return 0;
    default:
        return 0;
    }
    if (!(p->flags & 0x100000)) {
        p->flags |= 0x200000;
    }
    return 1;
}

s32 Ending_UpdateExcellent(PlayerState *p) {
    EndingState *s;
    s32 i;
    s32 y;
    s32 idx;
    s32 x;
    s32 y2;
    s32 c;
    s32 t;

    idx = p->index;
    s = Ending_GetState(idx);
    switch (s->state) {
    case 0:
        s->timer = 60;
        s->count = 0;
        s->state++;
        break;
    case 1:
        if (--s->timer == 0) {
            p->flags |= 8;
            Sound_Play(0, 0xC, -1);
            s->timer = 600;
            s->state++;
        }
        break;
    case 2:
        if (!(g_mode_flags_latched & 3)) {
            s->timer--;
        }
        if (s->timer == 0) {
            s->state++;
        }
        if (s->timer % 50 == 0) {
            Ending_SpawnFireworks(p);
        }
        if (g_pad_pressed[p->index] & 0xF0F0) {
            if (++s->count % 10 == 0) {
                Ending_SpawnFireworks(p);
            }
        }
        for (i = 0; i < 6; i++) {
            y = i * 10 + 80;
            if (i == 0) {
                y2 = y;
                t = s->x;
                x = t - 2;
                c = s->timer < 181;
                if (!c && (s->timer & 2)) {
                    do {
                        Text_PrintLarge(x, y2, g_ending_text[0], 15);
                    } while (0);
                } else {
                    Text_PrintLarge(x, y2, g_ending_text[0], 8);
                }
            } else {
                y2 = y;
                x = s->x - (strlen(g_ending_text[i]) * 4 - 40);
                Text_Print(x, y2, g_ending_text[i], g_ending_text_colors[i]);
            }
        }
        break;
    case 3:
        p->flags &= ~8;
        p->flags &= ~0x100000;
        p->flags |= 0x200000;
        return 0;
    default:
        return 0;
    }
    if (!(p->flags & 0x100000)) {
        p->flags |= 0x200000;
    }
    return 1;
}

void Ending_SpawnFireworks(PlayerState *p) {
    Object *o;
    s16 x;
    s16 y;

    if (g_mode_flags_latched & 0x100) {
        x = 0x104;
        if (p->index == 0) {
            x = 0x3C;
        }
    } else if (g_mode_flags_latched & 8) {
        x = 0x104;
        if (p->index == 0) {
            x = 0x3C;
        }
    } else {
        x = 0xA0;
    }
    y = 0x78;
    o = Object_Alloc();
    if (o != NULL) {
        o->active = 1;
        o->type = 6;
        o->arg = 0;
        o->u.firework.angle = 0;
        o->pos_x = x;
        o->pos_y = y;
    }
    o = Object_Alloc();
    if (o != NULL) {
        o->active = 1;
        o->type = 6;
        o->arg = 1;
        o->u.firework.angle = 0xCC;
        o->pos_x = x;
        o->pos_y = y;
    }
}

char *g_ending_text[6] = { "EXCELLENT", "\n", "TRY AGAIN", "TO BE A", "GRAND", "MASTER!!" };

u8 g_ending_text_colors[6] = { 0, 0, 0x0C, 0x0D, 0x0E, 0x0E };
