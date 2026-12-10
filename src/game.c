#include "game.h"
void Background_Draw(void);

SprtSet g_common_sprites;
void Players_Init(void);
void GameCommon_Init(SprtSet *h);
void Field_DrawAll(void);
void GameCommon_Update(SprtSet *h);
void Object_UpdateAll(void);
void Task_Init(void);
void Thread_Exec(void (*fn)(void));
void Attract_ThreadMain(void);
typedef struct {
    POLY_FT4 ft4[5][2];
    DR_TPAGE tpage[2];
    POLY_F4 f4[2];
    s32 scale;
    u8 frame;
    u8 dir;
} VsPrims;
#define VS ((VsPrims *)RAM_PTR(0x801E6000))
s32 g_db_index;
extern u16 g_frame_count;
Object g_objects[0x6A];
void Player_ResetStats(PlayerState *p);
void Player_Update(PlayerState *p);
void Camera_Init(void);
void Transition_Reset(void);
s32 Transition_Start(u8 type, u8 arg, s16 timer);
void Sound_KeyOff(s16 voice);
void Sound_StopAll(void);
void VsHud_Init(void);
void ItemTask_Init(void);
void ItemTask_UpdateAll(void);
void Object_InitPool(void);
u16 Tex_GetTPage(s32 id);
u16 Tex_GetClut(s32 id);
s32 rand(void);

void Game_SceneInit(void) {
    PlayerState *p;
    s32 i;
    s32 j;

    g_scene.scene = 1;
    Players_Init();
    GameCommon_Init(&g_common_sprites);
    if (g_mode_flags_latched & 0x200) {
        g_players[0].mode = 2;
        p = &g_players[0];
        for (i = 0; i < 22; i++) {
            for (j = 0; j < 12; j++) {
                if (i == 0 || j == 0 || j == 11) {
                    p->field[i][j] = 1;
                } else {
                    p->field[i][j] = 0;
                }
            }
        }
    } else if (g_mode_flags_latched & 0x400) {
        g_players[1].mode = 2;
        p = &g_players[1];
        for (i = 0; i < 22; i++) {
            for (j = 0; j < 12; j++) {
                if (i == 0 || j == 0 || j == 11) {
                    p->field[i][j] = 1;
                } else {
                    p->field[i][j] = 0;
                }
            }
        }
    }
    if (g_mode_flags_latched & 0x10000) {
        g_mode_flags &= ~0x10000;
        p->flags |= 0x800000;
    } else {
        p->flags &= ~0x800000;
    }
    if (g_mode_flags_latched & 0x40000) {
        g_mode_flags &= ~0x40000;
        p->flags |= 0x1000000;
    } else {
        p->flags &= ~0x1000000;
    }
    if (g_mode_flags_latched & 0x80000) {
        g_mode_flags &= ~0x80000;
        p->flags |= 0x8000000;
    } else {
        p->flags &= ~0x8000000;
    }
    if (g_mode_flags_latched & 0x100000) {
        g_mode_flags &= ~0x100000;
        p->flags |= 0x10000000;
    } else {
        p->flags &= ~0x10000000;
    }
    if (g_mode_flags_latched & 0x200000) {
        g_mode_flags &= ~0x200000;
        p->flags |= 0x20000000;
    } else {
        p->flags &= ~0x20000000;
    }
    if (g_mode_flags_latched & 0x800000) {
        g_mode_flags &= ~0x800000;
        p->flags |= 0x40000000;
    } else {
        p->flags &= ~0x40000000;
    }
    g_scene.field_y2 = 0;
    g_scene.field_y1 = 0;
    g_sys.hud_hidden = g_scene.bg = 0;
    g_scene.bgm_level = 0xFF;
    g_mode_flags |= 0x800;
    g_mode_flags |= 0x20;
    g_mode_flags &= ~0x4000;
    g_mode_flags &= ~0x400000;
}

