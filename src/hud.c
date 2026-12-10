#include "game.h"
s32 g_hud_sprite_count;
HudPrims g_hud;

u16 Tex_GetClut(s32 id);
s32 Tex_GetTPage(s32 id);
extern s32 g_db_index;
u16 g_vblank_ticks;
u8 g_hud_show_in_attract;

void Hud_Update(void);
void Hud_DrawPlayer(s32 player);
void Hud_PrintFooterStub(char *str, s32 y);
void Hud_DrawCredits(s32 pool, s32 split, s32 player);

u8 g_hud_digit_uv[][2] = {
    { 0, 0x9F },
    { 0x0A, 0x9F },
    { 0x14, 0x9F },
    { 0x1E, 0x9F },
    { 0x28, 0x9F },
    { 0x32, 0x9F },
    { 0x3C, 0x9F },
    { 0x46, 0x9F },
    { 0x50, 0x9F },
    { 0x5A, 0x9F },
    { 0x64, 0x9F },
    { 0x6E, 0x9F },
    { 0x78, 0x9F },
    { 0, 0 },
};

void Hud_ThreadMain(void) {
    s32 i;
    s32 j;
    HudPrims *h = &g_hud;

    for (i = 7; i >= 0; i--) {
        g_cur_thread->state[i] = 0;
    }
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 14; j++) {
            SPRT *s = h->hud[i].spr[j];

            SetSprt(s);
            SetSemiTrans(s, 0);
            s->r0 = 0x80;
            s->g0 = 0x80;
            s->b0 = 0x80;
            h->hud[i].spr[j][0].clut = Tex_GetClut(0);
            h->hud[i].spr[j][1] = h->hud[i].spr[j][0];
        }
    }
    SetDrawTPage(&h->tpage[0], 1, 0, Tex_GetTPage(0));
    h->tpage[1] = h->tpage[0];
    while (1) {
        Hud_Update();
        Thread_Wait(1);
    }
}

void Hud_Update(void) {
    HudPrims *p = &g_hud;
    SysConfig *s = &g_sys;

    if (s->hud_hidden == 0) {
        if (!(g_players[0].flags & 0x80000)) {
            if (s) {
                Hud_DrawPlayer(0);
            } else {
                Hud_DrawPlayer(0);
            }
        }
        if (!(g_players[1].flags & 0x80000)) {
            Hud_DrawPlayer(1);
        }
        Ot_AddPrim(g_db->ot, &p->tpage[g_db_index]);
    }
}

void Hud_DrawFreePlay(s32 player) {
    s32 t = g_vblank_ticks & 0x7F;
    s32 flag = g_game_settings & 8;
    s32 mask;
    PlayerHud *hud = g_hud.hud;

    if (g_sys.attract == 1) {
        if (!(g_mode_flags_latched & 0x800)) {
            if (t < 0x60) {
                (hud[player].spr[0] + g_db_index)->u0 = 0;
                (hud[player].spr[0] + g_db_index)->v0 = 0xC3;
                (hud[player].spr[0] + g_db_index)->w = 0x5E;
                (hud[player].spr[0] + g_db_index)->h = 0xC;
                if (player != 0) {
                    (hud[player].spr[0] + g_db_index)->x0 = 0xD5;
                    (hud[player].spr[0] + g_db_index)->y0 = 0x72;
                } else {
                    (hud[player].spr[0] + g_db_index)->x0 = 9;
                    (hud[player].spr[0] + g_db_index)->y0 = 0x72;
                }
                Ot_AddPrim(g_db->ot, &hud[player].spr[0][g_db_index]);
            }
        } else {
            if (flag) {
                Hud_PrintFooterStub("", 0xE4);
            }
            if (player == 0 && t < 0x60) {
                if (g_vblank_ticks & 0x80) {
                    (hud[player].spr[0] + g_db_index)->u0 = 0;
                    (hud[player].spr[0] + g_db_index)->v0 = 0x90;
                    (hud[player].spr[0] + g_db_index)->w = 0x4C;
                    (hud[player].spr[0] + g_db_index)->h = 0xF;
                    (hud[player].spr[0] + g_db_index)->x0 = 0x7A;
                    (hud[player].spr[0] + g_db_index)->y0 = 0xA7;
                    Ot_AddPrim(g_db->ot, &hud[player].spr[0][g_db_index]);
                } else {
                    (hud[player].spr[2] + g_db_index)->u0 = 0;
                    (hud[player].spr[2] + g_db_index)->v0 = 0xAB;
                    (hud[player].spr[2] + g_db_index)->w = 0x26;
                    (hud[player].spr[2] + g_db_index)->h = 0xC;
                    (hud[player].spr[2] + g_db_index)->x0 = 0x2B;
                    (hud[player].spr[2] + g_db_index)->y0 = 0xA8;
                    (hud[player].spr[3] + g_db_index)->u0 = 0xC0;
                    (hud[player].spr[3] + g_db_index)->v0 = 0xA8;
                    (hud[player].spr[3] + g_db_index)->w = 0x12;
                    (hud[player].spr[3] + g_db_index)->x0 = 0x5B;
                    (hud[player].spr[3] + g_db_index)->h = 0xC;
                    (hud[player].spr[3] + g_db_index)->y0 = 0xA8;
                    (hud[player].spr[4] + g_db_index)->u0 = 0xE8;
                    (hud[player].spr[4] + g_db_index)->v0 = 0xAB;
                    (hud[player].spr[4] + g_db_index)->w = 0x10;
                    (hud[player].spr[4] + g_db_index)->h = 0xC;
                    (hud[player].spr[4] + g_db_index)->x0 = 0x77;
                    (hud[player].spr[4] + g_db_index)->y0 = 0xAB;
                    (hud[player].spr[5] + g_db_index)->u0 = 0xC0;
                    (hud[player].spr[5] + g_db_index)->v0 = 0xB4;
                    (hud[player].spr[5] + g_db_index)->w = 0x14;
                    (hud[player].spr[5] + g_db_index)->x0 = 0x91;
                    (hud[player].spr[5] + g_db_index)->h = 0xC;
                    (hud[player].spr[5] + g_db_index)->y0 = 0xA8;
                    (hud[player].spr[6] + g_db_index)->u0 = 0x2C;
                    (hud[player].spr[6] + g_db_index)->v0 = 0xAB;
                    (hud[player].spr[6] + g_db_index)->w = 0x62;
                    (hud[player].spr[6] + g_db_index)->h = 0xC;
                    (hud[player].spr[6] + g_db_index)->x0 = 0xAD;
                    (hud[player].spr[6] + g_db_index)->y0 = 0xA8;
                    Ot_AddPrim(g_db->ot, &hud[player].spr[2][g_db_index]);
                    Ot_AddPrim(g_db->ot, &hud[player].spr[3][g_db_index]);
                    Ot_AddPrim(g_db->ot, &hud[player].spr[4][g_db_index]);
                    Ot_AddPrim(g_db->ot, &hud[player].spr[5][g_db_index]);
                    Ot_AddPrim(g_db->ot, &hud[player].spr[6][g_db_index]);
                }
            }
        }
    } else if (!flag) {
        mask = 0x200;
        if (player != 0) {
            mask = 0x400;
        }
        if (!(g_mode_flags_latched & mask)) {
            if (!(g_mode_flags_latched & 0x800) || g_hud_show_in_attract != 0) {
                if (t < 0x60) {
                    (hud[player].spr[0] + g_db_index)->u0 = 0;
                    (hud[player].spr[0] + g_db_index)->v0 = 0xC3;
                    (hud[player].spr[0] + g_db_index)->w = 0x5E;
                    (hud[player].spr[0] + g_db_index)->h = 0xC;
                    if (player != 0) {
                        (hud[player].spr[0] + g_db_index)->x0 = 0xD5;
                        (hud[player].spr[0] + g_db_index)->y0 = 0x72;
                    } else {
                        (hud[player].spr[0] + g_db_index)->x0 = 9;
                        (hud[player].spr[0] + g_db_index)->y0 = 0x72;
                    }
                    Ot_AddPrim(g_db->ot, &hud[player].spr[0][g_db_index]);
                }
            } else if (t < 0x60) {
                if (g_vblank_ticks & 0x80) {
                    (hud[player].spr[0] + g_db_index)->u0 = 0;
                    (hud[player].spr[0] + g_db_index)->v0 = 0x90;
                    (hud[player].spr[0] + g_db_index)->w = 0x4C;
                    (hud[player].spr[0] + g_db_index)->h = 0xF;
                    if (player != 0) {
                        (hud[player].spr[0] + g_db_index)->x0 = 0xDE;
                        (hud[player].spr[0] + g_db_index)->y0 = 0x72;
                    } else {
                        (hud[player].spr[0] + g_db_index)->x0 = 0x12;
                        (hud[player].spr[0] + g_db_index)->y0 = 0x72;
                    }
                    Ot_AddPrim(g_db->ot, &hud[player].spr[0][g_db_index]);
                } else {
                    (hud[player].spr[2] + g_db_index)->u0 = 0;
                    (hud[player].spr[2] + g_db_index)->v0 = 0xAB;
                    (hud[player].spr[2] + g_db_index)->w = 0x25;
                    (hud[player].spr[2] + g_db_index)->x0 = 0x7E;
                    (hud[player].spr[2] + g_db_index)->y0 = 0x6C;
                    (hud[player].spr[2] + g_db_index)->h = 0xC;
                    (hud[player].spr[3] + g_db_index)->u0 = 0x2A;
                    (hud[player].spr[3] + g_db_index)->v0 = 0xAB;
                    (hud[player].spr[3] + g_db_index)->w = 0x63;
                    (hud[player].spr[3] + g_db_index)->h = 0xC;
                    (hud[player].spr[3] + g_db_index)->x0 = 0x6E;
                    (hud[player].spr[3] + g_db_index)->y0 = 0x7C;
                    if (player != 0) {
                        (hud[player].spr[4] + g_db_index)->u0 = 0xC0;
                        (hud[player].spr[4] + g_db_index)->v0 = 0xB4;
                        (hud[player].spr[4] + g_db_index)->w = 0x14;
                        (hud[player].spr[4] + g_db_index)->h = 0xC;
                        (hud[player].spr[2] + g_db_index)->x0 = 0xE8;
                        (hud[player].spr[2] + g_db_index)->y0 = 0x68;
                        (hud[player].spr[3] + g_db_index)->x0 = 0xD7;
                        (hud[player].spr[3] + g_db_index)->y0 = 0x7C;
                        (hud[player].spr[4] + g_db_index)->x0 = 0x117;
                        (hud[player].spr[4] + g_db_index)->y0 = 0x68;
                    } else {
                        (hud[player].spr[4] + g_db_index)->u0 = 0xC0;
                        (hud[player].spr[4] + g_db_index)->v0 = 0xA8;
                        (hud[player].spr[4] + g_db_index)->w = 0x12;
                        (hud[player].spr[4] + g_db_index)->h = 0xC;
                        (hud[player].spr[2] + g_db_index)->x0 = 0x18;
                        (hud[player].spr[2] + g_db_index)->y0 = 0x68;
                        (hud[player].spr[3] + g_db_index)->x0 = 7;
                        (hud[player].spr[3] + g_db_index)->y0 = 0x7C;
                        (hud[player].spr[4] + g_db_index)->x0 = 0x47;
                        (hud[player].spr[4] + g_db_index)->y0 = 0x68;
                    }
                    Ot_AddPrim(g_db->ot, &hud[player].spr[2][g_db_index]);
                    Ot_AddPrim(g_db->ot, &hud[player].spr[3][g_db_index]);
                    Ot_AddPrim(g_db->ot, &hud[player].spr[4][g_db_index]);
                }
            }
        }
    }
}

