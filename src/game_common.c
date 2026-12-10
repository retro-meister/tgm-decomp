#include "game.h"

void SetSprt(SPRT *p);
void Grade_CheckGm(PlayerState *p);
s32 Section_Update(void);
void Status_DrawValues(u8 mode);
void Status_DrawPanel(u8 mode);
void Status_DrawLevel(u8 mode);
void func_80047BE4(void);
void Background_Draw(void);
void Status_Init(void);

void GameCommon_Init(SprtSet *h) {
    s32 i;
    SPRT *s;

    h->unk0 = 0;
    for (i = 0; i < 16; i++) {
        SetSprt(&h->spr[0][i]);
        setRGB0(&h->spr[0][i], 0xC0, 0xC0, 0xC0);
        h->spr[1][i] = h->spr[0][i];
    }
    s = h->spr[0];
    switch (g_scene.bg) {
    case 0:
        s->x0 = 0x84;
        break;
    case 6:
        s->x0 = 0x88;
        break;
    }
    s->y0 = 0x14;
    s->w = 0x30;
    s->h = 0x48;
    s->u0 = 0;
    s->v0 = 0;
    s->clut = 0x7940;
    s[16] = s[0];
    SetDrawTPage(&h->tpage[0], 1, 1, 0x58);
    SetDrawTPage(&h->tpage[1], 1, 1, 0x58);
}

void GameCommon_Update(SprtSet *h) {
    u8 buf[0x40];
    PlayerState *p1;
    PlayerState *p2;
    s32 mode;
    s32 id;

    Ot_AddPrim(&g_db->ot[0x64], &h->tpage[g_db_index]);
    p1 = &g_players[0];
    p2 = &g_players[1];
    if (!(g_mode_flags_latched & 0x100)) {
        if (g_mode_flags_latched & 8) {
            mode = 1;
        } else {
            mode = 0;
        }
    } else if (g_mode_flags_latched & 8) {
        mode = 1;
    } else {
        mode = 2;
    }
    if (!(g_mode_flags_latched & 2)) {
        if (!(g_mode_flags_latched & 8)) {
            if ((p1->flags & 0x100001) == 1) {
                Grade_Update(p1);
            }
            if ((p2->flags & 0x100001) == 1) {
                Grade_Update(p2);
            }
        }
        id = Section_Update();
        if (!(g_mode_flags_latched & 8)) {
            if ((p1->flags & 0x100001) == 1) {
                Grade_CheckGm(p1);
            }
            if ((p2->flags & 0x100001) == 1) {
                Grade_CheckGm(p2);
            }
            if (id != 0) {
                if (!(p1->flags & 0x100000) && !(p2->flags & 0x100000) && id != g_scene.bg) {
                    Background_Load(id);
                }
            } else {
                if ((p1->flags & 1) && !(p2->flags & 0x100001) && g_scene.bg != p1->section) {
                    Background_Load(p1->section);
                }
                if ((p2->flags & 1) && !(p1->flags & 0x100001) && g_scene.bg != p2->section) {
                    Background_Load(p2->section);
                }
            }
        }
    }
    if (!(g_mode_flags_latched & 0x10)) {
        Status_DrawValues(mode);
        Status_DrawPanel(mode);
        if (!(g_mode_flags_latched & 8)) {
            Status_DrawLevel(mode);
        }
        if (g_mode_flags_latched & 8) {
            func_80047BE4();
        }
    }
    Background_UpdateVsFade();
    Background_Draw();
}

void GameCommon_Reset(void) {
    Background_Load(-1);
    Status_Init();
}