void Game_UpdateMusic(void) {
    s32 level = 0;
    PlayerState *p1 = &g_players[0];
    PlayerState *p2 = &g_players[1];
    s32 max;
    s32 sound;

    if (g_mode_flags_latched & 0x200) {
        if (p1->flags & 0x100000) {
            level = 50;
        }
        if (p1->phase > 112 && p1->name_entry->active != 0) {
            level = 40;
        }
        if (p1->phase > 114) {
            level = 30;
        }
    }
    if (g_mode_flags_latched & 0x400) {
        if (p2->flags & 0x100000) {
            level = 50;
        }
        if (p2->phase > 112 && p2->name_entry->active != 0) {
            level = 40;
        }
        if (p2->phase > 114) {
            level = 30;
        }
    }
    if (level != 0) {
        if (g_scene.bgm_level < level) {
            g_scene.bgm_level = level;
            switch (level) {
            case 50:
                sound = 0x423;
                break;
            case 40:
                sound = 0x410;
                break;
            case 30:
            default:
                sound = 0x412;
                break;
            }
            Music_Queue(sound);
        }
    } else if ((p1->flags & 1) || (p2->flags & 1)) {
        if (p1->level < p2->level) {
            max = p2->level;
        } else {
            max = p1->level;
        }
        if (max < 495) {
            level = 0;
        }
        if (max >= 490 && max < 500) {
            level = 10;
        }
        if (max >= 500) {
            level = 20;
        }
        if (g_scene.bgm_level != level && (g_scene.bgm_level < level || g_scene.bgm_level > 20)) {
            g_scene.bgm_level = level;
            switch (level) {
            case 0:
            default:
                sound = 0x421;
                break;
            case 20:
                sound = 0x422;
                break;
            case 10:
                sound = 0x1200;
                break;
            }
            Music_Queue(sound);
        }
    }
}

void Game_ScenePlay(void) {
    PlayerState *p1 = &g_players[0];
    PlayerState *p2 = &g_players[1];
    u8 state = g_scene.state;

    switch (state) {
    case 0:
        Player_Update(p1);
        Player_Update(p2);
        Object_UpdateAll();
        Field_DrawAll();
        GameCommon_Update(&g_common_sprites);
        Game_UpdateMusic();
        if (!((g_debug_flags & 2) && (g_pad_history[0].u.p[0] & 0x40)) && !(g_mode_flags_latched & 3)) {
            if ((p1->flags & 0x120001) == 1) {
                p1->time++;
            }
            if ((p2->flags & 0x120001) == 1) {
                g_players[1].time++;
            }
        }
        if ((p1->flags & 4) || (p2->flags & 4)) {
            g_scene.scene = 2;
            g_scene.state = 0;
            g_mode_flags |= 1;
            Music_Queue(0);
            Music_Queue(0x411);
        }
        if (!(g_mode_flags_latched & 0x600)) {
            g_scene.state++;
            SetDispMask(0);
            g_sys.hud_hidden = 1;
            Music_Queue(0);
        }
        break;
    case 1:
        g_scene.state = 0;
        Background_Load(-1);
        Task_Init();
        g_cur_thread->state[0] = 0;
        g_sys.ranking_after_game = state;
        Thread_Wait(1);
        Thread_Exec(Attract_ThreadMain);
        break;
    }
}