void Hud_DrawSeparateCoins(s32 player) {
    s32 t = g_vblank_ticks & 0x7F;
    s32 flag = g_game_settings & 8;
    HudPrims *h = &g_hud;
    CoinState *cs;
    s32 mask;
    s32 i;
    s32 other;

    if (g_sys.attract == 1) {
        if (g_sys.hud_hidden == 0) {
            Hud_DrawCredits(player, 0, player);
            if (flag) {
                Hud_PrintFooterStub("", 0xE4);
            }
            cs = HUD_COIN_STATE(h);
            if (cs->credits[player] == 0) {
                if (cs->coins[player] == 0) {
                    if (t < 0x60) {
                        other = !player;
                        if (cs->credits[other] == 0 && cs->coins[other] == 0) {
                            if (player == 0) {
                                for (i = 0; i < g_hud_sprite_count; i++) {
                                    Ot_AddPrim(g_db->ot, &h->hud[player].spr[i][g_db_index]);
                                }
                            }
                        } else {
                            if (player != 0) {
                                for (i = 0; i < g_hud_sprite_count; i++) {
                                    h->hud[player].spr[i][g_db_index].x0 += 0x5C;
                                }
                            } else {
                                for (i = 0; i < g_hud_sprite_count; i++) {
                                    h->hud[player].spr[i][g_db_index].x0 -= 0x5C;
                                }
                            }
                            for (i = 0; i < g_hud_sprite_count; i++) {
                                Ot_AddPrim(g_db->ot, &h->hud[player].spr[i][g_db_index]);
                            }
                        }
                    }
                } else if (t < 0x60) {
                    if (player != 0) {
                        for (i = 0; i < g_hud_sprite_count; i++) {
                            h->hud[player].spr[i][g_db_index].x0 += 0x5C;
                        }
                    } else {
                        for (i = 0; i < g_hud_sprite_count; i++) {
                            h->hud[player].spr[i][g_db_index].x0 -= 0x5C;
                        }
                    }
                    for (i = 0; i < g_hud_sprite_count; i++) {
                        Ot_AddPrim(g_db->ot, &h->hud[player].spr[i][g_db_index]);
                    }
                }
            } else {
                if (player != 0) {
                    for (i = 0; i < g_hud_sprite_count; i++) {
                        h->hud[player].spr[i][g_db_index].x0 += 0x5C;
                    }
                } else {
                    for (i = 0; i < g_hud_sprite_count; i++) {
                        h->hud[player].spr[i][g_db_index].x0 -= 0x5C;
                    }
                }
                for (i = 0; i < g_hud_sprite_count; i++) {
                    Ot_AddPrim(g_db->ot, &h->hud[player].spr[i][g_db_index]);
                }
                if (t < 0x60) {
                    (h->hud[player].spr[2] + g_db_index)->u0 = 0;
                    (h->hud[player].spr[2] + g_db_index)->v0 = 0xAB;
                    (h->hud[player].spr[2] + g_db_index)->w = 0x25;
                    (h->hud[player].spr[2] + g_db_index)->x0 = 0x7E;
                    (h->hud[player].spr[2] + g_db_index)->h = 0xC;
                    (h->hud[player].spr[2] + g_db_index)->y0 = 0xA2;
                    (h->hud[player].spr[3] + g_db_index)->u0 = 0x2A;
                    (h->hud[player].spr[3] + g_db_index)->v0 = 0xAB;
                    (h->hud[player].spr[3] + g_db_index)->w = 0x63;
                    (h->hud[player].spr[3] + g_db_index)->x0 = 0x6E;
                    (h->hud[player].spr[3] + g_db_index)->h = 0xC;
                    (h->hud[player].spr[3] + g_db_index)->y0 = 0xB2;
                    if (player != 0) {
                        (h->hud[player].spr[4] + g_db_index)->u0 = 0xC0;
                        (h->hud[player].spr[4] + g_db_index)->v0 = 0xB4;
                        (h->hud[player].spr[4] + g_db_index)->w = 0x14;
                        (h->hud[player].spr[4] + g_db_index)->h = 0xC;
                        (h->hud[player].spr[4] + g_db_index)->x0 = 0x10F;
                        (h->hud[player].spr[4] + g_db_index)->y0 = 0xA2;
                        h->hud[player].spr[2][g_db_index].x0 += 0x5C;
                        h->hud[player].spr[3][g_db_index].x0 += 0x5C;
                    } else {
                        (h->hud[player].spr[4] + g_db_index)->u0 = 0xC0;
                        (h->hud[player].spr[4] + g_db_index)->v0 = 0xA8;
                        (h->hud[player].spr[4] + g_db_index)->w = 0x12;
                        (h->hud[player].spr[4] + g_db_index)->h = 0xC;
                        (h->hud[player].spr[4] + g_db_index)->x0 = 0x59;
                        (h->hud[player].spr[4] + g_db_index)->y0 = 0xA2;
                        h->hud[player].spr[2][g_db_index].x0 -= 0x5C;
                        h->hud[player].spr[3][g_db_index].x0 -= 0x5C;
                    }
                    Ot_AddPrim(g_db->ot, &h->hud[player].spr[2][g_db_index]);
                    Ot_AddPrim(g_db->ot, &h->hud[player].spr[3][g_db_index]);
                    Ot_AddPrim(g_db->ot, &h->hud[player].spr[4][g_db_index]);
                }
            }
        }
    } else if (!flag) {
        mask = 0x200;
        if (player != 0) {
            mask = 0x400;
        }
        if (!(g_mode_flags_latched & mask)) {
            if (!(g_mode_flags_latched & 0x800)) {
                if (t < 0x60) {
                    (h->hud[player].spr[0] + g_db_index)->u0 = 0;
                    (h->hud[player].spr[0] + g_db_index)->v0 = 0xC3;
                    (h->hud[player].spr[0] + g_db_index)->w = 0x5E;
                    (h->hud[player].spr[0] + g_db_index)->h = 0xC;
                    if (player != 0) {
                        (h->hud[player].spr[0] + g_db_index)->x0 = 0xD5;
                        (h->hud[player].spr[0] + g_db_index)->y0 = 0x72;
                    } else {
                        (h->hud[player].spr[0] + g_db_index)->x0 = 9;
                        (h->hud[player].spr[0] + g_db_index)->y0 = 0x72;
                    }
                    Ot_AddPrim(g_db->ot, &h->hud[player].spr[0][g_db_index]);
                }
            } else {
                Hud_DrawCredits(player, 1, player);
                if (t < 0x60) {
                    cs = HUD_COIN_STATE(h);
                    if (cs->credits[player] != 0) {
                        (h->hud[player].spr[0] + g_db_index)->u0 = 0;
                        (h->hud[player].spr[0] + g_db_index)->v0 = 0xAB;
                        (h->hud[player].spr[0] + g_db_index)->w = 0x25;
                        (h->hud[player].spr[0] + g_db_index)->h = 0xC;
                        (h->hud[player].spr[1] + g_db_index)->u0 = 0x2A;
                        (h->hud[player].spr[1] + g_db_index)->v0 = 0xAB;
                        (h->hud[player].spr[1] + g_db_index)->w = 0x63;
                        (h->hud[player].spr[1] + g_db_index)->h = 0xC;
                        if (player != 0) {
                            (h->hud[player].spr[2] + g_db_index)->u0 = 0xC0;
                            (h->hud[player].spr[2] + g_db_index)->v0 = 0xB4;
                            (h->hud[player].spr[2] + g_db_index)->w = 0x14;
                            (h->hud[player].spr[2] + g_db_index)->h = 0xC;
                            (h->hud[player].spr[0] + g_db_index)->x0 = 0xE8;
                            (h->hud[player].spr[0] + g_db_index)->y0 = 0x68;
                            (h->hud[player].spr[1] + g_db_index)->x0 = 0xD7;
                            (h->hud[player].spr[1] + g_db_index)->y0 = 0x7C;
                            (h->hud[player].spr[2] + g_db_index)->x0 = 0x117;
                            (h->hud[player].spr[2] + g_db_index)->y0 = 0x68;
                        } else {
                            (h->hud[player].spr[2] + g_db_index)->u0 = 0xC0;
                            (h->hud[player].spr[2] + g_db_index)->v0 = 0xA8;
                            (h->hud[player].spr[2] + g_db_index)->w = 0x12;
                            (h->hud[player].spr[2] + g_db_index)->h = 0xC;
                            (h->hud[player].spr[0] + g_db_index)->x0 = 0x18;
                            (h->hud[player].spr[0] + g_db_index)->y0 = 0x68;
                            (h->hud[player].spr[1] + g_db_index)->x0 = 7;
                            (h->hud[player].spr[1] + g_db_index)->y0 = 0x7C;
                            (h->hud[player].spr[2] + g_db_index)->x0 = 0x47;
                            (h->hud[player].spr[2] + g_db_index)->y0 = 0x68;
                        }
                        Ot_AddPrim(g_db->ot, &h->hud[player].spr[0][g_db_index]);
                        Ot_AddPrim(g_db->ot, &h->hud[player].spr[1][g_db_index]);
                        Ot_AddPrim(g_db->ot, &h->hud[player].spr[2][g_db_index]);
                    } else {
                        for (i = 0; i < g_hud_sprite_count; i++) {
                            Ot_AddPrim(g_db->ot, &h->hud[player].spr[i][g_db_index]);
                        }
                    }
                }
            }
        }
    }
}

void Hud_DrawSharedCoins(s32 player) {
    s32 t = g_vblank_ticks & 0x7F;
    s32 flag = (g_game_settings >> 3) & 1;
    PlayerHud *hud = g_hud.hud;
    CoinState *cs;
    s32 mask;
    s32 i;

    if (g_sys.attract == 1) {
        if (g_sys.hud_hidden == 0) {
            Hud_DrawCredits(0, 0, player);
            if (flag) {
                Hud_PrintFooterStub("", 0xE4);
            }
            cs = HUD_COIN_STATE(hud);
            if (cs->credits[0] == 0) {
                if (cs->coins[0] == 0) {
                    if (t < 0x60 && player == 0) {
                        for (i = 0; i < g_hud_sprite_count; i++) {
                            Ot_AddPrim(g_db->ot, &hud->spr[i][g_db_index]);
                        }
                    }
                } else {
                    if (t < 0x60 && player == 0) {
                        for (i = 0; i < g_hud_sprite_count; i++) {
                            Ot_AddPrim(g_db->ot, &hud->spr[i][g_db_index]);
                        }
                    }
                }
            } else {
                if (player == 0) {
                    for (i = 0; i < g_hud_sprite_count; i++) {
                        Ot_AddPrim(g_db->ot, &hud->spr[i][g_db_index]);
                    }
                }
                if (t < 0x60 && player == 0) {
                    (hud->spr[2] + g_db_index)->u0 = 0;
                    (hud->spr[2] + g_db_index)->v0 = 0xAB;
                    (hud->spr[2] + g_db_index)->w = 0x26;
                    (hud->spr[2] + g_db_index)->h = 0xC;
                    (hud->spr[2] + g_db_index)->x0 = 0x2B;
                    (hud->spr[2] + g_db_index)->y0 = 0xA8;
                    (hud->spr[3] + g_db_index)->u0 = 0xC0;
                    (hud->spr[3] + g_db_index)->v0 = 0xA8;
                    (hud->spr[3] + g_db_index)->w = 0x12;
                    (hud->spr[3] + g_db_index)->x0 = 0x5B;
                    (hud->spr[3] + g_db_index)->h = 0xC;
                    (hud->spr[3] + g_db_index)->y0 = 0xA8;
                    (hud->spr[4] + g_db_index)->u0 = 0xE8;
                    (hud->spr[4] + g_db_index)->v0 = 0xAB;
                    (hud->spr[4] + g_db_index)->w = 0x10;
                    (hud->spr[4] + g_db_index)->h = 0xC;
                    (hud->spr[4] + g_db_index)->x0 = 0x77;
                    (hud->spr[4] + g_db_index)->y0 = 0xAB;
                    (hud->spr[5] + g_db_index)->u0 = 0xC0;
                    (hud->spr[5] + g_db_index)->v0 = 0xB4;
                    (hud->spr[5] + g_db_index)->w = 0x14;
                    (hud->spr[5] + g_db_index)->x0 = 0x91;
                    (hud->spr[5] + g_db_index)->h = 0xC;
                    (hud->spr[5] + g_db_index)->y0 = 0xA8;
                    (hud->spr[6] + g_db_index)->u0 = 0x2A;
                    (hud->spr[6] + g_db_index)->v0 = 0xAB;
                    (hud->spr[6] + g_db_index)->w = 0x62;
                    (hud->spr[6] + g_db_index)->h = 0xC;
                    (hud->spr[6] + g_db_index)->x0 = 0xAD;
                    (hud->spr[6] + g_db_index)->y0 = 0xA8;
                    Ot_AddPrim(g_db->ot, &hud->spr[2][g_db_index]);
                    Ot_AddPrim(g_db->ot, &hud->spr[3][g_db_index]);
                    Ot_AddPrim(g_db->ot, &hud->spr[4][g_db_index]);
                    Ot_AddPrim(g_db->ot, &hud->spr[5][g_db_index]);
                    Ot_AddPrim(g_db->ot, &hud->spr[6][g_db_index]);
                }
            }
        }
    } else if (!flag) {
        mask = 0x200;
        if (player != 0) {
            mask = 0x400;
        }
        if (!(g_mode_flags_latched & mask)) {
            if (!(g_mode_flags_latched & 0x800)) {
                if (t < 0x60) {
                    (hud[player].spr[0] + g_db_index)->u0 = 0;
                    (hud[player].spr[0] + g_db_index)->v0 = 0xC3;
                    (hud[player].spr[0] + g_db_index)->w = 0x5E;
                    (hud[player].spr[0] + g_db_index)->h = 0xC;
                    if (player != 0) {
                        (hud[player].spr[0] + g_db_index)->x0 = 0xD5;
                        (hud[player].spr[0] + g_db_index)->y0 = 0x72;
                    } else {
                        (hud[player].spr[0] + g_db_index)->x0 = 9;
                        (hud[player].spr[0] + g_db_index)->y0 = 0x72;
                    }
                    Ot_AddPrim(g_db->ot, &hud[player].spr[0][g_db_index]);
                }
            } else {
                Hud_DrawCredits(0, 1, player);
                if (t < 0x60) {
                    cs = HUD_COIN_STATE(hud);
                    if (cs->credits[0] != 0) {
                        (hud[player].spr[0] + g_db_index)->u0 = 0;
                        (hud[player].spr[0] + g_db_index)->v0 = 0xAB;
                        (hud[player].spr[0] + g_db_index)->w = 0x26;
                        (hud[player].spr[0] + g_db_index)->h = 0xC;
                        (hud[player].spr[1] + g_db_index)->u0 = 0x2A;
                        (hud[player].spr[1] + g_db_index)->v0 = 0xAB;
                        (hud[player].spr[1] + g_db_index)->w = 0x62;
                        (hud[player].spr[1] + g_db_index)->h = 0xC;
                        if (player != 0) {
                            (hud[player].spr[2] + g_db_index)->u0 = 0xC0;
                            (hud[player].spr[2] + g_db_index)->v0 = 0xB4;
                            (hud[player].spr[2] + g_db_index)->w = 0x14;
                            (hud[player].spr[2] + g_db_index)->h = 0xC;
                            (hud[player].spr[0] + g_db_index)->x0 = 0xE4;
                            (hud[player].spr[0] + g_db_index)->y0 = 0x68;
                            (hud[player].spr[1] + g_db_index)->x0 = 0xD3;
                            (hud[player].spr[1] + g_db_index)->y0 = 0x7C;
                            (hud[player].spr[2] + g_db_index)->x0 = 0x114;
                            (hud[player].spr[2] + g_db_index)->y0 = 0x68;
                        } else {
                            (hud[player].spr[2] + g_db_index)->u0 = 0xC0;
                            (hud[player].spr[2] + g_db_index)->v0 = 0xA8;
                            (hud[player].spr[2] + g_db_index)->w = 0x12;
                            (hud[player].spr[2] + g_db_index)->h = 0xC;
                            (hud[player].spr[0] + g_db_index)->x0 = 0x18;
                            (hud[player].spr[0] + g_db_index)->y0 = 0x68;
                            (hud[player].spr[1] + g_db_index)->x0 = 7;
                            (hud[player].spr[1] + g_db_index)->y0 = 0x7C;
                            (hud[player].spr[2] + g_db_index)->x0 = 0x48;
                            (hud[player].spr[2] + g_db_index)->y0 = 0x68;
                        }
                        Ot_AddPrim(g_db->ot, &hud[player].spr[0][g_db_index]);
                        Ot_AddPrim(g_db->ot, &hud[player].spr[1][g_db_index]);
                        Ot_AddPrim(g_db->ot, &hud[player].spr[2][g_db_index]);
                    } else {
                        for (i = 0; i < g_hud_sprite_count; i++) {
                            Ot_AddPrim(g_db->ot, &hud[player].spr[i][g_db_index]);
                        }
                    }
                }
            }
        }
    }
}

void Hud_DrawPlayer(s32 player) {
    if ((g_system_settings & 0x1F) == 0x11) {
        Hud_DrawFreePlay(player);
        return;
    }
    switch ((g_system_settings >> 8) & 3) {
    case 0:
    case 2:
        Hud_DrawSharedCoins(player);
        break;
    case 1:
        Hud_DrawSeparateCoins(player);
        break;
    }
}

void Hud_PrintFooterStub(char *str, s32 y) {
    s32 len = strlen(str);

    Text_Print(440 - (len >> 1) * 8 - (len % 2) * 4, y, str, 6);
}

