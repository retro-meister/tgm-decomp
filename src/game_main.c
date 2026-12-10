#include "game.h"
s16 g_game_settings;

void Task_RunAll(void);
void Task_Init(void);
void Object_InitPool(void);
void Game_LoadGraphics(void);
void Field_InitAllPrims(void);
void Task_Create(void (*fn)(void), s32 pool);
void Debug_MenuTask(void);
void Item_BlockPulseTask(void);
void Camera_Init(void);

void Game_Init(void);

void Game_RunScene(void);
void Game_SceneInit();
void Game_ScenePlay();
void Game_SceneVs();

void (*g_scene_funcs[])(void) = { Game_RunScene };

void (*g_game_scenes[])(void) = { Game_SceneInit, Game_ScenePlay, Game_SceneVs };

s32 Rng_Next(s32 *seed, s32 advance) {
    s32 val = *seed;
    val *= 0x41C64E6D;
    val += 12345;
    if (advance != 0) {
        *seed = val;
    }
    return (val >> 10) & 0x7FFF;
}

void Game_ThreadMain(void) {
    PlayerState *p1;
    PlayerState *p2;

    Game_Init();
    Thread_Wait(1);
    SetDispMask(1);
    while (1) {
        Thread_Wait(1);
        g_random_seed = (u16)(g_random_seed + 1) + rand();
        g_mode_flags_latched = g_mode_flags;
        p1 = &g_players[0];
        p2 = &g_players[1];
        if (!(p1->flags & 1) && !(p2->flags & 1)) {
            g_mode_flags_latched = g_mode_flags &= ~2;
        }
        Task_RunAll();
        g_scene_funcs[g_scene.func_index]();
    }
}

void Game_Init(void) {
    Task_Init();
    Object_InitPool();
    Game_LoadGraphics();
    Field_InitAllPrims();
    Task_Create(Debug_MenuTask, 0);
    Task_Create(Item_BlockPulseTask, 0);
    *(s32 *)&g_scene = 0;
    g_scene.bg = 0;
    g_scene.win_streak = 0;
    g_scene.unused_14 = 0;
    g_scene.field_y2 = 0;
    g_scene.field_y1 = 0;
    SetGeomOffset(160, 120);
    Camera_Init();
    if ((g_game_settings >> 2) & 1) {
        g_mode_flags |= 0x100;
    } else {
        g_mode_flags &= ~0x100;
    }
    g_mode_flags |= 0x800;
    g_mode_flags &= ~0x2000;
    g_mode_flags &= ~0x20;
    g_mode_flags &= ~1;
}

void Game_RunScene(void) {
    g_game_scenes[g_scene.scene]();
}
