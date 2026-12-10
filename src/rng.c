#include "game.h"
s16 g_game_settings;

void Task_RunAll(void);
void Task_Init(void);
void Object_InitPool(void);
void func_8004F090(void);
void func_8001A0FC(void);
void Task_Create(void (*fn)(void), s32 arg1);
void func_8001DB70(void);
void func_8001DA04(void);
void func_8001E7E4(void);

void Game_Init(void);

void func_8001ABDC(void);
void func_8001AC1C();
void func_8001B1B4();
void func_8001B3B8();

void (*D_800721F8[])(void) = { func_8001ABDC };

void (*D_800721FC[])(void) = { func_8001AC1C, func_8001B1B4, func_8001B3B8 };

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
        D_800721F8[g_scene.unk_00]();
    }
}

void Game_Init(void) {
    Task_Init();
    Object_InitPool();
    func_8004F090();
    func_8001A0FC();
    Task_Create(func_8001DB70, 0);
    Task_Create(func_8001DA04, 0);
    *(s32 *)&g_scene = 0;
    g_scene.unk_0C = 0;
    g_scene.unk_10 = 0;
    g_scene.unk_14 = 0;
    g_scene.unk_22 = 0;
    g_scene.unk_20 = 0;
    SetGeomOffset(160, 120);
    func_8001E7E4();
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

void func_8001ABDC(void) {
    D_800721FC[g_scene.unk_01]();
}