void Hud_DrawCreditsHispanic(s32 pool, s32 split, s32 player) {
    HudPrims *h = &g_hud;
    CoinState *cs;
    s32 n;
    s32 i;

    switch (g_system_settings & 0x1F) {
    case 0:
    case 1:
        cs = HUD_COIN_STATE(h);
        if (cs->credits[pool] == 0 && cs->coins[pool] == 0) {
            g_hud_sprite_count = 1;
            if (split != 0) {
                if (player != 0) {
                    (h->hud[player].spr[0] + g_db_index)->x0 = 0xD9;
                    (h->hud[player].spr[0] + g_db_index)->y0 = 0x72;
                } else {
                    (h->hud[player].spr[0] + g_db_index)->x0 = 0xD;
                    (h->hud[player].spr[0] + g_db_index)->y0 = 0x72;
                }
            } else {
                (h->hud[player].spr[0] + g_db_index)->x0 = 0x75;
                (h->hud[player].spr[0] + g_db_index)->y0 = 0xA8;
            }
            (h->hud[player].spr[0] + g_db_index)->u0 = 0;
            (h->hud[player].spr[0] + g_db_index)->v0 = 0x84;
            (h->hud[player].spr[0] + g_db_index)->w = 0x57;
            (h->hud[player].spr[0] + g_db_index)->h = 0xC;
            break;
        }
        if (g_coin.credits[pool] == 1) {
            g_hud_sprite_count = 2;
            if (split != 0) {
                if (player != 0) {
                    (h->hud[player].spr[0] + g_db_index)->x0 = 0x74;
                    (h->hud[player].spr[0] + g_db_index)->y0 = 0xD6;
                    (h->hud[player].spr[1] + g_db_index)->x0 = 0xC3;
                    (h->hud[player].spr[1] + g_db_index)->y0 = 0xD6;
                } else {
                    (h->hud[player].spr[0] + g_db_index)->x0 = 0x74;
                    (h->hud[player].spr[0] + g_db_index)->y0 = 0xD6;
                    (h->hud[player].spr[1] + g_db_index)->x0 = 0xC3;
                    (h->hud[player].spr[1] + g_db_index)->y0 = 0xD6;
                }
            } else {
                (h->hud[player].spr[0] + g_db_index)->x0 = 0x74;
                (h->hud[player].spr[0] + g_db_index)->y0 = 0xD6;
                (h->hud[player].spr[1] + g_db_index)->x0 = 0xC3;
                (h->hud[player].spr[1] + g_db_index)->y0 = 0xD6;
            }
            (h->hud[player].spr[0] + g_db_index)->u0 = 0xC0;
            (h->hud[player].spr[0] + g_db_index)->v0 = 0x84;
            (h->hud[player].spr[0] + g_db_index)->w = 0x38;
            (h->hud[player].spr[0] + g_db_index)->h = 0xC;
            (h->hud[player].spr[1] + g_db_index)->u0 = g_hud_digit_uv[g_coin.credits[pool]][0];
            (h->hud[player].spr[1] + g_db_index)->v0 = g_hud_digit_uv[g_coin.credits[pool]][1];
            (h->hud[player].spr[1] + g_db_index)->w = 0xA;
            (h->hud[player].spr[1] + g_db_index)->h = 0xC;
        } else {
            g_hud_sprite_count = 2;
            if (split != 0) {
                if (player != 0) {
                    (h->hud[player].spr[0] + g_db_index)->x0 = 0x74;
                    (h->hud[player].spr[0] + g_db_index)->y0 = 0xD6;
                    (h->hud[player].spr[1] + g_db_index)->x0 = 0xC3;
                    (h->hud[player].spr[1] + g_db_index)->y0 = 0xD6;
                } else {
                    (h->hud[player].spr[0] + g_db_index)->x0 = 0x74;
                    (h->hud[player].spr[0] + g_db_index)->y0 = 0xD6;
                    (h->hud[player].spr[1] + g_db_index)->x0 = 0xC3;
                    (h->hud[player].spr[1] + g_db_index)->y0 = 0xD6;
                }
            } else {
                (h->hud[player].spr[0] + g_db_index)->x0 = 0x74;
                (h->hud[player].spr[0] + g_db_index)->y0 = 0xD6;
                (h->hud[player].spr[1] + g_db_index)->x0 = 0xC3;
                (h->hud[player].spr[1] + g_db_index)->y0 = 0xD6;
            }
            (h->hud[player].spr[0] + g_db_index)->u0 = 0x64;
            (h->hud[player].spr[0] + g_db_index)->v0 = 0x84;
            (h->hud[player].spr[0] + g_db_index)->w = 0x41;
            (h->hud[player].spr[0] + g_db_index)->h = 0xC;
            (h->hud[player].spr[1] + g_db_index)->u0 = g_hud_digit_uv[g_coin.credits[pool]][0];
            (h->hud[player].spr[1] + g_db_index)->v0 = g_hud_digit_uv[g_coin.credits[pool]][1];
            (h->hud[player].spr[1] + g_db_index)->w = 0xA;
            (h->hud[player].spr[1] + g_db_index)->h = 0xC;
        }
        break;
    case 2:
        if (split != 0) {
            cs = HUD_COIN_STATE(h);
            n = cs->coins[pool] & 1;
            if (cs->coins[pool] == 0) {
                g_hud_sprite_count = 3;
                if (player != 0) {
                    (h->hud[player].spr[0] + g_db_index)->x0 = 0xEC;
                    (h->hud[player].spr[0] + g_db_index)->y0 = 0x63;
                    (h->hud[player].spr[1] + g_db_index)->x0 = 0xFF;
                    (h->hud[player].spr[1] + g_db_index)->y0 = 0x72;
                    (h->hud[player].spr[2] + g_db_index)->x0 = 0xED;
                    (h->hud[player].spr[2] + g_db_index)->y0 = 0x82;
                } else {
                    (h->hud[player].spr[0] + g_db_index)->x0 = 0x20;
                    (h->hud[player].spr[0] + g_db_index)->y0 = 0x64;
                    (h->hud[player].spr[1] + g_db_index)->x0 = 0x33;
                    (h->hud[player].spr[1] + g_db_index)->y0 = 0x73;
                    (h->hud[player].spr[2] + g_db_index)->x0 = 0x21;
                    (h->hud[player].spr[2] + g_db_index)->y0 = 0x83;
                }
                (h->hud[player].spr[0] + g_db_index)->u0 = 0;
                (h->hud[player].spr[0] + g_db_index)->v0 = 0x84;
                (h->hud[player].spr[0] + g_db_index)->w = 0x30;
                (h->hud[player].spr[0] + g_db_index)->h = 0xC;
                (h->hud[player].spr[1] + g_db_index)->u0 = g_hud_digit_uv[2][0];
                (h->hud[player].spr[1] + g_db_index)->v0 = g_hud_digit_uv[2][1];
                (h->hud[player].spr[1] + g_db_index)->w = 0xA;
                (h->hud[player].spr[1] + g_db_index)->h = 0xC;
                (h->hud[player].spr[2] + g_db_index)->u0 = 0xC0;
                (h->hud[player].spr[2] + g_db_index)->v0 = 0x90;
                (h->hud[player].spr[2] + g_db_index)->w = 0x2F;
                (h->hud[player].spr[2] + g_db_index)->h = 0xC;
                break;
            }
            n = 2 - n;
            if (n == 0) {
                g_hud_sprite_count = 3;
                if (player != 0) {
                    (h->hud[player].spr[0] + g_db_index)->x0 = 0xEC;
                    (h->hud[player].spr[0] + g_db_index)->y0 = 0x63;
                    (h->hud[player].spr[1] + g_db_index)->x0 = 0xFF;
                    (h->hud[player].spr[1] + g_db_index)->y0 = 0x72;
                    (h->hud[player].spr[2] + g_db_index)->x0 = 0xED;
                    (h->hud[player].spr[2] + g_db_index)->y0 = 0x82;
                } else {
                    (h->hud[player].spr[0] + g_db_index)->x0 = 0x20;
                    (h->hud[player].spr[0] + g_db_index)->y0 = 0x63;
                    (h->hud[player].spr[1] + g_db_index)->x0 = 0x33;
                    (h->hud[player].spr[1] + g_db_index)->y0 = 0x72;
                    (h->hud[player].spr[2] + g_db_index)->x0 = 0x21;
                    (h->hud[player].spr[2] + g_db_index)->y0 = 0x82;
                }
                (h->hud[player].spr[0] + g_db_index)->u0 = 0;
                (h->hud[player].spr[0] + g_db_index)->v0 = 0x84;
                (h->hud[player].spr[0] + g_db_index)->w = 0x30;
                (h->hud[player].spr[0] + g_db_index)->h = 0xC;
                (h->hud[player].spr[1] + g_db_index)->u0 = g_hud_digit_uv[2][0];
                (h->hud[player].spr[1] + g_db_index)->v0 = g_hud_digit_uv[2][1];
                (h->hud[player].spr[1] + g_db_index)->w = 0xA;
                (h->hud[player].spr[1] + g_db_index)->h = 0xC;
                (h->hud[player].spr[2] + g_db_index)->u0 = 0xC0;
                (h->hud[player].spr[2] + g_db_index)->v0 = 0x90;
                (h->hud[player].spr[2] + g_db_index)->w = 0x2F;
                (h->hud[player].spr[2] + g_db_index)->h = 0xC;
            } else if (n == 1) {
                g_hud_sprite_count = 4;
                if (player != 0) {
                    (h->hud[player].spr[0] + g_db_index)->x0 = 0xEC;
                    (h->hud[player].spr[0] + g_db_index)->y0 = 0x63;
                    (h->hud[player].spr[1] + g_db_index)->x0 = 0xFF;
                    (h->hud[player].spr[1] + g_db_index)->y0 = 0x72;
                    (h->hud[player].spr[2] + g_db_index)->x0 = 0xD8;
                    (h->hud[player].spr[2] + g_db_index)->y0 = 0x82;
                    (h->hud[player].spr[3] + g_db_index)->x0 = 0x10B;
                    (h->hud[player].spr[3] + g_db_index)->y0 = 0x82;
                } else {
                    (h->hud[player].spr[0] + g_db_index)->x0 = 0x20;
                    (h->hud[player].spr[0] + g_db_index)->y0 = 0x63;
                    (h->hud[player].spr[1] + g_db_index)->x0 = 0x33;
                    (h->hud[player].spr[1] + g_db_index)->y0 = 0x72;
                    (h->hud[player].spr[2] + g_db_index)->x0 = 0xC;
                    (h->hud[player].spr[2] + g_db_index)->y0 = 0x82;
                    (h->hud[player].spr[3] + g_db_index)->x0 = 0x3F;
                    (h->hud[player].spr[3] + g_db_index)->y0 = 0x82;
                }
                (h->hud[player].spr[0] + g_db_index)->u0 = 0;
                (h->hud[player].spr[0] + g_db_index)->v0 = 0x84;
                (h->hud[player].spr[0] + g_db_index)->w = 0x30;
                (h->hud[player].spr[0] + g_db_index)->h = 0xC;
                (h->hud[player].spr[1] + g_db_index)->u0 = g_hud_digit_uv[1][0];
                (h->hud[player].spr[1] + g_db_index)->v0 = g_hud_digit_uv[1][1];
                (h->hud[player].spr[1] + g_db_index)->w = 0xA;
                (h->hud[player].spr[1] + g_db_index)->h = 0xC;
                (h->hud[player].spr[2] + g_db_index)->u0 = 0x64;
                (h->hud[player].spr[2] + g_db_index)->v0 = 0x90;
                (h->hud[player].spr[2] + g_db_index)->w = 0x29;
                (h->hud[player].spr[2] + g_db_index)->h = 0xC;
                (h->hud[player].spr[3] + g_db_index)->u0 = 0xC0;
                (h->hud[player].spr[3] + g_db_index)->v0 = 0x9C;
                (h->hud[player].spr[3] + g_db_index)->w = 0x26;
                (h->hud[player].spr[3] + g_db_index)->h = 0xC;
            } else {
                g_hud_sprite_count = 4;
                if (player != 0) {
                    (h->hud[player].spr[0] + g_db_index)->x0 = 0xEC;
                    (h->hud[player].spr[0] + g_db_index)->y0 = 0x63;
                    (h->hud[player].spr[1] + g_db_index)->x0 = 0xFF;
                    (h->hud[player].spr[1] + g_db_index)->y0 = 0x72;
                    (h->hud[player].spr[2] + g_db_index)->x0 = 0xD6;
                    (h->hud[player].spr[2] + g_db_index)->y0 = 0x82;
                    (h->hud[player].spr[3] + g_db_index)->x0 = 0x109;
                    (h->hud[player].spr[3] + g_db_index)->y0 = 0x82;
                } else {
                    (h->hud[player].spr[0] + g_db_index)->x0 = 0x20;
                    (h->hud[player].spr[0] + g_db_index)->y0 = 0x63;
                    (h->hud[player].spr[1] + g_db_index)->x0 = 0x33;
                    (h->hud[player].spr[1] + g_db_index)->y0 = 0x72;
                    (h->hud[player].spr[2] + g_db_index)->x0 = 8;
                    (h->hud[player].spr[2] + g_db_index)->y0 = 0x82;
                    (h->hud[player].spr[3] + g_db_index)->x0 = 0x3B;
                    (h->hud[player].spr[3] + g_db_index)->y0 = 0x82;
                }
                (h->hud[player].spr[0] + g_db_index)->u0 = 0;
                (h->hud[player].spr[0] + g_db_index)->v0 = 0x84;
                (h->hud[player].spr[0] + g_db_index)->w = 0x30;
                (h->hud[player].spr[0] + g_db_index)->h = 0xC;
                (h->hud[player].spr[1] + g_db_index)->u0 = g_hud_digit_uv[n][0];
                (h->hud[player].spr[1] + g_db_index)->v0 = g_hud_digit_uv[n][1];
                (h->hud[player].spr[1] + g_db_index)->w = 0xA;
                (h->hud[player].spr[1] + g_db_index)->h = 0xC;
                (h->hud[player].spr[2] + g_db_index)->u0 = 0x64;
                (h->hud[player].spr[2] + g_db_index)->v0 = 0x90;
                (h->hud[player].spr[2] + g_db_index)->w = 0x29;
                (h->hud[player].spr[2] + g_db_index)->h = 0xC;
                (h->hud[player].spr[3] + g_db_index)->u0 = 0xC0;
                (h->hud[player].spr[3] + g_db_index)->v0 = 0x90;
                (h->hud[player].spr[3] + g_db_index)->w = 0x2F;
                (h->hud[player].spr[3] + g_db_index)->h = 0xC;
            }
            break;
        }
        cs = HUD_COIN_STATE(h);
        n = cs->coins[pool] & 1;
        if (cs->credits[pool] == 0 && cs->coins[pool] == 0) {
            g_hud_sprite_count = 3;
            (h->hud[player].spr[0] + g_db_index)->x0 = 0x67;
            (h->hud[player].spr[0] + g_db_index)->y0 = 0xA8;
            (h->hud[player].spr[1] + g_db_index)->x0 = 0x9D;
            (h->hud[player].spr[1] + g_db_index)->y0 = 0xA8;
            (h->hud[player].spr[2] + g_db_index)->x0 = 0xAF;
            (h->hud[player].spr[2] + g_db_index)->y0 = 0xA8;
            (h->hud[player].spr[0] + g_db_index)->u0 = 0;
            (h->hud[player].spr[0] + g_db_index)->v0 = 0x84;
            (h->hud[player].spr[0] + g_db_index)->w = 0x30;
            (h->hud[player].spr[0] + g_db_index)->h = 0xC;
            (h->hud[player].spr[1] + g_db_index)->u0 = g_hud_digit_uv[2][0];
            (h->hud[player].spr[1] + g_db_index)->v0 = g_hud_digit_uv[2][1];
            (h->hud[player].spr[1] + g_db_index)->w = 0xA;
            (h->hud[player].spr[1] + g_db_index)->h = 0xC;
            (h->hud[player].spr[2] + g_db_index)->u0 = 0xC0;
            (h->hud[player].spr[2] + g_db_index)->v0 = 0x90;
            (h->hud[player].spr[2] + g_db_index)->w = 0x2F;
            (h->hud[player].spr[2] + g_db_index)->h = 0xC;
            break;
        }
        if (g_coin.credits[pool] < 2) {
            g_hud_sprite_count = 7;
            (h->hud[player].spr[7] + g_db_index)->x0 = 0x5C;
            (h->hud[player].spr[7] + g_db_index)->y0 = 0xD6;
            (h->hud[player].spr[8] + g_db_index)->x0 = 0xA5;
            (h->hud[player].spr[8] + g_db_index)->y0 = 0xD6;
            (h->hud[player].spr[9] + g_db_index)->x0 = 0xB4;
            (h->hud[player].spr[9] + g_db_index)->y0 = 0xD6;
            (h->hud[player].spr[10] + g_db_index)->x0 = 0xC0;
            (h->hud[player].spr[10] + g_db_index)->y0 = 0xD6;
            (h->hud[player].spr[11] + g_db_index)->x0 = 0xCC;
            (h->hud[player].spr[11] + g_db_index)->y0 = 0xD6;
            (h->hud[player].spr[12] + g_db_index)->x0 = 0xD8;
            (h->hud[player].spr[12] + g_db_index)->y0 = 0xD6;
            (h->hud[player].spr[13] + g_db_index)->x0 = 0xE4;
            (h->hud[player].spr[13] + g_db_index)->y0 = 0xD6;
            (h->hud[player].spr[7] + g_db_index)->u0 = 0xC0;
            (h->hud[player].spr[7] + g_db_index)->v0 = 0x84;
            (h->hud[player].spr[7] + g_db_index)->w = 0x38;
            (h->hud[player].spr[7] + g_db_index)->h = 0xC;
            (h->hud[player].spr[8] + g_db_index)->u0 = g_hud_digit_uv[g_coin.credits[pool]][0];
            (h->hud[player].spr[8] + g_db_index)->v0 = g_hud_digit_uv[g_coin.credits[pool]][1];
            (h->hud[player].spr[8] + g_db_index)->w = 0xA;
            (h->hud[player].spr[8] + g_db_index)->h = 0xC;
            (h->hud[player].spr[9] + g_db_index)->u0 = g_hud_digit_uv[11][0];
            (h->hud[player].spr[9] + g_db_index)->v0 = g_hud_digit_uv[11][1];
            (h->hud[player].spr[9] + g_db_index)->w = 0xA;
            (h->hud[player].spr[9] + g_db_index)->h = 0xC;
            (h->hud[player].spr[10] + g_db_index)->u0 = g_hud_digit_uv[g_coin.coins[pool] & 1][0];
            (h->hud[player].spr[10] + g_db_index)->v0 = g_hud_digit_uv[g_coin.coins[pool] & 1][1];
            (h->hud[player].spr[10] + g_db_index)->w = 0xA;
            (h->hud[player].spr[10] + g_db_index)->h = 0xC;
            (h->hud[player].spr[11] + g_db_index)->u0 = g_hud_digit_uv[10][0];
            (h->hud[player].spr[11] + g_db_index)->v0 = g_hud_digit_uv[10][1];
            (h->hud[player].spr[11] + g_db_index)->w = 0xA;
            (h->hud[player].spr[11] + g_db_index)->h = 0xC;
            (h->hud[player].spr[12] + g_db_index)->u0 = g_hud_digit_uv[2][0];
            (h->hud[player].spr[12] + g_db_index)->v0 = g_hud_digit_uv[2][1];
            (h->hud[player].spr[12] + g_db_index)->w = 0xA;
            (h->hud[player].spr[12] + g_db_index)->h = 0xC;
            (h->hud[player].spr[13] + g_db_index)->u0 = g_hud_digit_uv[12][0];
            (h->hud[player].spr[13] + g_db_index)->v0 = g_hud_digit_uv[12][1];
            (h->hud[player].spr[13] + g_db_index)->w = 0xA;
            (h->hud[player].spr[13] + g_db_index)->h = 0xC;
        } else if (g_coin.credits[pool] == 9) {
            g_hud_sprite_count = 2;
            (h->hud[player].spr[7] + g_db_index)->x0 = 0x5C;
            (h->hud[player].spr[7] + g_db_index)->y0 = 0xD6;
            (h->hud[player].spr[8] + g_db_index)->x0 = 0xA5;
            (h->hud[player].spr[8] + g_db_index)->y0 = 0xD6;
            (h->hud[player].spr[7] + g_db_index)->u0 = 0x64;
            (h->hud[player].spr[7] + g_db_index)->v0 = 0x84;
            (h->hud[player].spr[7] + g_db_index)->w = 0x41;
            (h->hud[player].spr[7] + g_db_index)->h = 0xC;
            (h->hud[player].spr[8] + g_db_index)->u0 = g_hud_digit_uv[g_coin.credits[pool]][0];
            (h->hud[player].spr[8] + g_db_index)->v0 = g_hud_digit_uv[g_coin.credits[pool]][1];
            (h->hud[player].spr[8] + g_db_index)->w = 0xA;
            (h->hud[player].spr[8] + g_db_index)->h = 0xC;
        } else {
            g_hud_sprite_count = 7;
            (h->hud[player].spr[7] + g_db_index)->x0 = 0x5C;
            (h->hud[player].spr[7] + g_db_index)->y0 = 0xD6;
            (h->hud[player].spr[8] + g_db_index)->x0 = 0xA5;
            (h->hud[player].spr[8] + g_db_index)->y0 = 0xD6;
            (h->hud[player].spr[9] + g_db_index)->x0 = 0xB4;
            (h->hud[player].spr[9] + g_db_index)->y0 = 0xD6;
            (h->hud[player].spr[10] + g_db_index)->x0 = 0xC0;
            (h->hud[player].spr[10] + g_db_index)->y0 = 0xD6;
            (h->hud[player].spr[11] + g_db_index)->x0 = 0xCC;
            (h->hud[player].spr[11] + g_db_index)->y0 = 0xD6;
            (h->hud[player].spr[12] + g_db_index)->x0 = 0xD8;
            (h->hud[player].spr[12] + g_db_index)->y0 = 0xD6;
            (h->hud[player].spr[13] + g_db_index)->x0 = 0xE4;
            (h->hud[player].spr[13] + g_db_index)->y0 = 0xD6;
            (h->hud[player].spr[7] + g_db_index)->u0 = 0x64;
            (h->hud[player].spr[7] + g_db_index)->v0 = 0x84;
            (h->hud[player].spr[7] + g_db_index)->w = 0x41;
            (h->hud[player].spr[7] + g_db_index)->h = 0xC;
            (h->hud[player].spr[8] + g_db_index)->u0 = g_hud_digit_uv[g_coin.credits[pool]][0];
            (h->hud[player].spr[8] + g_db_index)->v0 = g_hud_digit_uv[g_coin.credits[pool]][1];
            (h->hud[player].spr[8] + g_db_index)->w = 0xA;
            (h->hud[player].spr[8] + g_db_index)->h = 0xC;
            (h->hud[player].spr[9] + g_db_index)->u0 = g_hud_digit_uv[11][0];
            (h->hud[player].spr[9] + g_db_index)->v0 = g_hud_digit_uv[11][1];
            (h->hud[player].spr[9] + g_db_index)->w = 0xA;
            (h->hud[player].spr[9] + g_db_index)->h = 0xC;
            (h->hud[player].spr[10] + g_db_index)->u0 = g_hud_digit_uv[g_coin.coins[pool] & 1][0];
            (h->hud[player].spr[10] + g_db_index)->v0 = g_hud_digit_uv[g_coin.coins[pool] & 1][1];
            (h->hud[player].spr[10] + g_db_index)->w = 0xA;
            (h->hud[player].spr[10] + g_db_index)->h = 0xC;
            (h->hud[player].spr[11] + g_db_index)->u0 = g_hud_digit_uv[10][0];
            (h->hud[player].spr[11] + g_db_index)->v0 = g_hud_digit_uv[10][1];
            (h->hud[player].spr[11] + g_db_index)->w = 0xA;
            (h->hud[player].spr[11] + g_db_index)->h = 0xC;
            (h->hud[player].spr[12] + g_db_index)->u0 = g_hud_digit_uv[2][0];
            (h->hud[player].spr[12] + g_db_index)->v0 = g_hud_digit_uv[2][1];
            (h->hud[player].spr[12] + g_db_index)->w = 0xA;
            (h->hud[player].spr[12] + g_db_index)->h = 0xC;
            (h->hud[player].spr[13] + g_db_index)->u0 = g_hud_digit_uv[12][0];
            (h->hud[player].spr[13] + g_db_index)->v0 = g_hud_digit_uv[12][1];
            (h->hud[player].spr[13] + g_db_index)->w = 0xA;
            (h->hud[player].spr[13] + g_db_index)->h = 0xC;
        }
        switch ((g_system_settings >> 8) & 3) {
        case 0:
        case 2:
            if (player == 0) {
                for (i = 0; i < g_hud_sprite_count; i++) {
                    Ot_AddPrim(g_db->ot, &h->hud[pool].spr[i + 7][g_db_index]);
                }
            }
            break;
        case 1:
            for (i = 0; i < g_hud_sprite_count; i++) {
                if (pool != 0) {
                    h->hud[pool].spr[i + 7][g_db_index].x0 += 0x50;
                } else {
                    h->hud[pool].spr[i + 7][g_db_index].x0 -= 0x54;
                }
                Ot_AddPrim(g_db->ot, &h->hud[pool].spr[i + 7][g_db_index]);
            }
            break;
        }
        if (g_coin.credits[pool] != 0) {
            g_hud_sprite_count = 0;
            break;
        }
        n = 2 - n;
        if (n == 0) {
            g_hud_sprite_count = 3;
            if (((g_system_settings >> 8) & 3) == 1) {
                (h->hud[player].spr[0] + g_db_index)->x0 = 0x88;
                (h->hud[player].spr[0] + g_db_index)->y0 = 0xA8;
                (h->hud[player].spr[1] + g_db_index)->x0 = 0x9B;
                (h->hud[player].spr[1] + g_db_index)->y0 = 0xA8;
                (h->hud[player].spr[2] + g_db_index)->x0 = 0x89;
                (h->hud[player].spr[2] + g_db_index)->y0 = 0xA8;
            } else {
                (h->hud[player].spr[0] + g_db_index)->x0 = 0x67;
                (h->hud[player].spr[0] + g_db_index)->y0 = 0xA8;
                (h->hud[player].spr[1] + g_db_index)->x0 = 0x9D;
                (h->hud[player].spr[1] + g_db_index)->y0 = 0xA8;
                (h->hud[player].spr[2] + g_db_index)->x0 = 0xAF;
                (h->hud[player].spr[2] + g_db_index)->y0 = 0xA8;
            }
            (h->hud[player].spr[0] + g_db_index)->u0 = 0;
            (h->hud[player].spr[0] + g_db_index)->v0 = 0x84;
            (h->hud[player].spr[0] + g_db_index)->w = 0x30;
            (h->hud[player].spr[0] + g_db_index)->h = 0xC;
            (h->hud[player].spr[1] + g_db_index)->u0 = g_hud_digit_uv[2][0];
            (h->hud[player].spr[1] + g_db_index)->v0 = g_hud_digit_uv[2][1];
            (h->hud[player].spr[1] + g_db_index)->w = 0xA;
            (h->hud[player].spr[1] + g_db_index)->h = 0xC;
            (h->hud[player].spr[2] + g_db_index)->u0 = 0xC0;
            (h->hud[player].spr[2] + g_db_index)->v0 = 0x90;
            (h->hud[player].spr[2] + g_db_index)->w = 0x2F;
            (h->hud[player].spr[2] + g_db_index)->h = 0xC;
        }
        if (n == 1) {
            g_hud_sprite_count = 4;
            if (((g_system_settings >> 8) & 3) == 1) {
                (h->hud[player].spr[0] + g_db_index)->x0 = 0x88;
                (h->hud[player].spr[0] + g_db_index)->y0 = 0x99;
                (h->hud[player].spr[1] + g_db_index)->x0 = 0x9B;
                (h->hud[player].spr[1] + g_db_index)->y0 = 0xA8;
                (h->hud[player].spr[2] + g_db_index)->x0 = 0x74;
                (h->hud[player].spr[2] + g_db_index)->y0 = 0xB7;
                (h->hud[player].spr[3] + g_db_index)->x0 = 0xA7;
                (h->hud[player].spr[3] + g_db_index)->y0 = 0xB7;
            } else {
                (h->hud[player].spr[0] + g_db_index)->x0 = 0x50;
                (h->hud[player].spr[0] + g_db_index)->y0 = 0xA8;
                (h->hud[player].spr[1] + g_db_index)->x0 = 0x8A;
                (h->hud[player].spr[1] + g_db_index)->y0 = 0xA8;
                (h->hud[player].spr[2] + g_db_index)->x0 = 0x9E;
                (h->hud[player].spr[2] + g_db_index)->y0 = 0xA8;
                (h->hud[player].spr[3] + g_db_index)->x0 = 0xCF;
                (h->hud[player].spr[3] + g_db_index)->y0 = 0xA8;
            }
            (h->hud[player].spr[0] + g_db_index)->u0 = 0;
            (h->hud[player].spr[0] + g_db_index)->v0 = 0x84;
            (h->hud[player].spr[0] + g_db_index)->w = 0x30;
            (h->hud[player].spr[0] + g_db_index)->h = 0xC;
            (h->hud[player].spr[1] + g_db_index)->u0 = g_hud_digit_uv[1][0];
            (h->hud[player].spr[1] + g_db_index)->v0 = g_hud_digit_uv[1][1];
            (h->hud[player].spr[1] + g_db_index)->w = 0xA;
            (h->hud[player].spr[1] + g_db_index)->h = 0xC;
            (h->hud[player].spr[2] + g_db_index)->u0 = 0x64;
            (h->hud[player].spr[2] + g_db_index)->v0 = 0x90;
            (h->hud[player].spr[2] + g_db_index)->w = 0x29;
            (h->hud[player].spr[2] + g_db_index)->h = 0xC;
            (h->hud[player].spr[3] + g_db_index)->u0 = 0xC0;
            (h->hud[player].spr[3] + g_db_index)->v0 = 0x9C;
            (h->hud[player].spr[3] + g_db_index)->w = 0x26;
            (h->hud[player].spr[3] + g_db_index)->h = 0xC;
        } else {
            g_hud_sprite_count = 4;
            if (((g_system_settings >> 8) & 3) == 1) {
                (h->hud[player].spr[0] + g_db_index)->x0 = 0x88;
                (h->hud[player].spr[0] + g_db_index)->y0 = 0x99;
                (h->hud[player].spr[1] + g_db_index)->x0 = 0x9B;
                (h->hud[player].spr[1] + g_db_index)->y0 = 0xA8;
                (h->hud[player].spr[2] + g_db_index)->x0 = 0x70;
                (h->hud[player].spr[2] + g_db_index)->y0 = 0xB7;
                (h->hud[player].spr[3] + g_db_index)->x0 = 0xA3;
                (h->hud[player].spr[3] + g_db_index)->y0 = 0xB7;
            } else {
                (h->hud[player].spr[0] + g_db_index)->x0 = 0x50;
                (h->hud[player].spr[0] + g_db_index)->y0 = 0xA8;
                (h->hud[player].spr[1] + g_db_index)->x0 = 0x8A;
                (h->hud[player].spr[1] + g_db_index)->y0 = 0xA8;
                (h->hud[player].spr[2] + g_db_index)->x0 = 0x9E;
                (h->hud[player].spr[2] + g_db_index)->y0 = 0xA8;
                (h->hud[player].spr[3] + g_db_index)->x0 = 0xCF;
                (h->hud[player].spr[3] + g_db_index)->y0 = 0xA8;
            }
            (h->hud[player].spr[0] + g_db_index)->u0 = 0;
            (h->hud[player].spr[0] + g_db_index)->v0 = 0x84;
            (h->hud[player].spr[0] + g_db_index)->w = 0x30;
            (h->hud[player].spr[0] + g_db_index)->h = 0xC;
            (h->hud[player].spr[1] + g_db_index)->u0 = g_hud_digit_uv[n][0];
            (h->hud[player].spr[1] + g_db_index)->v0 = g_hud_digit_uv[n][1];
            (h->hud[player].spr[1] + g_db_index)->w = 0xA;
            (h->hud[player].spr[1] + g_db_index)->h = 0xC;
            (h->hud[player].spr[2] + g_db_index)->u0 = 0x64;
            (h->hud[player].spr[2] + g_db_index)->v0 = 0x90;
            (h->hud[player].spr[2] + g_db_index)->w = 0x29;
            (h->hud[player].spr[2] + g_db_index)->h = 0xC;
            (h->hud[player].spr[3] + g_db_index)->u0 = 0xC0;
            (h->hud[player].spr[3] + g_db_index)->v0 = 0x90;
            (h->hud[player].spr[3] + g_db_index)->w = 0x2F;
            (h->hud[player].spr[3] + g_db_index)->h = 0xC;
        }
        break;
    }
}