void Game_SceneVs(void) {
    VsPrims *vs = VS;
    PlayerState *p1 = &g_players[0];
    PlayerState *p2 = &g_players[1];
    POLY_F4 *f;
    Object *obj;
    Object *task;
    s32 i;
    s32 val;
    s32 j;
    s32 x;
    RECT rect;

    switch (g_scene.state) {
    case 0:
        g_scene.sub = 0;
        g_scene.round = 1;
        g_scene.wins[1] = 0;
        g_scene.wins[0] = 0;
        g_scene.field_y2 = 0;
        g_scene.field_y1 = 0;
        p1->field_rot[1] = 0;
        p2->field_rot[1] = 0;
        g_scene.state++;
        g_mode_flags &= ~0x2000;
        VsHud_ClearNextItem(-1);
        Sound_KeyOff(6);
        Sound_KeyOff(7);
        if (g_mode_flags_latched & 0x1000) {
            Player_ResetStats(p1);
            g_scene.field_x[0] = -0x676000;
            g_scene.field_x[1] = 0;
        } else {
            Player_ResetStats(p2);
            g_scene.field_x[0] = 0;
            g_scene.field_x[1] = 0x676000;
        }
        g_mode_flags |= 0x8000;
        for (i = 0, val = 0x80; i < 5; i++) {
            SetPolyFT4(&vs->ft4[i][0]);
            SetSemiTrans(&vs->ft4[i][0], 0);
            setRGB0(&vs->ft4[i][0], val, val, val);
            vs->ft4[i][0].tpage = Tex_GetTPage(2);
            vs->ft4[i][0].clut = Tex_GetClut(0);
            vs->ft4[i][1] = vs->ft4[i][0];
        }
        f = &vs->f4[0];
        SetPolyF4(f);
        SetSemiTrans(f, 1);
        setRGB0(&vs->f4[0], 0x50, 0x50, 0x50);
        setXY4(&vs->f4[0], 0, 0, 0x140, 0, 0, 0xF0, 0x140, 0xF0);
        vs->f4[1] = vs->f4[0];
        SetDrawTPage(&vs->tpage[0], 1, 0, 0x40);
        vs->tpage[1] = vs->tpage[0];
        vs->ft4[4][0].tpage = Tex_GetTPage(0);
        vs->ft4[4][0].clut = Tex_GetClut(0);
        setXY4(&vs->ft4[4][0], 0x27, 0x71, 0x119, 0x71, 0x27, 0x80, 0x119, 0x80);
        setUV4(&vs->ft4[4][0], 0, 0x5E, 0xF2, 0x5E, 0, 0x6D, 0xF2, 0x6D);
        setRGB0(&vs->ft4[4][0], 0x80, 0x80, 0x80);
        vs->ft4[4][1] = vs->ft4[4][0];
        vs->frame = 0;
        vs->dir = 0;
        g_sys.hud_hidden = 1;
    case 1:
        switch (g_scene.sub) {
        case 0:
            g_scene.round_winner = 0x500;
            g_scene.sub = 1;
            g_scene.timer = 50;
        case 1:
            if (g_mode_flags_latched & 0x1000) {
                i = -0x62000;
                g_scene.field_x[0] += (i - g_scene.field_x[0]) >> 1;
            } else {
                i = 0x62000;
                g_scene.field_x[1] += (i - g_scene.field_x[1]) >> 1;
            }
            i = (g_scene.field_x[0] - g_scene.field_x[1]) >> 8;
            if (SquareRoot0(i * i) < 0x700) {
                g_scene.sub++;
                Sound_Play(0, 0x19, -1);
                task = Object_Alloc();
                if (task != NULL) {
                    task->active = 1;
                    task->type = 3;
                }
                task = Object_Alloc();
                if (task != NULL) {
                    task->active = 1;
                    task->type = 3;
                }
                task = Object_Alloc();
                if (task != NULL) {
                    task->active = 1;
                    task->type = 3;
                }
                task = Object_Alloc();
                if (task != NULL) {
                    task->active = 1;
                    task->type = 3;
                }
            }
            break;
        case 2:
            i = (-0xAF000 - g_scene.field_x[0]) >> 2;
            if (i >> 12) {
                g_scene.field_x[0] += i;
            } else {
                g_scene.field_x[0] = -0xAF000;
            }
            i = (0xAF000 - g_scene.field_x[1]) >> 2;
            if (i >> 12) {
                g_scene.field_x[1] += i;
            } else {
                g_scene.field_x[1] = 0xAF000;
            }
            vs->ft4[4][g_db_index].clut = ((vs->frame + 0x1E8) << 6) | 4;
            if (vs->dir) {
                if (vs->frame == 0) {
                    vs->dir = 0;
                } else {
                    vs->frame--;
                }
            } else {
                if (vs->frame == 14) {
                    vs->dir = 1;
                } else {
                    vs->frame++;
                }
            }
            Ot_AddPrim(&g_db->ot[1], &vs->ft4[4][g_db_index]);
            if (--g_scene.timer == 0) {
                g_scene.timer = 60;
                g_scene.sub++;
            }
            Object_UpdateAll();
            break;
        case 3:
            i = (-0xAF000 - g_scene.field_x[0]) >> 1;
            if (i >> 12) {
                g_scene.field_x[0] += i;
            } else {
                g_scene.field_x[0] = -0xAF000;
            }
            i = (0xAF000 - g_scene.field_x[1]) >> 1;
            if (i >> 12) {
                g_scene.field_x[1] += i;
            } else {
                g_scene.field_x[1] = 0xAF000;
            }
            g_scene.round_winner += (0x400 - g_scene.round_winner) >> 5;
            i = g_scene.round_winner >> 4;
            setRGB0(&vs->f4[g_db_index], i, i, i);
            if (g_mode_flags_latched & 4) {
                vs->ft4[4][g_db_index].clut = ((vs->frame + 0x1E8) << 6) | 4;
                if (vs->dir) {
                    if (vs->frame == 0) {
                        vs->dir = 0;
                    } else {
                        vs->frame--;
                    }
                } else {
                    if (vs->frame == 14) {
                        vs->dir = 1;
                    } else {
                        vs->frame++;
                    }
                }
                Ot_AddPrim(&g_db->ot[1], &vs->ft4[4][g_db_index]);
                if (--g_scene.timer == 0) {
                    g_sys.hud_hidden = 0;
                    g_scene.state++;
                }
            }
            Object_UpdateAll();
            break;
        }
        Field_DrawAll();
        GameCommon_Update(&g_common_sprites);
        break;
    case 2:
        g_scene.field_x[0] = -0xAF000;
        g_scene.field_x[1] = 0xAF000;
        Field_DrawAll();
        if ((p1->flags & 0x80) && (p2->flags & 0x80)) {
            g_scene.state++;
            SetDispMask(1);
            GameCommon_Init(&g_common_sprites);
            ItemTask_Init();
            Object_InitPool();
            Background_Draw();
            g_scene.timer = 60;
            g_mode_flags |= 8;
            g_mode_flags &= ~0x8000;
            g_mode_flags &= ~0x10;
            g_mode_flags &= ~0x20000;
            g_players[0].next_piece &= ~0x100;
            g_players[1].next_piece &= ~0x100;
            if (Vs_GetMaxRounds() == g_scene.round) {
                setUV4(&vs->ft4[0][0], 0, 0x37, 0x80, 0x37, 0, 0x56, 0x80, 0x56);
                setXY4(&vs->ft4[0][0], 9, 0x68, 0x89, 0x68, 9, 0x87, 0x89, 0x87);
                vs->ft4[0][1] = vs->ft4[0][0];
                setUV4(&vs->ft4[1][0], 0, 0x88, 0xA0, 0x88, 0, 0xA8, 0xA0, 0xA8);
                setXY4(&vs->ft4[1][0], 0x98, 0x68, 0x138, 0x68, 0x98, 0x88, 0x138, 0x88);
                vs->ft4[1][1] = vs->ft4[1][0];
            } else {
                setUV4(&vs->ft4[0][0], 0, 0x88, 0x9F, 0x88, 0, 0xA8, 0x9F, 0xA8);
                setXY4(&vs->ft4[0][0], 0x3E, 0x68, 0xDE, 0x68, 0x3E, 0x88, 0xDE, 0x88);
                vs->ft4[0][1] = vs->ft4[0][0];
                setUV4(&vs->ft4[1][0], (g_scene.round - 1) * 22 + 0x7D, 0x67,
                       (g_scene.round - 1) * 22 + 0x93, 0x67,
                       (g_scene.round - 1) * 22 + 0x7D, 0x87,
                       (g_scene.round - 1) * 22 + 0x93, 0x87);
                setXY4(&vs->ft4[1][0], 0xED, 0x69, 0x103, 0x69, 0xED, 0x89, 0x103, 0x89);
                vs->ft4[1][1] = vs->ft4[1][0];
            }
            if (!(g_game_settings & 3)) {
                g_scene.timer = 70;
                setUV4(&vs->ft4[0][0], 0, 0xAA, 0xB2, 0xAA, 0, 0xD1, 0xB2, 0xD1);
                setXY4(&vs->ft4[0][0], 0x1F, 0x64, 0xD1, 0x64, 0x1F, 0x8B, 0xD1, 0x8B);
                setRGB0(&vs->ft4[0][0], 0, 0, 0);
                g_scene.state++;
                g_mode_flags &= ~1;
                SetSemiTrans(&vs->ft4[0][0], 1);
                vs->ft4[0][1] = vs->ft4[0][0];
                vs->scale = 0x80000;
                Sound_Play(0, 0x20, -1);
            }
        } else {
            GameCommon_Update(&g_common_sprites);
        }
        Player_Update(p1);
        Player_Update(p2);
        VsHud_Init();
        break;
    case 3:
        i = vs->f4[g_db_index].r0;
        i += (0x40 - i) >> 2;
        setRGB0(&vs->f4[g_db_index], i, i, i);
        Field_DrawAll();
        GameCommon_Update(&g_common_sprites);
        if (--g_scene.timer == 0) {
            g_scene.timer = 70;
            setUV4(&vs->ft4[0][0], 0, 0xAA, 0xB2, 0xAA, 0, 0xD1, 0xB2, 0xD1);
            setXY4(&vs->ft4[0][0], 0x1F, 0x64, 0xD1, 0x64, 0x1F, 0x8B, 0xD1, 0x8B);
            setRGB0(&vs->ft4[0][0], 0, 0, 0);
            g_scene.state++;
            g_mode_flags &= ~1;
            SetSemiTrans(&vs->ft4[0][0], 1);
            vs->ft4[0][1] = vs->ft4[0][0];
            vs->scale = 0x80000;
            Sound_Play(0, 0x20, -1);
            break;
        }
        Ot_AddPrim(&g_db->ot[2], &vs->ft4[0][g_db_index]);
        Ot_AddPrim(&g_db->ot[2], &vs->ft4[1][g_db_index]);
        Player_Update(p1);
        Player_Update(p2);
        break;
    case 4:
        if ((g_pad_history[0].u.p[0] & 0x800) && (*(g_pad_history[0].u.p + 1) & 0x800) && g_scene.round == 1) {
            g_mode_flags |= 0x2000;
        }
        if (g_mode_flags_latched & 0x2000) {
            Text_Print(0x70, 0x96, "NO ITEM MODE", 0xB);
        }
        i = (vs->scale * 0xB2) >> 16;
        j = (vs->scale * 0x27) >> 16;
        setXYWH(&vs->ft4[0][g_db_index], (0x140 - i) / 2, (0xF0 - j) / 2, i, j);
        if (vs->scale > 0x10000) {
            vs->scale -= 0x4000;
        }
        i = vs->ft4[0][g_db_index].r0;
        if (i < 0x80) {
            i += 8;
        }
        setRGB0(&vs->ft4[0][g_db_index], i, i, i);
        if (vs->scale == 0x10000) {
            SetSemiTrans(&vs->ft4[0][g_db_index], 0);
        }
        g_mode_flags |= 1;
        Field_DrawAll();
        GameCommon_Update(&g_common_sprites);
        if (--g_scene.timer == 0) {
            g_scene.timer = 30;
            setUV4(&vs->ft4[1][0], 0, 0x57, 0x7C, 0x57, 0, 0x86, 0x7C, 0x86);
            setXY4(&vs->ft4[1][0], 0x62, 0x60, 0xDE, 0x60, 0x62, 0x8F, 0xDE, 0x8F);
            g_scene.state++;
            setRGB0(&vs->ft4[1][g_db_index], 0x84, 0x84, 0x84);
            SetSemiTrans(&vs->ft4[1][0], 0);
            vs->ft4[1][1] = vs->ft4[1][0];
            vs->scale = 0x10000;
            Sound_Play(0, 0x21, -1);
            Music_Queue(0x420);
        }
        Ot_AddPrim(&g_db->ot[2], &vs->ft4[0][g_db_index]);
        Player_Update(p1);
        Player_Update(p2);
        break;
    case 5:
        if ((g_pad_history[0].u.p[0] & 0x800) && (*(g_pad_history[0].u.p + 1) & 0x800) && g_scene.round == 1) {
            g_mode_flags |= 0x2000;
        }
        if (g_mode_flags_latched & 0x2000) {
            Text_Print(0x70, 0x96, "NO ITEM MODE", 0xB);
        }
        i = (vs->scale * 0x7C) >> 16;
        j = (vs->scale * 0x2F) >> 16;
        setXYWH(&vs->ft4[1][g_db_index], (0x140 - i) / 2, (0xF0 - j) / 2, i, j);
        vs->scale += 0x4000;
        Ot_AddPrim(&g_db->ot[2], &vs->ft4[1][g_db_index]);
        i = vs->ft4[1][g_db_index].r0;
        if (i >= 0x10) {
            i -= 0x10;
        }
        setRGB0(&vs->ft4[1][g_db_index], i, i, i);
        if (i < 0x80) {
            SetSemiTrans(&vs->ft4[1][g_db_index], 1);
        }
        Field_DrawAll();
        GameCommon_Update(&g_common_sprites);
        if (--g_scene.timer == 0) {
            g_scene.state++;
            g_mode_flags &= ~1;
            g_mode_flags &= ~4;
            p1->flags &= ~8;
            p2->flags &= ~8;
        }
        if (g_scene.timer < 20) {
            i = vs->f4[g_db_index].r0;
            i += -i >> 3;
            setRGB0(&vs->f4[g_db_index], i, i, i);
        }
        Player_Update(p1);
        Player_Update(p2);
        break;
    case 6:
        if (!(g_mode_flags_latched & 3)) {
            PlayerState *a = &g_players[0];
            PlayerState *b = &g_players[1];
            if (a->flags & 1) {
                a->time++;
            }
            if (b->flags & 1) {
                g_players[1].time++;
            }
            if (a->time == 0x43F8) {
                Sound_Play(0, 8, 5);
            }
            if (a->time >= 0x4650) {
                a->flags &= ~1;
                b->flags &= ~1;
            }
        }
        Player_Update(p1);
        Player_Update(p2);
        ItemTask_UpdateAll();
        Object_UpdateAll();
        Field_DrawAll();
        GameCommon_Update(&g_common_sprites);
        if (!(p1->flags & 1) || !(p2->flags & 1)) {
            g_scene.timer = 200;
            g_scene.winner_presses = 0;
            g_scene.sub = 0;
            g_scene.state++;
            Sound_StopAll();
            g_mode_flags |= 0x20000;
            VsHud_ClearNextItem(-1);
            p1->flags |= 8;
            p2->flags |= 8;
            if (!(p1->flags & 1) && !(p2->flags & 1)) {
                g_scene.round_winner = 0;
                g_scene.wins[0]++;
                g_scene.wins[1]++;
                SetSemiTrans(&vs->ft4[0][0], 0);
                setUV4(&vs->ft4[0][0], 0xA0, 0x4A, 0xD0, 0x4A, 0xA0, 0x55, 0xD0, 0x55);
                setRGB0(&vs->ft4[0][0], 0x80, 0x80, 0x80);
                vs->ft4[0][0].tpage = Tex_GetTPage(2);
                vs->ft4[0][0].clut = 0x43E;
                vs->ft4[0][1] = vs->ft4[0][0];
                SetSemiTrans(&vs->ft4[1][0], 0);
                setUV4(&vs->ft4[1][0], 0xA0, 0x4A, 0xD0, 0x4A, 0xA0, 0x55, 0xD0, 0x55);
                setRGB0(&vs->ft4[1][0], 0x80, 0x80, 0x80);
                vs->ft4[1][0].tpage = Tex_GetTPage(2);
                vs->ft4[0][0].clut = 0x43E;
                vs->ft4[1][1] = vs->ft4[1][0];
                break;
            }
            if (p1->flags & 1) {
                g_scene.round_winner = 1;
                g_scene.wins[0]++;
            } else {
                g_scene.round_winner = 2;
                g_scene.wins[1]++;
            }
            SetSemiTrans(&vs->ft4[0][0], 0);
            setRGB0(&vs->ft4[0][0], 0x80, 0x80, 0x80);
            setUV4(&vs->ft4[0][0], 0x50, 0x24, 0x76, 0x24, 0x50, 0x30, 0x76, 0x30);
            vs->ft4[0][0].tpage = Tex_GetTPage(2);
            vs->ft4[0][0].clut = 0x43E;
            vs->ft4[0][1] = vs->ft4[0][0];
            SetSemiTrans(&vs->ft4[1][0], 0);
            setRGB0(&vs->ft4[1][0], 0x80, 0x80, 0x80);
            setUV4(&vs->ft4[1][0], 0xA0, 0x24, 0xCD, 0x24, 0xA0, 0x30, 0xCD, 0x30);
            vs->ft4[1][0].tpage = Tex_GetTPage(2);
            vs->ft4[0][0].clut = 0x43E;
            vs->ft4[1][1] = vs->ft4[1][0];
        }
        break;
    case 7:
        j = 6;
        if (g_scene.timer & 2) {
            j = 1;
        }
        switch (g_scene.round_winner) {
        case 0:
            if (j == 1) {
                vs->ft4[1][g_db_index].clut = vs->ft4[0][g_db_index].clut = 0x43E;
            } else {
                vs->ft4[1][g_db_index].clut = vs->ft4[0][g_db_index].clut = 0x47E;
            }
            setXY4(&vs->ft4[0][g_db_index], 0x20, 0x73, 0x50, 0x73, 0x20, 0x7E, 0x50, 0x7E);
            setXY4(&vs->ft4[1][g_db_index], 0xEC, 0x73, 0x11C, 0x73, 0xEC, 0x7E, 0x11C, 0x7E);
            Ot_AddPrim(&g_db->ot[1], &vs->ft4[0][g_db_index]);
            Ot_AddPrim(&g_db->ot[1], &vs->ft4[1][g_db_index]);
            break;
        case 1:
            if (j == 1) {
                vs->ft4[1][g_db_index].clut = vs->ft4[0][g_db_index].clut = 0x43E;
            } else {
                vs->ft4[1][g_db_index].clut = vs->ft4[0][g_db_index].clut = 0x47E;
            }
            setXY4(&vs->ft4[0][g_db_index], 0x25, 0x72, 0x4B, 0x72, 0x25, 0x7E, 0x4B, 0x7E);
            setXY4(&vs->ft4[1][g_db_index], 0xEE, 0x72, 0x11B, 0x72, 0xEE, 0x7E, 0x11B, 0x7E);
            Ot_AddPrim(&g_db->ot[1], &vs->ft4[0][g_db_index]);
            Ot_AddPrim(&g_db->ot[1], &vs->ft4[1][g_db_index]);
            break;
        case 2:
            if (j == 1) {
                vs->ft4[1][g_db_index].clut = vs->ft4[0][g_db_index].clut = 0x43E;
            } else {
                vs->ft4[1][g_db_index].clut = vs->ft4[0][g_db_index].clut = 0x47E;
            }
            setXY4(&vs->ft4[0][g_db_index], 0xF1, 0x72, 0x117, 0x72, 0xF1, 0x7E, 0x117, 0x7E);
            setXY4(&vs->ft4[1][g_db_index], 0x22, 0x72, 0x4F, 0x72, 0x22, 0x7E, 0x4F, 0x7E);
            Ot_AddPrim(&g_db->ot[1], &vs->ft4[0][g_db_index]);
            Ot_AddPrim(&g_db->ot[1], &vs->ft4[1][g_db_index]);
            break;
        }
        if (!(g_mode_flags_latched & 2)) {
            if (g_scene.round_winner == 1 || g_scene.round_winner == 2) {
                if (g_pad_pressed[g_scene.round_winner - 1] & 0xF0F0) {
                    g_scene.winner_presses++;
                }
                if (g_frame_count % 25 == 0 || g_scene.winner_presses == 5) {
                    if (g_scene.winner_presses >= 4) {
                        g_scene.winner_presses = 0;
                    }
                    obj = Object_Alloc();
                    if (obj != NULL) {
                        obj->active = 1;
                        obj->type = 6;
                        obj->arg = g_scene.sub;
                        obj->u.firework.angle = 0;
                        if (g_scene.round_winner == 1) {
                            x = (rand() & 0x7F) - 7;
                        } else {
                            x = (rand() & 0x7F) + 0xC5;
                        }
                        val = (rand() & 0x7F) + 0x39;
                        obj->pos_x = x;
                        obj->pos_y = val;
                    }
                    obj = Object_Alloc();
                    do {
                        if (obj != NULL) {
                            obj->active = 1;
                            obj->type = 6;
                            obj->arg = g_scene.sub++;
                            obj->u.firework.angle = 0xCC;
                            obj->pos_x = x;
                            obj->pos_y = val;
                        }
                    } while (0);
                }
            }
            g_scene.timer--;
        }
        if (g_scene.timer < 100 && ((g_pad_history[0].u.p[0] | g_pad_history[0].u.p[1]) & 0x800)) {
            g_scene.timer = 0;
        }
        Player_Update(p1);
        Player_Update(p2);
        Object_UpdateAll();
        Field_DrawAll();
        GameCommon_Update(&g_common_sprites);
        if (g_scene.timer == 0) {
            i = Vs_GetWinsNeeded();
            if (g_scene.wins[0] >= i || g_scene.wins[1] >= i) {
                g_scene.state = 10;
                g_scene.timer = 0;
                g_mode_flags &= ~0x800;
                if (g_scene.round_winner != 0) {
                    if (g_scene.round_winner == 1) {
                        g_mode_flags &= ~0x400;
                        g_players[1].phase = 0x71;
                        p2->flags = (p2->flags & ~1) | 0x8000;
                        if (g_scene.win_streak == 0 || (g_mode_flags_latched & 0x1000)) {
                            g_scene.win_streak = 1;
                            g_mode_flags &= ~0x1000;
                        } else if (g_scene.win_streak < 99) {
                            g_scene.win_streak++;
                        }
                        p1->mode = 2;
                    } else {
                        g_mode_flags &= ~0x200;
                        g_players[0].phase = 0x71;
                        p1->flags = (p1->flags & ~1) | 0x8000;
                        if (g_scene.win_streak == 0 || !(g_mode_flags_latched & 0x1000)) {
                            g_scene.win_streak = 1;
                            g_mode_flags |= 0x1000;
                        } else if (g_scene.win_streak < 99) {
                            g_scene.win_streak++;
                        }
                        p2->mode = 2;
                    }
                } else if (g_scene.wins[0] >= i) {
                    if (g_scene.wins[1] >= i) {
                        if (!(g_mode_flags_latched & 0x1000)) {
                            p1->mode = 2;
                            p2->phase = 0x71;
                            g_mode_flags &= ~0x400;
                            p2->flags = (p2->flags & ~1) | 0x8000;
                        } else {
                            p2->mode = 2;
                            p1->phase = 0x71;
                            g_mode_flags &= ~0x200;
                            p1->flags = (p1->flags & ~1) | 0x8000;
                        }
                        if (g_scene.win_streak == 0) {
                            g_scene.win_streak = 1;
                        } else if (g_scene.win_streak < 99) {
                            g_scene.win_streak++;
                        }
                    } else {
                        g_mode_flags &= ~0x400;
                        g_players[1].phase = 0x71;
                        p2->flags = (p2->flags & ~1) | 0x8000;
                        if (g_scene.win_streak == 0 || (g_mode_flags_latched & 0x1000)) {
                            g_scene.win_streak = 1;
                            g_mode_flags &= ~0x1000;
                        } else if (g_scene.win_streak < 99) {
                            g_scene.win_streak++;
                        }
                        p1->mode = 2;
                    }
                } else {
                    g_mode_flags &= ~0x200;
                    g_players[0].phase = 0x71;
                    p1->flags = (p1->flags & ~1) | 0x8000;
                    if (g_scene.win_streak == 0 || !(g_mode_flags_latched & 0x1000)) {
                        g_scene.win_streak = 1;
                        g_mode_flags |= 0x1000;
                    } else if (g_scene.win_streak < 99) {
                        g_scene.win_streak++;
                    }
                    p2->mode = 2;
                }
                g_mode_flags |= 0x60;
            } else {
                g_scene.state = 99;
                g_scene.round++;
                Transition_Reset();
                Transition_Start(0, 0, 20);
                p1->mode = 2;
                p2->mode = 2;
                g_mode_flags = (g_mode_flags | 1) & ~0x400000;
            }
        }
        break;
    case 10:
        Player_Update(p1);
        Player_Update(p2);
        Object_UpdateAll();
        Field_DrawAll();
        GameCommon_Update(&g_common_sprites);
        if (p1->flags & 0x8000) {
            p2->mode = 2;
            g_scene.field_y1 -= g_scene.timer;
            p1->field_rot[1] += 0x40;
        }
        if (p2->flags & 0x8000) {
            p1->mode = 2;
            g_scene.field_y2 -= g_scene.timer;
            p2->field_rot[1] += 0x40;
        }
        if (g_scene.timer == 0) {
            Sound_Play(0, 0xF, -1);
        }
        if (++g_scene.timer > 20 && ((g_pad_history[0].u.p[0] | g_pad_history[0].u.p[1]) & 0x800)) {
            g_scene.timer = 100;
        }
        if (g_scene.timer == 19) {
            Object *o = g_objects;
            for (i = 0; i < 0x6A; i++, o++) {
                o->state = 2;
            }
        }
        if (g_scene.timer == 100) {
            g_scene.scene = 1;
            g_scene.state = 0;
            g_scene.bgm_level = 99;
            p1->flags &= ~8;
            p2->flags &= ~8;
            g_mode_flags &= ~8;
            g_mode_flags &= ~0x2000;
            g_mode_flags &= ~0x80;
            g_mode_flags &= ~0x400000;
            Object_InitPool();
            ItemTask_Init();
            Camera_Init();
            g_mode_flags |= 0x800;
        }
        break;
    case 99:
        Field_DrawAll();
        GameCommon_Update(&g_common_sprites);
        if ((p1->flags & 0x80) && (p2->flags & 0x80)) {
            g_scene.state = 2;
            Transition_Reset();
            Transition_Start(1, 0, 20);
            GameCommon_Init(&g_common_sprites);
            for (i = 0, val = 0x80; i < 5; i++) {
                SetPolyFT4(&vs->ft4[i][0]);
                SetSemiTrans(&vs->ft4[i][0], 0);
                vs->ft4[i][0].r0 = val;
                vs->ft4[i][0].g0 = val;
                vs->ft4[i][0].b0 = val;
                vs->ft4[i][0].tpage = Tex_GetTPage(2);
                vs->ft4[i][0].clut = Tex_GetClut(0);
                vs->ft4[i][1] = vs->ft4[i][0];
            }
            f = vs->f4;
            SetPolyF4(f);
            SetSemiTrans(f, 1);
            vs->f4[0].r0 = 0x50;
            vs->f4[0].g0 = 0x50;
            vs->f4[0].b0 = 0x50;
            vs->f4[0].x0 = 0;
            vs->f4[0].y0 = 0;
            vs->f4[0].x1 = 0x140;
            vs->f4[0].y1 = 0;
            vs->f4[0].x2 = 0;
            vs->f4[0].y2 = 0xF0;
            vs->f4[0].x3 = 0x140;
            vs->f4[0].y3 = 0xF0;
            vs->f4[1] = vs->f4[0];
            SetDrawTPage(&vs->tpage[0], 1, 0, 0x40);
            vs->tpage[1] = vs->tpage[0];
        }
        Player_Update(p1);
        Player_Update(p2);
        break;
    }
}