void Hud_DrawCreditsBrazil(s32 pool, s32 split, s32 player) {
    HudPrims *h = &g_hud;
    CoinState *cs;
    s32 n;
    s32 i;

    switch (g_system_settings & 0x1F) {
    case 0:
    case 1:
    case 2:
        cs = HUD_COIN_STATE(h);
        if (cs->credits[pool] == 0 && cs->coins[pool] == 0) {
            g_hud_sprite_count = 1;
            if (split != 0) {
                if (player != 0) {
                    (h->hud[player].spr[0] + g_db_index)->x0 = 0xD9;
                    (h->hud[player].spr[0] + g_db_index)->y0 = 0x72;
                } else {
                    (h->hud[player].spr[0] + g_db_index)->x0 = 0xD;
                    (h->hud[player].spr[0] + g_db_index)->y0 = 0x72;
                }
            } else {
                (h->hud[player].spr[0] + g_db_index)->x0 = 0x75;
                (h->hud[player].spr[0] + g_db_index)->y0 = 0xA8;
            }
            (h->hud[player].spr[0] + g_db_index)->u0 = 0;
            (h->hud[player].spr[0] + g_db_index)->v0 = 0x84;
            (h->hud[player].spr[0] + g_db_index)->w = 0x57;
            (h->hud[player].spr[0] + g_db_index)->h = 0xC;
            break;
        }
        if (g_coin.credits[pool] == 1) {
            g_hud_sprite_count = 2;
            if (split != 0) {
                if (player != 0) {
                    (h->hud[player].spr[0] + g_db_index)->x0 = 0x74;
                    (h->hud[player].spr[0] + g_db_index)->y0 = 0xD6;
                    (h->hud[player].spr[1] + g_db_index)->x0 = 0xC3;
                    (h->hud[player].spr[1] + g_db_index)->y0 = 0xD6;
                } else {
                    (h->hud[player].spr[0] + g_db_index)->x0 = 0x74;
                    (h->hud[player].spr[0] + g_db_index)->y0 = 0xD6;
                    (h->hud[player].spr[1] + g_db_index)->x0 = 0xC3;
                    (h->hud[player].spr[1] + g_db_index)->y0 = 0xD6;
                }
            } else {
                (h->hud[player].spr[0] + g_db_index)->x0 = 0x74;
                (h->hud[player].spr[0] + g_db_index)->y0 = 0xD6;
                (h->hud[player].spr[1] + g_db_index)->x0 = 0xC3;
                (h->hud[player].spr[1] + g_db_index)->y0 = 0xD6;
            }
            (h->hud[player].spr[0] + g_db_index)->u0 = 0xC0;
            (h->hud[player].spr[0] + g_db_index)->v0 = 0x84;
            (h->hud[player].spr[0] + g_db_index)->w = 0x38;
            (h->hud[player].spr[0] + g_db_index)->h = 0xC;
            (h->hud[player].spr[1] + g_db_index)->u0 = g_hud_digit_uv[g_coin.credits[pool]][0];
            (h->hud[player].spr[1] + g_db_index)->v0 = g_hud_digit_uv[g_coin.credits[pool]][1];
            (h->hud[player].spr[1] + g_db_index)->w = 0xA;
            (h->hud[player].spr[1] + g_db_index)->h = 0xC;
        } else {
            g_hud_sprite_count = 2;
            if (split != 0) {
                if (player != 0) {
                    (h->hud[player].spr[0] + g_db_index)->x0 = 0x74;
                    (h->hud[player].spr[0] + g_db_index)->y0 = 0xD6;
                    (h->hud[player].spr[1] + g_db_index)->x0 = 0xC3;
                    (h->hud[player].spr[1] + g_db_index)->y0 = 0xD6;
                } else {
                    (h->hud[player].spr[0] + g_db_index)->x0 = 0x74;
                    (h->hud[player].spr[0] + g_db_index)->y0 = 0xD6;
                    (h->hud[player].spr[1] + g_db_index)->x0 = 0xC3;
                    (h->hud[player].spr[1] + g_db_index)->y0 = 0xD6;
                }
            } else {
                (h->hud[player].spr[0] + g_db_index)->x0 = 0x74;
                (h->hud[player].spr[0] + g_db_index)->y0 = 0xD6;
                (h->hud[player].spr[1] + g_db_index)->x0 = 0xC3;
                (h->hud[player].spr[1] + g_db_index)->y0 = 0xD6;
            }
            (h->hud[player].spr[0] + g_db_index)->u0 = 0x64;
            (h->hud[player].spr[0] + g_db_index)->v0 = 0x84;
            (h->hud[player].spr[0] + g_db_index)->w = 0x41;
            (h->hud[player].spr[0] + g_db_index)->h = 0xC;
            (h->hud[player].spr[1] + g_db_index)->u0 = g_hud_digit_uv[g_coin.credits[pool]][0];
            (h->hud[player].spr[1] + g_db_index)->v0 = g_hud_digit_uv[g_coin.credits[pool]][1];
            (h->hud[player].spr[1] + g_db_index)->w = 0xA;
            (h->hud[player].spr[1] + g_db_index)->h = 0xC;
        }
        break;
    case 3:
        if (split != 0) {
            cs = HUD_COIN_STATE(h);
            n = cs->coins[pool] & 1;
            if (cs->coins[pool] == 0) {
                g_hud_sprite_count = 3;
                if (player != 0) {
                    (h->hud[player].spr[0] + g_db_index)->x0 = 0xEC;
                    (h->hud[player].spr[0] + g_db_index)->y0 = 0x63;
                    (h->hud[player].spr[1] + g_db_index)->x0 = 0xFF;
                    (h->hud[player].spr[1] + g_db_index)->y0 = 0x72;
                    (h->hud[player].spr[2] + g_db_index)->x0 = 0xED;
                    (h->hud[player].spr[2] + g_db_index)->y0 = 0x82;
                } else {
                    (h->hud[player].spr[0] + g_db_index)->x0 = 0x20;
                    (h->hud[player].spr[0] + g_db_index)->y0 = 0x63;
                    (h->hud[player].spr[1] + g_db_index)->x0 = 0x33;
                    (h->hud[player].spr[1] + g_db_index)->y0 = 0x72;
                    (h->hud[player].spr[2] + g_db_index)->x0 = 0x21;
                    (h->hud[player].spr[2] + g_db_index)->y0 = 0x82;
                }
                (h->hud[player].spr[0] + g_db_index)->u0 = 0;
                (h->hud[player].spr[0] + g_db_index)->v0 = 0x84;
                (h->hud[player].spr[0] + g_db_index)->w = 0x30;
                (h->hud[player].spr[0] + g_db_index)->h = 0xC;
                (h->hud[player].spr[1] + g_db_index)->u0 = g_hud_digit_uv[2][0];
                (h->hud[player].spr[1] + g_db_index)->v0 = g_hud_digit_uv[2][1];
                (h->hud[player].spr[1] + g_db_index)->w = 0xA;
                (h->hud[player].spr[1] + g_db_index)->h = 0xC;
                (h->hud[player].spr[2] + g_db_index)->u0 = 0xC0;
                (h->hud[player].spr[2] + g_db_index)->v0 = 0x90;
                (h->hud[player].spr[2] + g_db_index)->w = 0x2F;
                (h->hud[player].spr[2] + g_db_index)->h = 0xC;
                break;
            }
            n = 2 - n;
            if (n == 0) {
                g_hud_sprite_count = 3;
                if (player != 0) {
                    (h->hud[player].spr[0] + g_db_index)->x0 = 0xEC;
                    (h->hud[player].spr[0] + g_db_index)->y0 = 0x63;
                    (h->hud[player].spr[1] + g_db_index)->x0 = 0xFF;
                    (h->hud[player].spr[1] + g_db_index)->y0 = 0x72;
                    (h->hud[player].spr[2] + g_db_index)->x0 = 0xED;
                    (h->hud[player].spr[2] + g_db_index)->y0 = 0x82;
                } else {
                    (h->hud[player].spr[0] + g_db_index)->x0 = 0x20;
                    (h->hud[player].spr[0] + g_db_index)->y0 = 0x63;
                    (h->hud[player].spr[1] + g_db_index)->x0 = 0x33;
                    (h->hud[player].spr[1] + g_db_index)->y0 = 0x72;
                    (h->hud[player].spr[2] + g_db_index)->x0 = 0x21;
                    (h->hud[player].spr[2] + g_db_index)->y0 = 0x82;
                }
                (h->hud[player].spr[0] + g_db_index)->u0 = 0;
                (h->hud[player].spr[0] + g_db_index)->v0 = 0x84;
                (h->hud[player].spr[0] + g_db_index)->w = 0x30;
                (h->hud[player].spr[0] + g_db_index)->h = 0xC;
                (h->hud[player].spr[1] + g_db_index)->u0 = g_hud_digit_uv[2][0];
                (h->hud[player].spr[1] + g_db_index)->v0 = g_hud_digit_uv[2][1];
                (h->hud[player].spr[1] + g_db_index)->w = 0xA;
                (h->hud[player].spr[1] + g_db_index)->h = 0xC;
                (h->hud[player].spr[2] + g_db_index)->u0 = 0xC0;
                (h->hud[player].spr[2] + g_db_index)->v0 = 0x90;
                (h->hud[player].spr[2] + g_db_index)->w = 0x2F;
                (h->hud[player].spr[2] + g_db_index)->h = 0xC;
            } else if (n == 1) {
                g_hud_sprite_count = 4;
                if (player != 0) {
                    (h->hud[player].spr[0] + g_db_index)->x0 = 0xEC;
                    (h->hud[player].spr[0] + g_db_index)->y0 = 0x63;
                    (h->hud[player].spr[1] + g_db_index)->x0 = 0xFF;
                    (h->hud[player].spr[1] + g_db_index)->y0 = 0x72;
                    (h->hud[player].spr[2] + g_db_index)->x0 = 0xD8;
                    (h->hud[player].spr[2] + g_db_index)->y0 = 0x82;
                    (h->hud[player].spr[3] + g_db_index)->x0 = 0x10B;
                    (h->hud[player].spr[3] + g_db_index)->y0 = 0x82;
                } else {
                    (h->hud[player].spr[0] + g_db_index)->x0 = 0x20;
                    (h->hud[player].spr[0] + g_db_index)->y0 = 0x63;
                    (h->hud[player].spr[1] + g_db_index)->x0 = 0x33;
                    (h->hud[player].spr[1] + g_db_index)->y0 = 0x72;
                    (h->hud[player].spr[2] + g_db_index)->x0 = 0xC;
                    (h->hud[player].spr[2] + g_db_index)->y0 = 0x82;
                    (h->hud[player].spr[3] + g_db_index)->x0 = 0x3F;
                    (h->hud[player].spr[3] + g_db_index)->y0 = 0x82;
                }
                (h->hud[player].spr[0] + g_db_index)->u0 = 0;
                (h->hud[player].spr[0] + g_db_index)->v0 = 0x84;
                (h->hud[player].spr[0] + g_db_index)->w = 0x30;
                (h->hud[player].spr[0] + g_db_index)->h = 0xC;
                (h->hud[player].spr[1] + g_db_index)->u0 = g_hud_digit_uv[1][0];
                (h->hud[player].spr[1] + g_db_index)->v0 = g_hud_digit_uv[1][1];
                (h->hud[player].spr[1] + g_db_index)->w = 0xA;
                (h->hud[player].spr[1] + g_db_index)->h = 0xC;
                (h->hud[player].spr[2] + g_db_index)->u0 = 0x64;
                (h->hud[player].spr[2] + g_db_index)->v0 = 0x90;
                (h->hud[player].spr[2] + g_db_index)->w = 0x29;
                (h->hud[player].spr[2] + g_db_index)->h = 0xC;
                (h->hud[player].spr[3] + g_db_index)->u0 = 0xC0;
                (h->hud[player].spr[3] + g_db_index)->v0 = 0x9C;
                (h->hud[player].spr[3] + g_db_index)->w = 0x26;
                (h->hud[player].spr[3] + g_db_index)->h = 0xC;
            } else {
                g_hud_sprite_count = 4;
                if (player != 0) {
                    (h->hud[player].spr[0] + g_db_index)->x0 = 0xEC;
                    (h->hud[player].spr[0] + g_db_index)->y0 = 0x63;
                    (h->hud[player].spr[1] + g_db_index)->x0 = 0xFF;
                    (h->hud[player].spr[1] + g_db_index)->y0 = 0x72;
                    (h->hud[player].spr[2] + g_db_index)->x0 = 0xD6;
                    (h->hud[player].spr[2] + g_db_index)->y0 = 0x82;
                    (h->hud[player].spr[3] + g_db_index)->x0 = 0x109;
                    (h->hud[player].spr[3] + g_db_index)->y0 = 0x82;
                } else {
                    (h->hud[player].spr[0] + g_db_index)->x0 = 0x20;
                    (h->hud[player].spr[0] + g_db_index)->y0 = 0x63;
                    (h->hud[player].spr[1] + g_db_index)->x0 = 0x33;
                    (h->hud[player].spr[1] + g_db_index)->y0 = 0x72;
                    (h->hud[player].spr[2] + g_db_index)->x0 = 8;
                    (h->hud[player].spr[2] + g_db_index)->y0 = 0x82;
                    (h->hud[player].spr[3] + g_db_index)->x0 = 0x3B;
                    (h->hud[player].spr[3] + g_db_index)->y0 = 0x82;
                }
                (h->hud[player].spr[0] + g_db_index)->u0 = 0;
                (h->hud[player].spr[0] + g_db_index)->v0 = 0x84;
                (h->hud[player].spr[0] + g_db_index)->w = 0x30;
                (h->hud[player].spr[0] + g_db_index)->h = 0xC;
                (h->hud[player].spr[1] + g_db_index)->u0 = g_hud_digit_uv[n][0];
                (h->hud[player].spr[1] + g_db_index)->v0 = g_hud_digit_uv[n][1];
                (h->hud[player].spr[1] + g_db_index)->w = 0xA;
                (h->hud[player].spr[1] + g_db_index)->h = 0xC;
                (h->hud[player].spr[2] + g_db_index)->u0 = 0x64;
                (h->hud[player].spr[2] + g_db_index)->v0 = 0x90;
                (h->hud[player].spr[2] + g_db_index)->w = 0x29;
                (h->hud[player].spr[2] + g_db_index)->h = 0xC;
                (h->hud[player].spr[3] + g_db_index)->u0 = 0xC0;
                (h->hud[player].spr[3] + g_db_index)->v0 = 0x90;
                (h->hud[player].spr[3] + g_db_index)->w = 0x2F;
                (h->hud[player].spr[3] + g_db_index)->h = 0xC;
            }
            break;
        }
        cs = HUD_COIN_STATE(h);
        n = cs->coins[pool] & 1;
        if (cs->credits[pool] == 0 && cs->coins[pool] == 0) {
            g_hud_sprite_count = 3;
            (h->hud[player].spr[0] + g_db_index)->x0 = 0x67;
            (h->hud[player].spr[0] + g_db_index)->y0 = 0xA8;
            (h->hud[player].spr[1] + g_db_index)->x0 = 0x9D;
            (h->hud[player].spr[1] + g_db_index)->y0 = 0xA8;
            (h->hud[player].spr[2] + g_db_index)->x0 = 0xAF;
            (h->hud[player].spr[2] + g_db_index)->y0 = 0xA8;
            (h->hud[player].spr[0] + g_db_index)->u0 = 0;
            (h->hud[player].spr[0] + g_db_index)->v0 = 0x84;
            (h->hud[player].spr[0] + g_db_index)->w = 0x30;
            (h->hud[player].spr[0] + g_db_index)->h = 0xC;
            (h->hud[player].spr[1] + g_db_index)->u0 = g_hud_digit_uv[2][0];
            (h->hud[player].spr[1] + g_db_index)->v0 = g_hud_digit_uv[2][1];
            (h->hud[player].spr[1] + g_db_index)->w = 0xA;
            (h->hud[player].spr[1] + g_db_index)->h = 0xC;
            (h->hud[player].spr[2] + g_db_index)->u0 = 0xC0;
            (h->hud[player].spr[2] + g_db_index)->v0 = 0x90;
            (h->hud[player].spr[2] + g_db_index)->w = 0x2F;
            (h->hud[player].spr[2] + g_db_index)->h = 0xC;
            break;
        }
        if (g_coin.credits[pool] < 2) {
            g_hud_sprite_count = 7;
            (h->hud[player].spr[7] + g_db_index)->x0 = 0x5C;
            (h->hud[player].spr[7] + g_db_index)->y0 = 0xD6;
            (h->hud[player].spr[8] + g_db_index)->x0 = 0xA5;
            (h->hud[player].spr[8] + g_db_index)->y0 = 0xD6;
            (h->hud[player].spr[9] + g_db_index)->x0 = 0xB4;
            (h->hud[player].spr[9] + g_db_index)->y0 = 0xD6;
            (h->hud[player].spr[10] + g_db_index)->x0 = 0xC0;
            (h->hud[player].spr[10] + g_db_index)->y0 = 0xD6;
            (h->hud[player].spr[11] + g_db_index)->x0 = 0xCC;
            (h->hud[player].spr[11] + g_db_index)->y0 = 0xD6;
            (h->hud[player].spr[12] + g_db_index)->x0 = 0xD8;
            (h->hud[player].spr[12] + g_db_index)->y0 = 0xD6;
            (h->hud[player].spr[13] + g_db_index)->x0 = 0xE4;
            (h->hud[player].spr[13] + g_db_index)->y0 = 0xD6;
            (h->hud[player].spr[7] + g_db_index)->u0 = 0xC0;
            (h->hud[player].spr[7] + g_db_index)->v0 = 0x84;
            (h->hud[player].spr[7] + g_db_index)->w = 0x38;
            (h->hud[player].spr[7] + g_db_index)->h = 0xC;
            (h->hud[player].spr[8] + g_db_index)->u0 = g_hud_digit_uv[g_coin.credits[pool]][0];
            (h->hud[player].spr[8] + g_db_index)->v0 = g_hud_digit_uv[g_coin.credits[pool]][1];
            (h->hud[player].spr[8] + g_db_index)->w = 0xA;
            (h->hud[player].spr[8] + g_db_index)->h = 0xC;
            (h->hud[player].spr[9] + g_db_index)->u0 = g_hud_digit_uv[11][0];
            (h->hud[player].spr[9] + g_db_index)->v0 = g_hud_digit_uv[11][1];
            (h->hud[player].spr[9] + g_db_index)->w = 0xA;
            (h->hud[player].spr[9] + g_db_index)->h = 0xC;
            (h->hud[player].spr[10] + g_db_index)->u0 = g_hud_digit_uv[g_coin.coins[pool] & 1][0];
            (h->hud[player].spr[10] + g_db_index)->v0 = g_hud_digit_uv[g_coin.coins[pool] & 1][1];
            (h->hud[player].spr[10] + g_db_index)->w = 0xA;
            (h->hud[player].spr[10] + g_db_index)->h = 0xC;
            (h->hud[player].spr[11] + g_db_index)->u0 = g_hud_digit_uv[10][0];
            (h->hud[player].spr[11] + g_db_index)->v0 = g_hud_digit_uv[10][1];
            (h->hud[player].spr[11] + g_db_index)->w = 0xA;
            (h->hud[player].spr[11] + g_db_index)->h = 0xC;
            (h->hud[player].spr[12] + g_db_index)->u0 = g_hud_digit_uv[2][0];
            (h->hud[player].spr[12] + g_db_index)->v0 = g_hud_digit_uv[2][1];
            (h->hud[player].spr[12] + g_db_index)->w = 0xA;
            (h->hud[player].spr[12] + g_db_index)->h = 0xC;
            (h->hud[player].spr[13] + g_db_index)->u0 = g_hud_digit_uv[12][0];
            (h->hud[player].spr[13] + g_db_index)->v0 = g_hud_digit_uv[12][1];
            (h->hud[player].spr[13] + g_db_index)->w = 0xA;
            (h->hud[player].spr[13] + g_db_index)->h = 0xC;
        } else if (g_coin.credits[pool] == 9) {
            g_hud_sprite_count = 2;
            (h->hud[player].spr[7] + g_db_index)->x0 = 0x5C;
            (h->hud[player].spr[7] + g_db_index)->y0 = 0xD6;
            (h->hud[player].spr[8] + g_db_index)->x0 = 0xA5;
            (h->hud[player].spr[8] + g_db_index)->y0 = 0xD6;
            (h->hud[player].spr[7] + g_db_index)->u0 = 0x64;
            (h->hud[player].spr[7] + g_db_index)->v0 = 0x84;
            (h->hud[player].spr[7] + g_db_index)->w = 0x41;
            (h->hud[player].spr[7] + g_db_index)->h = 0xC;
            (h->hud[player].spr[8] + g_db_index)->u0 = g_hud_digit_uv[g_coin.credits[pool]][0];
            (h->hud[player].spr[8] + g_db_index)->v0 = g_hud_digit_uv[g_coin.credits[pool]][1];
            (h->hud[player].spr[8] + g_db_index)->w = 0xA;
            (h->hud[player].spr[8] + g_db_index)->h = 0xC;
        } else {
            g_hud_sprite_count = 7;
            (h->hud[player].spr[7] + g_db_index)->x0 = 0x5C;
            (h->hud[player].spr[7] + g_db_index)->y0 = 0xD6;
            (h->hud[player].spr[8] + g_db_index)->x0 = 0xA5;
            (h->hud[player].spr[8] + g_db_index)->y0 = 0xD6;
            (h->hud[player].spr[9] + g_db_index)->x0 = 0xB4;
            (h->hud[player].spr[9] + g_db_index)->y0 = 0xD6;
            (h->hud[player].spr[10] + g_db_index)->x0 = 0xC0;
            (h->hud[player].spr[10] + g_db_index)->y0 = 0xD6;
            (h->hud[player].spr[11] + g_db_index)->x0 = 0xCC;
            (h->hud[player].spr[11] + g_db_index)->y0 = 0xD6;
            (h->hud[player].spr[12] + g_db_index)->x0 = 0xD8;
            (h->hud[player].spr[12] + g_db_index)->y0 = 0xD6;
            (h->hud[player].spr[13] + g_db_index)->x0 = 0xE4;
            (h->hud[player].spr[13] + g_db_index)->y0 = 0xD6;
            (h->hud[player].spr[7] + g_db_index)->u0 = 0x64;
            (h->hud[player].spr[7] + g_db_index)->v0 = 0x84;
            (h->hud[player].spr[7] + g_db_index)->w = 0x41;
            (h->hud[player].spr[7] + g_db_index)->h = 0xC;
            (h->hud[player].spr[8] + g_db_index)->u0 = g_hud_digit_uv[g_coin.credits[pool]][0];
            (h->hud[player].spr[8] + g_db_index)->v0 = g_hud_digit_uv[g_coin.credits[pool]][1];
            (h->hud[player].spr[8] + g_db_index)->w = 0xA;
            (h->hud[player].spr[8] + g_db_index)->h = 0xC;
            (h->hud[player].spr[9] + g_db_index)->u0 = g_hud_digit_uv[11][0];
            (h->hud[player].spr[9] + g_db_index)->v0 = g_hud_digit_uv[11][1];
            (h->hud[player].spr[9] + g_db_index)->w = 0xA;
            (h->hud[player].spr[9] + g_db_index)->h = 0xC;
            (h->hud[player].spr[10] + g_db_index)->u0 = g_hud_digit_uv[g_coin.coins[pool] & 1][0];
            (h->hud[player].spr[10] + g_db_index)->v0 = g_hud_digit_uv[g_coin.coins[pool] & 1][1];
            (h->hud[player].spr[10] + g_db_index)->w = 0xA;
            (h->hud[player].spr[10] + g_db_index)->h = 0xC;
            (h->hud[player].spr[11] + g_db_index)->u0 = g_hud_digit_uv[10][0];
            (h->hud[player].spr[11] + g_db_index)->v0 = g_hud_digit_uv[10][1];
            (h->hud[player].spr[11] + g_db_index)->w = 0xA;
            (h->hud[player].spr[11] + g_db_index)->h = 0xC;
            (h->hud[player].spr[12] + g_db_index)->u0 = g_hud_digit_uv[2][0];
            (h->hud[player].spr[12] + g_db_index)->v0 = g_hud_digit_uv[2][1];
            (h->hud[player].spr[12] + g_db_index)->w = 0xA;
            (h->hud[player].spr[12] + g_db_index)->h = 0xC;
            (h->hud[player].spr[13] + g_db_index)->u0 = g_hud_digit_uv[12][0];
            (h->hud[player].spr[13] + g_db_index)->v0 = g_hud_digit_uv[12][1];
            (h->hud[player].spr[13] + g_db_index)->w = 0xA;
            (h->hud[player].spr[13] + g_db_index)->h = 0xC;
        }
        switch ((g_system_settings >> 8) & 3) {
        case 0:
        case 2:
            if (player == 0) {
                for (i = 0; i < g_hud_sprite_count; i++) {
                    Ot_AddPrim(g_db->ot, &h->hud[pool].spr[i + 7][g_db_index]);
                }
            }
            break;
        case 1:
            for (i = 0; i < g_hud_sprite_count; i++) {
                if (pool != 0) {
                    h->hud[pool].spr[i + 7][g_db_index].x0 += 0x50;
                } else {
                    h->hud[pool].spr[i + 7][g_db_index].x0 -= 0x54;
                }
                Ot_AddPrim(g_db->ot, &h->hud[pool].spr[i + 7][g_db_index]);
            }
            break;
        }
        if (g_coin.credits[pool] != 0) {
            g_hud_sprite_count = 0;
            break;
        }
        n = 2 - n;
        if (n == 0) {
            g_hud_sprite_count = 3;
            if (((g_system_settings >> 8) & 3) == 1) {
                (h->hud[player].spr[0] + g_db_index)->x0 = 0x88;
                (h->hud[player].spr[0] + g_db_index)->y0 = 0x99;
                (h->hud[player].spr[1] + g_db_index)->x0 = 0x9B;
                (h->hud[player].spr[1] + g_db_index)->y0 = 0xA8;
                (h->hud[player].spr[2] + g_db_index)->x0 = 0x89;
                (h->hud[player].spr[2] + g_db_index)->y0 = 0xB7;
            } else {
                (h->hud[player].spr[0] + g_db_index)->x0 = 0x67;
                (h->hud[player].spr[0] + g_db_index)->y0 = 0xA8;
                (h->hud[player].spr[1] + g_db_index)->x0 = 0x9D;
                (h->hud[player].spr[1] + g_db_index)->y0 = 0xA8;
                (h->hud[player].spr[2] + g_db_index)->x0 = 0xAF;
                (h->hud[player].spr[2] + g_db_index)->y0 = 0xA8;
            }
            (h->hud[player].spr[0] + g_db_index)->u0 = 0;
            (h->hud[player].spr[0] + g_db_index)->v0 = 0x84;
            (h->hud[player].spr[0] + g_db_index)->w = 0x30;
            (h->hud[player].spr[0] + g_db_index)->h = 0xC;
            (h->hud[player].spr[1] + g_db_index)->u0 = g_hud_digit_uv[2][0];
            (h->hud[player].spr[1] + g_db_index)->v0 = g_hud_digit_uv[2][1];
            (h->hud[player].spr[1] + g_db_index)->w = 0xA;
            (h->hud[player].spr[1] + g_db_index)->h = 0xC;
            (h->hud[player].spr[2] + g_db_index)->u0 = 0xC0;
            (h->hud[player].spr[2] + g_db_index)->v0 = 0x90;
            (h->hud[player].spr[2] + g_db_index)->w = 0x2F;
            (h->hud[player].spr[2] + g_db_index)->h = 0xC;
        }
        if (n == 1) {
            g_hud_sprite_count = 4;
            if (((g_system_settings >> 8) & 3) == 1) {
                (h->hud[player].spr[0] + g_db_index)->x0 = 0x88;
                (h->hud[player].spr[0] + g_db_index)->y0 = 0x99;
                (h->hud[player].spr[1] + g_db_index)->x0 = 0x9B;
                (h->hud[player].spr[1] + g_db_index)->y0 = 0xA8;
                (h->hud[player].spr[2] + g_db_index)->x0 = 0x74;
                (h->hud[player].spr[2] + g_db_index)->y0 = 0xB7;
                (h->hud[player].spr[3] + g_db_index)->x0 = 0xA7;
                (h->hud[player].spr[3] + g_db_index)->y0 = 0xB7;
            } else {
                (h->hud[player].spr[0] + g_db_index)->x0 = 0x50;
                (h->hud[player].spr[0] + g_db_index)->y0 = 0xA8;
                (h->hud[player].spr[1] + g_db_index)->x0 = 0x8A;
                (h->hud[player].spr[1] + g_db_index)->y0 = 0xA8;
                (h->hud[player].spr[2] + g_db_index)->x0 = 0x9E;
                (h->hud[player].spr[2] + g_db_index)->y0 = 0xA8;
                (h->hud[player].spr[3] + g_db_index)->x0 = 0xCF;
                (h->hud[player].spr[3] + g_db_index)->y0 = 0xA8;
            }
            (h->hud[player].spr[0] + g_db_index)->u0 = 0;
            (h->hud[player].spr[0] + g_db_index)->v0 = 0x84;
            (h->hud[player].spr[0] + g_db_index)->w = 0x30;
            (h->hud[player].spr[0] + g_db_index)->h = 0xC;
            (h->hud[player].spr[1] + g_db_index)->u0 = g_hud_digit_uv[1][0];
            (h->hud[player].spr[1] + g_db_index)->v0 = g_hud_digit_uv[1][1];
            (h->hud[player].spr[1] + g_db_index)->w = 0xA;
            (h->hud[player].spr[1] + g_db_index)->h = 0xC;
            (h->hud[player].spr[2] + g_db_index)->u0 = 0x64;
            (h->hud[player].spr[2] + g_db_index)->v0 = 0x90;
            (h->hud[player].spr[2] + g_db_index)->w = 0x29;
            (h->hud[player].spr[2] + g_db_index)->h = 0xC;
            (h->hud[player].spr[3] + g_db_index)->u0 = 0xC0;
            (h->hud[player].spr[3] + g_db_index)->v0 = 0x9C;
            (h->hud[player].spr[3] + g_db_index)->w = 0x26;
            (h->hud[player].spr[3] + g_db_index)->h = 0xC;
        } else {
            g_hud_sprite_count = 4;
            if (((g_system_settings >> 8) & 3) == 1) {
                (h->hud[player].spr[0] + g_db_index)->x0 = 0x88;
                (h->hud[player].spr[0] + g_db_index)->y0 = 0x99;
                (h->hud[player].spr[1] + g_db_index)->x0 = 0x9B;
                (h->hud[player].spr[1] + g_db_index)->y0 = 0xA8;
                (h->hud[player].spr[2] + g_db_index)->x0 = 0x70;
                (h->hud[player].spr[2] + g_db_index)->y0 = 0xB7;
                (h->hud[player].spr[3] + g_db_index)->x0 = 0xA3;
                (h->hud[player].spr[3] + g_db_index)->y0 = 0xB7;
            } else {
                (h->hud[player].spr[0] + g_db_index)->x0 = 0x50;
                (h->hud[player].spr[0] + g_db_index)->y0 = 0xA8;
                (h->hud[player].spr[1] + g_db_index)->x0 = 0x8A;
                (h->hud[player].spr[1] + g_db_index)->y0 = 0xA8;
                (h->hud[player].spr[2] + g_db_index)->x0 = 0x9E;
                (h->hud[player].spr[2] + g_db_index)->y0 = 0xA8;
                (h->hud[player].spr[3] + g_db_index)->x0 = 0xCF;
                (h->hud[player].spr[3] + g_db_index)->y0 = 0xA8;
            }
            (h->hud[player].spr[0] + g_db_index)->u0 = 0;
            (h->hud[player].spr[0] + g_db_index)->v0 = 0x84;
            (h->hud[player].spr[0] + g_db_index)->w = 0x30;
            (h->hud[player].spr[0] + g_db_index)->h = 0xC;
            (h->hud[player].spr[1] + g_db_index)->u0 = g_hud_digit_uv[n][0];
            (h->hud[player].spr[1] + g_db_index)->v0 = g_hud_digit_uv[n][1];
            (h->hud[player].spr[1] + g_db_index)->w = 0xA;
            (h->hud[player].spr[1] + g_db_index)->h = 0xC;
            (h->hud[player].spr[2] + g_db_index)->u0 = 0x64;
            (h->hud[player].spr[2] + g_db_index)->v0 = 0x90;
            (h->hud[player].spr[2] + g_db_index)->w = 0x29;
            (h->hud[player].spr[2] + g_db_index)->h = 0xC;
            (h->hud[player].spr[3] + g_db_index)->u0 = 0xC0;
            (h->hud[player].spr[3] + g_db_index)->v0 = 0x90;
            (h->hud[player].spr[3] + g_db_index)->w = 0x2F;
            (h->hud[player].spr[3] + g_db_index)->h = 0xC;
        }
        break;
    }
}

void Hud_DrawCredits(s32 pool, s32 split, s32 player) {
    HudPrims *h = &g_hud;
    s32 n;
    s32 i;

    switch (g_sys.region) {
    case 4:
        Hud_DrawCreditsHispanic(pool, split, player);
        return;
    case 5:
        Hud_DrawCreditsBrazil(pool, split, player);
        return;
    }

    switch (g_system_settings & 0x1F) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
        if (g_coin.credits[pool] == 0 && g_coin.coins[pool] == 0) {
            g_hud_sprite_count = 1;
            if (split != 0) {
                if (player != 0) {
                    (h->hud[player].spr[0] + g_db_index)->x0 = 0xD9;
                    (h->hud[player].spr[0] + g_db_index)->y0 = 0x72;
                } else {
                    (h->hud[player].spr[0] + g_db_index)->x0 = 0xD;
                    (h->hud[player].spr[0] + g_db_index)->y0 = 0x72;
                }
            } else {
                (h->hud[player].spr[0] + g_db_index)->x0 = 0x75;
                (h->hud[player].spr[0] + g_db_index)->y0 = 0xA8;
            }
            (h->hud[player].spr[0] + g_db_index)->u0 = 0;
            (h->hud[player].spr[0] + g_db_index)->v0 = 0x84;
            (h->hud[player].spr[0] + g_db_index)->w = 0x57;
            (h->hud[player].spr[0] + g_db_index)->h = 0xC;
            break;
        }
        if (g_coin.credits[pool] == 1) {
            g_hud_sprite_count = 2;
            if (split != 0) {
                if (player != 0) {
                    (h->hud[player].spr[0] + g_db_index)->x0 = 0x74;
                    (h->hud[player].spr[0] + g_db_index)->y0 = 0xD6;
                    (h->hud[player].spr[1] + g_db_index)->x0 = 0xC3;
                    (h->hud[player].spr[1] + g_db_index)->y0 = 0xD6;
                } else {
                    (h->hud[player].spr[0] + g_db_index)->x0 = 0x74;
                    (h->hud[player].spr[0] + g_db_index)->y0 = 0xD6;
                    (h->hud[player].spr[1] + g_db_index)->x0 = 0xC3;
                    (h->hud[player].spr[1] + g_db_index)->y0 = 0xD6;
                }
            } else {
                (h->hud[player].spr[0] + g_db_index)->x0 = 0x74;
                (h->hud[player].spr[0] + g_db_index)->y0 = 0xD6;
                (h->hud[player].spr[1] + g_db_index)->x0 = 0xC3;
                (h->hud[player].spr[1] + g_db_index)->y0 = 0xD6;
            }
            (h->hud[player].spr[0] + g_db_index)->u0 = 0xC0;
            (h->hud[player].spr[0] + g_db_index)->v0 = 0x84;
            (h->hud[player].spr[0] + g_db_index)->w = 0x38;
            (h->hud[player].spr[0] + g_db_index)->h = 0xC;
            (h->hud[player].spr[1] + g_db_index)->u0 = g_hud_digit_uv[g_coin.credits[pool]][0];
            (h->hud[player].spr[1] + g_db_index)->v0 = g_hud_digit_uv[g_coin.credits[pool]][1];
            (h->hud[player].spr[1] + g_db_index)->w = 0xA;
            (h->hud[player].spr[1] + g_db_index)->h = 0xC;
        } else {
            g_hud_sprite_count = 2;
            if (split != 0) {
                if (player != 0) {
                    (h->hud[player].spr[0] + g_db_index)->x0 = 0x74;
                    (h->hud[player].spr[0] + g_db_index)->y0 = 0xD6;
                    (h->hud[player].spr[1] + g_db_index)->x0 = 0xC3;
                    (h->hud[player].spr[1] + g_db_index)->y0 = 0xD6;
                } else {
                    (h->hud[player].spr[0] + g_db_index)->x0 = 0x74;
                    (h->hud[player].spr[0] + g_db_index)->y0 = 0xD6;
                    (h->hud[player].spr[1] + g_db_index)->x0 = 0xC3;
                    (h->hud[player].spr[1] + g_db_index)->y0 = 0xD6;
                }
            } else {
                (h->hud[player].spr[0] + g_db_index)->x0 = 0x74;
                (h->hud[player].spr[0] + g_db_index)->y0 = 0xD6;
                (h->hud[player].spr[1] + g_db_index)->x0 = 0xC3;
                (h->hud[player].spr[1] + g_db_index)->y0 = 0xD6;
            }
            (h->hud[player].spr[0] + g_db_index)->u0 = 0x64;
            (h->hud[player].spr[0] + g_db_index)->v0 = 0x84;
            (h->hud[player].spr[0] + g_db_index)->w = 0x41;
            (h->hud[player].spr[0] + g_db_index)->h = 0xC;
            (h->hud[player].spr[1] + g_db_index)->u0 = g_hud_digit_uv[g_coin.credits[pool]][0];
            (h->hud[player].spr[1] + g_db_index)->v0 = g_hud_digit_uv[g_coin.credits[pool]][1];
            (h->hud[player].spr[1] + g_db_index)->w = 0xA;
            (h->hud[player].spr[1] + g_db_index)->h = 0xC;
        }
        break;
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
    case 16:
        if (split != 0) {
                n = g_coin.coins[pool] % ((g_system_settings & 0x1F) - 7);
            if (g_coin.coins[pool] == 0) {
                g_hud_sprite_count = 3;
                if (player != 0) {
                    (h->hud[player].spr[0] + g_db_index)->x0 = 0xEC;
                    (h->hud[player].spr[0] + g_db_index)->y0 = 0x63;
                    (h->hud[player].spr[1] + g_db_index)->x0 = 0xFF;
                    (h->hud[player].spr[1] + g_db_index)->y0 = 0x72;
                    (h->hud[player].spr[2] + g_db_index)->x0 = 0xED;
                    (h->hud[player].spr[2] + g_db_index)->y0 = 0x82;
                } else {
                    (h->hud[player].spr[0] + g_db_index)->x0 = 0x20;
                    (h->hud[player].spr[0] + g_db_index)->y0 = 0x63;
                    (h->hud[player].spr[1] + g_db_index)->x0 = 0x33;
                    (h->hud[player].spr[1] + g_db_index)->y0 = 0x72;
                    (h->hud[player].spr[2] + g_db_index)->x0 = 0x21;
                    (h->hud[player].spr[2] + g_db_index)->y0 = 0x82;
                }
                (h->hud[player].spr[0] + g_db_index)->u0 = 0;
                (h->hud[player].spr[0] + g_db_index)->v0 = 0x84;
                (h->hud[player].spr[0] + g_db_index)->w = 0x30;
                (h->hud[player].spr[0] + g_db_index)->h = 0xC;
                (h->hud[player].spr[1] + g_db_index)->u0 = g_hud_digit_uv[(g_system_settings & 0x1F) - 7][0];
                (h->hud[player].spr[1] + g_db_index)->v0 = g_hud_digit_uv[(g_system_settings & 0x1F) - 7][1];
                (h->hud[player].spr[1] + g_db_index)->w = 0xA;
                (h->hud[player].spr[1] + g_db_index)->h = 0xC;
                (h->hud[player].spr[2] + g_db_index)->u0 = 0xC0;
                (h->hud[player].spr[2] + g_db_index)->v0 = 0x90;
                (h->hud[player].spr[2] + g_db_index)->w = 0x2E;
                (h->hud[player].spr[2] + g_db_index)->h = 0xC;
                break;
            }
            n = ((g_system_settings & 0x1F) - 7) - n;
            if (n == 0) {
                g_hud_sprite_count = 3;
                if (player != 0) {
                    (h->hud[player].spr[0] + g_db_index)->x0 = 0xEC;
                    (h->hud[player].spr[0] + g_db_index)->y0 = 0x63;
                    (h->hud[player].spr[1] + g_db_index)->x0 = 0xFF;
                    (h->hud[player].spr[1] + g_db_index)->y0 = 0x72;
                    (h->hud[player].spr[2] + g_db_index)->x0 = 0xED;
                    (h->hud[player].spr[2] + g_db_index)->y0 = 0x82;
                } else {
                    (h->hud[player].spr[0] + g_db_index)->x0 = 0x20;
                    (h->hud[player].spr[0] + g_db_index)->y0 = 0x63;
                    (h->hud[player].spr[1] + g_db_index)->x0 = 0x33;
                    (h->hud[player].spr[1] + g_db_index)->y0 = 0x72;
                    (h->hud[player].spr[2] + g_db_index)->x0 = 0x21;
                    (h->hud[player].spr[2] + g_db_index)->y0 = 0x82;
                }
                (h->hud[player].spr[0] + g_db_index)->u0 = 0;
                (h->hud[player].spr[0] + g_db_index)->v0 = 0x84;
                (h->hud[player].spr[0] + g_db_index)->w = 0x30;
                (h->hud[player].spr[0] + g_db_index)->h = 0xC;
                (h->hud[player].spr[1] + g_db_index)->u0 = g_hud_digit_uv[(g_system_settings & 0x1F) - 7][0];
                (h->hud[player].spr[1] + g_db_index)->v0 = g_hud_digit_uv[(g_system_settings & 0x1F) - 7][1];
                (h->hud[player].spr[1] + g_db_index)->w = 0xA;
                (h->hud[player].spr[1] + g_db_index)->h = 0xC;
                (h->hud[player].spr[2] + g_db_index)->u0 = 0xC0;
                (h->hud[player].spr[2] + g_db_index)->v0 = 0x90;
                (h->hud[player].spr[2] + g_db_index)->w = 0x2E;
                (h->hud[player].spr[2] + g_db_index)->h = 0xC;
            } else if (n == 1) {
                g_hud_sprite_count = 4;
                if (player != 0) {
                    (h->hud[player].spr[0] + g_db_index)->x0 = 0xEC;
                    (h->hud[player].spr[0] + g_db_index)->y0 = 0x63;
                    (h->hud[player].spr[1] + g_db_index)->x0 = 0xFF;
                    (h->hud[player].spr[1] + g_db_index)->y0 = 0x72;
                    (h->hud[player].spr[2] + g_db_index)->x0 = 0xD8;
                    (h->hud[player].spr[2] + g_db_index)->y0 = 0x82;
                    (h->hud[player].spr[3] + g_db_index)->x0 = 0x10B;
                    (h->hud[player].spr[3] + g_db_index)->y0 = 0x82;
                } else {
                    (h->hud[player].spr[0] + g_db_index)->x0 = 0x20;
                    (h->hud[player].spr[0] + g_db_index)->y0 = 0x63;
                    (h->hud[player].spr[1] + g_db_index)->x0 = 0x33;
                    (h->hud[player].spr[1] + g_db_index)->y0 = 0x72;
                    (h->hud[player].spr[2] + g_db_index)->x0 = 0xC;
                    (h->hud[player].spr[2] + g_db_index)->y0 = 0x82;
                    (h->hud[player].spr[3] + g_db_index)->x0 = 0x3F;
                    (h->hud[player].spr[3] + g_db_index)->y0 = 0x82;
                }
                (h->hud[player].spr[0] + g_db_index)->u0 = 0;
                (h->hud[player].spr[0] + g_db_index)->v0 = 0x84;
                (h->hud[player].spr[0] + g_db_index)->w = 0x30;
                (h->hud[player].spr[0] + g_db_index)->h = 0xC;
                (h->hud[player].spr[1] + g_db_index)->u0 = g_hud_digit_uv[1][0];
                (h->hud[player].spr[1] + g_db_index)->v0 = g_hud_digit_uv[1][1];
                (h->hud[player].spr[1] + g_db_index)->w = 0xA;
                (h->hud[player].spr[1] + g_db_index)->h = 0xC;
                (h->hud[player].spr[2] + g_db_index)->u0 = 0x64;
                (h->hud[player].spr[2] + g_db_index)->v0 = 0x90;
                (h->hud[player].spr[2] + g_db_index)->w = 0x29;
                (h->hud[player].spr[2] + g_db_index)->h = 0xC;
                (h->hud[player].spr[3] + g_db_index)->u0 = 0xC0;
                (h->hud[player].spr[3] + g_db_index)->v0 = 0x9C;
                (h->hud[player].spr[3] + g_db_index)->w = 0x26;
                (h->hud[player].spr[3] + g_db_index)->h = 0xC;
            } else {
                g_hud_sprite_count = 4;
                if (player != 0) {
                    (h->hud[player].spr[0] + g_db_index)->x0 = 0xEC;
                    (h->hud[player].spr[0] + g_db_index)->y0 = 0x63;
                    (h->hud[player].spr[1] + g_db_index)->x0 = 0xFF;
                    (h->hud[player].spr[1] + g_db_index)->y0 = 0x72;
                    (h->hud[player].spr[2] + g_db_index)->x0 = 0xD6;
                    (h->hud[player].spr[2] + g_db_index)->y0 = 0x82;
                    (h->hud[player].spr[3] + g_db_index)->x0 = 0x109;
                    (h->hud[player].spr[3] + g_db_index)->y0 = 0x82;
                } else {
                    (h->hud[player].spr[0] + g_db_index)->x0 = 0x20;
                    (h->hud[player].spr[0] + g_db_index)->y0 = 0x63;
                    (h->hud[player].spr[1] + g_db_index)->x0 = 0x33;
                    (h->hud[player].spr[1] + g_db_index)->y0 = 0x72;
                    (h->hud[player].spr[2] + g_db_index)->x0 = 8;
                    (h->hud[player].spr[2] + g_db_index)->y0 = 0x82;
                    (h->hud[player].spr[3] + g_db_index)->x0 = 0x3B;
                    (h->hud[player].spr[3] + g_db_index)->y0 = 0x82;
                }
                (h->hud[player].spr[0] + g_db_index)->u0 = 0;
                (h->hud[player].spr[0] + g_db_index)->v0 = 0x84;
                (h->hud[player].spr[0] + g_db_index)->w = 0x30;
                (h->hud[player].spr[0] + g_db_index)->h = 0xC;
                (h->hud[player].spr[1] + g_db_index)->u0 = g_hud_digit_uv[n][0];
                (h->hud[player].spr[1] + g_db_index)->v0 = g_hud_digit_uv[n][1];
                (h->hud[player].spr[1] + g_db_index)->w = 0xA;
                (h->hud[player].spr[1] + g_db_index)->h = 0xC;
                (h->hud[player].spr[2] + g_db_index)->u0 = 0x64;
                (h->hud[player].spr[2] + g_db_index)->v0 = 0x90;
                (h->hud[player].spr[2] + g_db_index)->w = 0x29;
                (h->hud[player].spr[2] + g_db_index)->h = 0xC;
                (h->hud[player].spr[3] + g_db_index)->u0 = 0xC0;
                (h->hud[player].spr[3] + g_db_index)->v0 = 0x90;
                (h->hud[player].spr[3] + g_db_index)->w = 0x2F;
                (h->hud[player].spr[3] + g_db_index)->h = 0xC;
            }
            break;
        }
        n = g_coin.coins[pool] % ((g_system_settings & 0x1F) - 7);
        if (g_coin.credits[pool] == 0 && g_coin.coins[pool] == 0) {
            g_hud_sprite_count = 3;
            (h->hud[player].spr[0] + g_db_index)->x0 = 0x67;
            (h->hud[player].spr[0] + g_db_index)->y0 = 0xA8;
            (h->hud[player].spr[1] + g_db_index)->x0 = 0x9D;
            (h->hud[player].spr[1] + g_db_index)->y0 = 0xA8;
            (h->hud[player].spr[2] + g_db_index)->x0 = 0xAF;
            (h->hud[player].spr[2] + g_db_index)->y0 = 0xA8;
            (h->hud[player].spr[0] + g_db_index)->u0 = 0;
            (h->hud[player].spr[0] + g_db_index)->v0 = 0x84;
            (h->hud[player].spr[0] + g_db_index)->w = 0x30;
            (h->hud[player].spr[0] + g_db_index)->h = 0xC;
            (h->hud[player].spr[1] + g_db_index)->u0 = g_hud_digit_uv[(g_system_settings & 0x1F) - 7][0];
            (h->hud[player].spr[1] + g_db_index)->v0 = g_hud_digit_uv[(g_system_settings & 0x1F) - 7][1];
            (h->hud[player].spr[1] + g_db_index)->w = 0xA;
            (h->hud[player].spr[1] + g_db_index)->h = 0xC;
            (h->hud[player].spr[2] + g_db_index)->u0 = 0xC0;
            (h->hud[player].spr[2] + g_db_index)->v0 = 0x90;
            (h->hud[player].spr[2] + g_db_index)->w = 0x2E;
            (h->hud[player].spr[2] + g_db_index)->h = 0xC;
            break;
        }
        if (g_coin.credits[pool] < 2) {
            g_hud_sprite_count = 7;
            (h->hud[player].spr[7] + g_db_index)->x0 = 0x5C;
            (h->hud[player].spr[7] + g_db_index)->y0 = 0xD6;
            (h->hud[player].spr[8] + g_db_index)->x0 = 0xA5;
            (h->hud[player].spr[8] + g_db_index)->y0 = 0xD6;
            (h->hud[player].spr[9] + g_db_index)->x0 = 0xB4;
            (h->hud[player].spr[9] + g_db_index)->y0 = 0xD6;
            (h->hud[player].spr[10] + g_db_index)->x0 = 0xC0;
            (h->hud[player].spr[10] + g_db_index)->y0 = 0xD6;
            (h->hud[player].spr[11] + g_db_index)->x0 = 0xCC;
            (h->hud[player].spr[11] + g_db_index)->y0 = 0xD6;
            (h->hud[player].spr[12] + g_db_index)->x0 = 0xD8;
            (h->hud[player].spr[12] + g_db_index)->y0 = 0xD6;
            (h->hud[player].spr[13] + g_db_index)->x0 = 0xE4;
            (h->hud[player].spr[13] + g_db_index)->y0 = 0xD6;
            (h->hud[player].spr[7] + g_db_index)->u0 = 0xC0;
            (h->hud[player].spr[7] + g_db_index)->v0 = 0x84;
            (h->hud[player].spr[7] + g_db_index)->w = 0x38;
            (h->hud[player].spr[7] + g_db_index)->h = 0xC;
            (h->hud[player].spr[8] + g_db_index)->u0 = g_hud_digit_uv[g_coin.credits[pool]][0];
            (h->hud[player].spr[8] + g_db_index)->v0 = g_hud_digit_uv[g_coin.credits[pool]][1];
            (h->hud[player].spr[8] + g_db_index)->w = 0xA;
            (h->hud[player].spr[8] + g_db_index)->h = 0xC;
            (h->hud[player].spr[9] + g_db_index)->u0 = g_hud_digit_uv[11][0];
            (h->hud[player].spr[9] + g_db_index)->v0 = g_hud_digit_uv[11][1];
            (h->hud[player].spr[9] + g_db_index)->w = 0xA;
            (h->hud[player].spr[9] + g_db_index)->h = 0xC;
            (h->hud[player].spr[10] + g_db_index)->u0 = g_hud_digit_uv[g_coin.coins[pool] % ((g_system_settings & 0x1F) - 7)][0];
            (h->hud[player].spr[10] + g_db_index)->v0 = g_hud_digit_uv[g_coin.coins[pool] % ((g_system_settings & 0x1F) - 7)][1];
            (h->hud[player].spr[10] + g_db_index)->w = 0xA;
            (h->hud[player].spr[10] + g_db_index)->h = 0xC;
            (h->hud[player].spr[11] + g_db_index)->u0 = g_hud_digit_uv[10][0];
            (h->hud[player].spr[11] + g_db_index)->v0 = g_hud_digit_uv[10][1];
            (h->hud[player].spr[11] + g_db_index)->w = 0xA;
            (h->hud[player].spr[11] + g_db_index)->h = 0xC;
            (h->hud[player].spr[12] + g_db_index)->u0 = g_hud_digit_uv[(g_system_settings & 0x1F) - 7][0];
            (h->hud[player].spr[12] + g_db_index)->v0 = g_hud_digit_uv[(g_system_settings & 0x1F) - 7][1];
            (h->hud[player].spr[12] + g_db_index)->w = 0xA;
            (h->hud[player].spr[12] + g_db_index)->h = 0xC;
            (h->hud[player].spr[13] + g_db_index)->u0 = g_hud_digit_uv[12][0];
            (h->hud[player].spr[13] + g_db_index)->v0 = g_hud_digit_uv[12][1];
            (h->hud[player].spr[13] + g_db_index)->w = 0xA;
            (h->hud[player].spr[13] + g_db_index)->h = 0xC;
        } else if (g_coin.credits[pool] == 9) {
            g_hud_sprite_count = 2;
            (h->hud[player].spr[7] + g_db_index)->x0 = 0x5C;
            (h->hud[player].spr[7] + g_db_index)->y0 = 0xD6;
            (h->hud[player].spr[8] + g_db_index)->x0 = 0xA5;
            (h->hud[player].spr[8] + g_db_index)->y0 = 0xD6;
            (h->hud[player].spr[7] + g_db_index)->u0 = 0x64;
            (h->hud[player].spr[7] + g_db_index)->v0 = 0x84;
            (h->hud[player].spr[7] + g_db_index)->w = 0x41;
            (h->hud[player].spr[7] + g_db_index)->h = 0xC;
            (h->hud[player].spr[8] + g_db_index)->u0 = g_hud_digit_uv[g_coin.credits[pool]][0];
            (h->hud[player].spr[8] + g_db_index)->v0 = g_hud_digit_uv[g_coin.credits[pool]][1];
            (h->hud[player].spr[8] + g_db_index)->w = 0xA;
            (h->hud[player].spr[8] + g_db_index)->h = 0xC;
        } else {
            g_hud_sprite_count = 7;
            (h->hud[player].spr[7] + g_db_index)->x0 = 0x5C;
            (h->hud[player].spr[7] + g_db_index)->y0 = 0xD6;
            (h->hud[player].spr[8] + g_db_index)->x0 = 0xA5;
            (h->hud[player].spr[8] + g_db_index)->y0 = 0xD6;
            (h->hud[player].spr[9] + g_db_index)->x0 = 0xB4;
            (h->hud[player].spr[9] + g_db_index)->y0 = 0xD6;
            (h->hud[player].spr[10] + g_db_index)->x0 = 0xC0;
            (h->hud[player].spr[10] + g_db_index)->y0 = 0xD6;
            (h->hud[player].spr[11] + g_db_index)->x0 = 0xCC;
            (h->hud[player].spr[11] + g_db_index)->y0 = 0xD6;
            (h->hud[player].spr[12] + g_db_index)->x0 = 0xD8;
            (h->hud[player].spr[12] + g_db_index)->y0 = 0xD6;
            (h->hud[player].spr[13] + g_db_index)->x0 = 0xE4;
            (h->hud[player].spr[13] + g_db_index)->y0 = 0xD6;
            (h->hud[player].spr[7] + g_db_index)->u0 = 0x64;
            (h->hud[player].spr[7] + g_db_index)->v0 = 0x84;
            (h->hud[player].spr[7] + g_db_index)->w = 0x41;
            (h->hud[player].spr[7] + g_db_index)->h = 0xC;
            (h->hud[player].spr[8] + g_db_index)->u0 = g_hud_digit_uv[g_coin.credits[pool]][0];
            (h->hud[player].spr[8] + g_db_index)->v0 = g_hud_digit_uv[g_coin.credits[pool]][1];
            (h->hud[player].spr[8] + g_db_index)->w = 0xA;
            (h->hud[player].spr[8] + g_db_index)->h = 0xC;
            (h->hud[player].spr[9] + g_db_index)->u0 = g_hud_digit_uv[11][0];
            (h->hud[player].spr[9] + g_db_index)->v0 = g_hud_digit_uv[11][1];
            (h->hud[player].spr[9] + g_db_index)->w = 0xA;
            (h->hud[player].spr[9] + g_db_index)->h = 0xC;
            (h->hud[player].spr[10] + g_db_index)->u0 = g_hud_digit_uv[g_coin.coins[pool] % ((g_system_settings & 0x1F) - 7)][0];
            (h->hud[player].spr[10] + g_db_index)->v0 = g_hud_digit_uv[g_coin.coins[pool] % ((g_system_settings & 0x1F) - 7)][1];
            (h->hud[player].spr[10] + g_db_index)->w = 0xA;
            (h->hud[player].spr[10] + g_db_index)->h = 0xC;
            (h->hud[player].spr[11] + g_db_index)->u0 = g_hud_digit_uv[10][0];
            (h->hud[player].spr[11] + g_db_index)->v0 = g_hud_digit_uv[10][1];
            (h->hud[player].spr[11] + g_db_index)->w = 0xA;
            (h->hud[player].spr[11] + g_db_index)->h = 0xC;
            (h->hud[player].spr[12] + g_db_index)->u0 = g_hud_digit_uv[(g_system_settings & 0x1F) - 7][0];
            (h->hud[player].spr[12] + g_db_index)->v0 = g_hud_digit_uv[(g_system_settings & 0x1F) - 7][1];
            (h->hud[player].spr[12] + g_db_index)->w = 0xA;
            (h->hud[player].spr[12] + g_db_index)->h = 0xC;
            (h->hud[player].spr[13] + g_db_index)->u0 = g_hud_digit_uv[12][0];
            (h->hud[player].spr[13] + g_db_index)->v0 = g_hud_digit_uv[12][1];
            (h->hud[player].spr[13] + g_db_index)->w = 0xA;
            (h->hud[player].spr[13] + g_db_index)->h = 0xC;
        }
        switch ((g_system_settings >> 8) & 3) {
        case 0:
        case 2:
            if (player == 0) {
                for (i = 0; i < g_hud_sprite_count; i++) {
                    Ot_AddPrim(g_db->ot, &h->hud[pool].spr[i + 7][g_db_index]);
                }
            }
            break;
        case 1:
            for (i = 0; i < g_hud_sprite_count; i++) {
                if (pool != 0) {
                    h->hud[pool].spr[i + 7][g_db_index].x0 += 0x50;
                } else {
                    h->hud[pool].spr[i + 7][g_db_index].x0 -= 0x54;
                }
                Ot_AddPrim(g_db->ot, &h->hud[pool].spr[i + 7][g_db_index]);
            }
            break;
        }
        if (g_coin.credits[pool] != 0) {
            g_hud_sprite_count = 0;
            break;
        }
        n = ((g_system_settings & 0x1F) - 7) - n;
        if (n == 0) {
            g_hud_sprite_count = 3;
            if (((g_system_settings >> 8) & 3) == 1) {
                (h->hud[player].spr[0] + g_db_index)->x0 = 0x88;
                (h->hud[player].spr[0] + g_db_index)->y0 = 0xA8;
                (h->hud[player].spr[1] + g_db_index)->x0 = 0x9B;
                (h->hud[player].spr[1] + g_db_index)->y0 = 0xA8;
                (h->hud[player].spr[2] + g_db_index)->x0 = 0x89;
                (h->hud[player].spr[2] + g_db_index)->y0 = 0xA8;
            } else {
                (h->hud[player].spr[0] + g_db_index)->x0 = 0x67;
                (h->hud[player].spr[0] + g_db_index)->y0 = 0xA8;
                (h->hud[player].spr[1] + g_db_index)->x0 = 0x9D;
                (h->hud[player].spr[1] + g_db_index)->y0 = 0xA8;
                (h->hud[player].spr[2] + g_db_index)->x0 = 0xAF;
                (h->hud[player].spr[2] + g_db_index)->y0 = 0xA8;
            }
            (h->hud[player].spr[0] + g_db_index)->u0 = 0;
            (h->hud[player].spr[0] + g_db_index)->v0 = 0x84;
            (h->hud[player].spr[0] + g_db_index)->w = 0x30;
            (h->hud[player].spr[0] + g_db_index)->h = 0xC;
            (h->hud[player].spr[1] + g_db_index)->u0 = g_hud_digit_uv[(g_system_settings & 0x1F) - 7][0];
            (h->hud[player].spr[1] + g_db_index)->v0 = g_hud_digit_uv[(g_system_settings & 0x1F) - 7][1];
            (h->hud[player].spr[1] + g_db_index)->w = 0xA;
            (h->hud[player].spr[1] + g_db_index)->h = 0xC;
            (h->hud[player].spr[2] + g_db_index)->u0 = 0xC0;
            (h->hud[player].spr[2] + g_db_index)->v0 = 0x90;
            (h->hud[player].spr[2] + g_db_index)->w = 0x2E;
            (h->hud[player].spr[2] + g_db_index)->h = 0xC;
        }
        if (n == 1) {
            g_hud_sprite_count = 4;
            if (((g_system_settings >> 8) & 3) == 1) {
                (h->hud[player].spr[0] + g_db_index)->x0 = 0x88;
                (h->hud[player].spr[0] + g_db_index)->y0 = 0x99;
                (h->hud[player].spr[1] + g_db_index)->x0 = 0x9B;
                (h->hud[player].spr[1] + g_db_index)->y0 = 0xA8;
                (h->hud[player].spr[2] + g_db_index)->x0 = 0x74;
                (h->hud[player].spr[2] + g_db_index)->y0 = 0xB7;
                (h->hud[player].spr[3] + g_db_index)->x0 = 0xA7;
                (h->hud[player].spr[3] + g_db_index)->y0 = 0xB7;
            } else {
                (h->hud[player].spr[0] + g_db_index)->x0 = 0x50;
                (h->hud[player].spr[0] + g_db_index)->y0 = 0xA8;
                (h->hud[player].spr[1] + g_db_index)->x0 = 0x8A;
                (h->hud[player].spr[1] + g_db_index)->y0 = 0xA8;
                (h->hud[player].spr[2] + g_db_index)->x0 = 0x9E;
                (h->hud[player].spr[2] + g_db_index)->y0 = 0xA8;
                (h->hud[player].spr[3] + g_db_index)->x0 = 0xCF;
                (h->hud[player].spr[3] + g_db_index)->y0 = 0xA8;
            }
            (h->hud[player].spr[0] + g_db_index)->u0 = 0;
            (h->hud[player].spr[0] + g_db_index)->v0 = 0x84;
            (h->hud[player].spr[0] + g_db_index)->w = 0x30;
            (h->hud[player].spr[0] + g_db_index)->h = 0xC;
            (h->hud[player].spr[1] + g_db_index)->u0 = g_hud_digit_uv[1][0];
            (h->hud[player].spr[1] + g_db_index)->v0 = g_hud_digit_uv[1][1];
            (h->hud[player].spr[1] + g_db_index)->w = 0xA;
            (h->hud[player].spr[1] + g_db_index)->h = 0xC;
            (h->hud[player].spr[2] + g_db_index)->u0 = 0x64;
            (h->hud[player].spr[2] + g_db_index)->v0 = 0x90;
            (h->hud[player].spr[2] + g_db_index)->w = 0x29;
            (h->hud[player].spr[2] + g_db_index)->h = 0xC;
            (h->hud[player].spr[3] + g_db_index)->u0 = 0xC0;
            (h->hud[player].spr[3] + g_db_index)->v0 = 0x9C;
            (h->hud[player].spr[3] + g_db_index)->w = 0x25;
            (h->hud[player].spr[3] + g_db_index)->h = 0xC;
        } else {
            g_hud_sprite_count = 4;
            if (((g_system_settings >> 8) & 3) == 1) {
                (h->hud[player].spr[0] + g_db_index)->x0 = 0x88;
                (h->hud[player].spr[0] + g_db_index)->y0 = 0x99;
                (h->hud[player].spr[1] + g_db_index)->x0 = 0x9B;
                (h->hud[player].spr[1] + g_db_index)->y0 = 0xA8;
                (h->hud[player].spr[2] + g_db_index)->x0 = 0x70;
                (h->hud[player].spr[2] + g_db_index)->y0 = 0xB7;
                (h->hud[player].spr[3] + g_db_index)->x0 = 0xA3;
                (h->hud[player].spr[3] + g_db_index)->y0 = 0xB7;
            } else {
                (h->hud[player].spr[0] + g_db_index)->x0 = 0x50;
                (h->hud[player].spr[0] + g_db_index)->y0 = 0xA8;
                (h->hud[player].spr[1] + g_db_index)->x0 = 0x8A;
                (h->hud[player].spr[1] + g_db_index)->y0 = 0xA8;
                (h->hud[player].spr[2] + g_db_index)->x0 = 0x9E;
                (h->hud[player].spr[2] + g_db_index)->y0 = 0xA8;
                (h->hud[player].spr[3] + g_db_index)->x0 = 0xCF;
                (h->hud[player].spr[3] + g_db_index)->y0 = 0xA8;
            }
            (h->hud[player].spr[0] + g_db_index)->u0 = 0;
            (h->hud[player].spr[0] + g_db_index)->v0 = 0x84;
            (h->hud[player].spr[0] + g_db_index)->w = 0x30;
            (h->hud[player].spr[0] + g_db_index)->h = 0xC;
            (h->hud[player].spr[1] + g_db_index)->u0 = g_hud_digit_uv[n][0];
            (h->hud[player].spr[1] + g_db_index)->v0 = g_hud_digit_uv[n][1];
            (h->hud[player].spr[1] + g_db_index)->w = 0xA;
            (h->hud[player].spr[1] + g_db_index)->h = 0xC;
            (h->hud[player].spr[2] + g_db_index)->u0 = 0x64;
            (h->hud[player].spr[2] + g_db_index)->v0 = 0x90;
            (h->hud[player].spr[2] + g_db_index)->w = 0x29;
            (h->hud[player].spr[2] + g_db_index)->h = 0xC;
            (h->hud[player].spr[3] + g_db_index)->u0 = 0xC0;
            (h->hud[player].spr[3] + g_db_index)->v0 = 0x90;
            (h->hud[player].spr[3] + g_db_index)->w = 0x2E;
            (h->hud[player].spr[3] + g_db_index)->h = 0xC;
        }
        break;
    case 17:
        break;
    }
}
