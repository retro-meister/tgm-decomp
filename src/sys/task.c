#include "game.h"
#include "psyq.h"
#include "gtemac.h"
ClutFade g_clut_fades[32];

typedef struct {
    s16 x;
    s16 y;
    s16 dir;
} Wobble;

typedef struct {
    u8 active;
    u8 type;
    s16 timer;
    s16 step_timer;
    u8 pad_06[2];
    u8 step;
    u8 pad_09[3];
    union {
        Wobble wobble;
        TaskWork pad;
    } u;
    PlayerState *player;
} PlayerTask;

TASK_LAYOUT(PlayerTask, player);
void Field_ClearItemBlocks(PlayerState *p);
s32 ItemTask_ShouldStop(PlayerTask *);
typedef struct {
    Fixed x;
    Fixed y;
} TrailPos;

typedef struct {
    TrailPos trail[8];
    POLY_FT4 prim[4][2];
    TILE tile[2];
} DropWork;

typedef struct {
    u8 active;
    u8 pad_01;
    s16 timer;
    s16 color;
    s16 count;
    u8 step;
    u8 sub;
    u8 pad_0A[2];
    union {
        DropWork work;
        TaskWork pad;
    } u;
    PlayerState *player;
} DropTask;

TASK_LAYOUT(DropTask, player);
extern u8 g_drill_color[];
extern u8 g_block_colors[][3];
extern u16 g_frame_count;
void SetTile(TILE *p);
typedef struct {
    s16 x_frac;
    s16 x;
    s16 y_frac;
    s16 y;
    u8 pad_08[8];
} DrillTrailPoint;

typedef struct {
    DrillTrailPoint items[4];
    POLY_FT4 poly[4][2];
} DrillTrailWork;

typedef struct {
    u8 pad_00[0x0C];
    union {
        DrillTrailWork work;
        TaskWork pad;
    } u;
    PlayerState *player;
} DrillTrailTask;

TASK_LAYOUT(DrillTrailTask, player);
void Field_SetupView(PlayerState *p);
typedef struct Channel {
    union {
        struct {
            u8 active;
            u8 type;
            u8 pad_02;
            u8 pad_03;
        } s;
        u32 raw;
    } hdr;
    u8 pad_04[4];
    s32 step[1];
    TaskWork work;
    PlayerState *player;
    struct Channel *prev;
    struct Channel *next;
} Channel;

TASK_LAYOUT(Channel, player);
s16 g_item_task_free;
Channel *g_item_task_head;
Channel *g_item_task_tail;
Channel g_item_tasks[6];
typedef void (*ChannelFunc)(Channel *);
void VsHud_DrawItemQueue(Channel *node);
typedef struct {
    char name[0x12];
    s16 x;
    s16 y;
    s16 clut;
} TimLoadEntry;

void Matrix_InitScratch(void);
void Game_ThreadMain(void);
void GameCommon_Reset(void);
typedef struct {
    u8 pad_00[0x94];
    u32 sr;
    u8 pad_98[0x28];
} ThreadCB;

void Tim_LoadAt(u32 *addr, TimPos *pos);
SprtPair g_logo_sprites[2];
void Background_InitSprites(void);
void Background_Draw(void);
extern Object g_objects[0x6A];
Object **g_object_free_top;
s16 g_object_free_count;
Object *g_object_free_list[0x6A];
s32 D_80179760;
typedef struct {
    u32 size;
    s16 x;
    s16 y;
    s16 w;
    s16 h;
    u16 data[1];
} TimPixel;

typedef struct {
    u16 pad_00;
    u16 mode;
    u16 w;
    u16 h;
    u16 data[1];
} RawImage;

void ColorDrill_DrawTrail(DrillTrailTask *task);
void ColorDrill_DrawRoulette(DropTask *task);
void ItemTask_End(u8 *task);
void ClutFade_StopAll(void);
void Thread_Exec(void (*func)(void));
void Logo_InitSprites(void);
void Object_UpdateAll(void);

void Item_DeathBlock();
void Item_NegaField();
void Item_SpinField();
void Item_DelFieldUp();
void Item_DelFieldDown();
void Item_MovFieldRight();
void Item_MovFieldLeft();
void Item_DelEven();
void Item_Field180();
void Item_Shotgun();
void Item_HardBlock();
void Item_LaserBlock();
void Item_RollRoll();
void Item_Transform();
void Item_FreeFall();
void Item_XRay();
void Item_ExchangeField();
void Item_PressField(PlayerTask *task);
void Item_ColorDrill(DropTask *task);
void Effect_Debris();
void Effect_ItemActivate();
void Effect_ItemCharge();
void Effect_ChallengerImpact();
void Effect_TriangleBurst();
void Effect_Ring();
void Effect_Firework();
void Effect_SecretGrade();
void Effect_Bravo();
void Effect_Combo();
void Effect_GradeUp();

void (*g_item_funcs[])(PlayerState *) = {
    (void *)0x0000000C, Item_DeathBlock, Item_NegaField, Item_SpinField, Item_DelFieldUp, Item_DelFieldDown,
    Item_MovFieldRight, Item_MovFieldLeft, Item_DelEven, Item_Field180, Item_Shotgun, Item_HardBlock,
    Item_LaserBlock, Item_RollRoll, Item_Transform, Item_FreeFall, Item_XRay, Item_ExchangeField,
    Item_PressField, Item_ColorDrill,
};

TimLoadEntry g_game_textures[] = {
    { "TIM/BLOK.TIM", 320, 0, 0x7E01 },
    { "TIM/SNOW.TIM", 320, 100, 0x2014 },
    { "TIM/SPIRAL.TIM", 320, 130, 0x2B94 },
    { "" },
};

s16 g_unused_ones[16] = { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 };

s16 g_unused_max[16] = {
    0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF,
    0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF,
};

void (*g_object_funcs[])(Object *obj) = {
    Effect_Debris, Effect_ItemActivate, Effect_ItemCharge, Effect_ChallengerImpact, Effect_TriangleBurst, Effect_Ring,
    Effect_Firework, Effect_SecretGrade, Effect_Bravo, Effect_Combo, Effect_GradeUp,
};

void Matrix_SetRotation(s16 x, s16 y, s16 z) {
    MATRIX m;
    SVECTOR r;

    r.vx = x;
    r.vy = y;
    r.vz = z;
    RotMatrix(&r, &m);
    SetRotMatrix(&m);
}

void Item_PressField(PlayerTask *task) {
    PlayerState *p = task->player;
    PlayerState *other = p->other;
    Wobble *w = &task->u.wobble;

    if (ItemTask_ShouldStop(task) != 0) {
        return;
    }

    switch (task->step) {
    case 0:
        Field_ClearItemBlocks(p);
        if (!(other->flags & 0x20) && p->active_item == 0 && Item_IsHelperActive(other) == 0) {
            p->active_item = 0x12;
            w->x = 100;
            w->y = 100;
            w->dir = -1;
            task->timer = 360;
            task->step_timer = 1;
            task->step++;
        }
        break;
    case 1:
        if (w->x == 100) {
            Sound_Play(0, 15, -1);
        }
        if (w->x == 50) {
            task->step++;
        } else {
            w->x--;
            w->y--;
            other->field_scale_x = w->x;
            other->field_scale_y = w->y;
        }
        break;
    case 2:
        if (--task->step_timer <= 0) {
            if (w->dir == -1 && w->x < 11) {
                w->dir = 1;
            }
            if (w->dir == 1 && w->x >= 50) {
                w->dir = -1;
            }
            w->x += w->dir;
            w->y += w->dir;
            other->field_scale_x = w->x;
            other->field_scale_y = w->y;
            task->step_timer = 1;
        }
        if (--task->timer <= 0) {
            Sound_Play(0, 13, -1);
            task->step++;
        }
        break;
    case 3:
        if (w->x == 100) {
            task->step++;
        } else {
            w->x++;
            w->y++;
            other->field_scale_x = w->x;
            other->field_scale_y = w->y;
        }
        break;
    case 4:
        p->active_item = 0;
        other->field_scale_y = 100;
        other->field_scale_x = 100;
        ItemTask_End(task);
        break;
    }
}

void Item_ColorDrill(DropTask *task) {
    PlayerState *p = task->player;
    PlayerState *other = p->other;
    DropWork *w = &task->u.work;
    Object *obj;
    s32 i;
    s32 x;
    s32 c;
    s16 cell;

    if (ItemTask_ShouldStop(task) != 0) {
        return;
    }

    switch (task->step) {
    case 0:
        Field_ClearItemBlocks(p);
        if (!(other->flags & 0x20) && p->active_item == 0 && Item_IsHelperActive(other) == 0) {
            p->active_item = 0x13;
            other->flags |= 0x2008;
            for (i = 0; i < 4; i++) {
                SetPolyFT4(&w->prim[i][0]);
                SetSemiTrans(&w->prim[i][0], 1);
                setRGB0(&w->prim[i][0], 0x80 - i * 24, 0x60 - i * 24, 0x60 - i * 24);
                setUV4(&w->prim[i][0], 0, 100, 19, 100, 0, 119, 19, 119);
                w->prim[i][0].tpage = 0x25;
                w->prim[i][0].clut = 0x2014;
                w->prim[i][1] = w->prim[i][0];
            }
            for (i = 0; i < 8; i++) {
                w->trail[i].x.l = 0x50000;
                w->trail[i].y.l = 0x15FFFF;
            }
            task->timer = 50;
            task->color = rand() % 7 + 2;
            task->count = 0;
            g_drill_color[other->index] = task->color;
            SetTile(&w->tile[0]);
            w->tile[0].w = 0x38;
            w->tile[0].h = 0x38;
            w->tile[1] = w->tile[0];
            c = task->color;
            w->tile[0].r0 = g_block_colors[c][0];
            w->tile[0].g0 = g_block_colors[c][1];
            w->tile[0].b0 = g_block_colors[c][2];
            w->tile[1].r0 = g_block_colors[c][0];
            w->tile[1].g0 = g_block_colors[c][1];
            w->tile[1].b0 = g_block_colors[c][2];
            task->step++;
        }
        break;
    case 1:
        if (--task->timer == 0) {
            task->timer = 0xEF;
            task->step++;
            Sound_Play(0, 6, -1);
            other->flags |= 0x1000;
        }
        break;
    case 2:
        if (g_mode_flags_latched & 0x100) {
            x = 0x3C;
            if (other->index != 0) {
                x = 0x104;
            }
        } else if (g_mode_flags_latched & 8) {
            x = 0x3C;
            if (other->index != 0) {
                x = 0x104;
            }
        } else {
            x = 0xA0;
        }
        Text_Print(x - 40, 100, "ROULETTE!!", 1);
        if (!(g_frame_count & 7)) {
            c = rand() % 7 + 2;
            w->tile[0].r0 = g_block_colors[c][0];
            w->tile[0].g0 = g_block_colors[c][1];
            w->tile[0].b0 = g_block_colors[c][2];
            w->tile[1].r0 = g_block_colors[c][0];
            w->tile[1].g0 = g_block_colors[c][1];
            w->tile[1].b0 = g_block_colors[c][2];
            task->color = c;
            g_drill_color[other->index] = task->color;
        }
        ColorDrill_DrawRoulette(task);
        if (g_pad_pressed[other->index] & 0x98) {
            task->timer = 1;
        }
        if (--task->timer == 0) {
            task->timer = 60;
            task->step++;
        }
        break;
    case 3:
        if ((task->timer & 7) >= 3) {
            other->flags |= 0x1000;
        } else {
            other->flags &= ~0x1000;
        }
        if (--task->timer == 0) {
            task->step++;
            other->flags |= 0x1000;
        }
        break;
    case 4:
        ColorDrill_DrawTrail(task);
        for (i = 7; i > 0; i--) {
            w->trail[i].x.l = w->trail[i - 1].x.l;
            w->trail[i].y.l = w->trail[i - 1].y.l;
        }
        if (other->field[w->trail[0].y.w.hi - 1][w->trail[0].x.w.hi] != 0) {
            task->sub = 10;
            task->timer = 20;
            task->step++;
        } else {
            w->trail[0].y.l -= 0x8000;
        }
        break;
    case 5:
        ColorDrill_DrawTrail(task);
        for (i = 7; i > 0; i--) {
            w->trail[i].x.l = w->trail[i - 1].x.l;
            w->trail[i].y.l = w->trail[i - 1].y.l;
        }
        switch (task->sub) {
        case 10:
            cell = other->field[w->trail[0].y.w.hi - 1][w->trail[0].x.w.hi];
            if ((cell & 0xF) != task->color && cell != 1) {
                if (cell == 0) {
                    goto fall;
                }
                w->trail[0].y.w.hi--;
                Sound_Play(0, 16, -1);
                obj = Object_Alloc();
                if (obj != NULL) {
                    obj->active = 1;
                    obj->type = 0;
                    obj->arg = 0;
                    obj->u.debris.row = w->trail[0].y.w.hi;
                    obj->u.debris.col = w->trail[0].x.w.hi;
                    if (other->flags & 0x20000000) {
                        obj->u.debris.cell = 1;
                    } else {
                        obj->u.debris.cell = other->field[w->trail[0].y.w.hi][w->trail[0].x.w.hi];
                    }
                    obj->owner = other;
                }
                other->field[w->trail[0].y.w.hi][w->trail[0].x.w.hi] = 0;
                task->count = 0;
            } else if (other->field[w->trail[0].y.w.hi - 1][w->trail[0].x.w.hi] == 0) {
            fall:
                w->trail[0].y.w.hi--;
                task->count = 0;
            } else {
                task->sub = task->timer;
            }
            break;
        case 20:
            if (other->field[w->trail[0].y.w.hi][w->trail[0].x.w.hi - 1] == 0) {
                w->trail[0].x.l -= 0x10000;
                task->sub = 10;
                task->timer = 20;
            } else if ((other->field[w->trail[0].y.w.hi][w->trail[0].x.w.hi - 1] & 0xF) != task->color &&
                       other->field[w->trail[0].y.w.hi][w->trail[0].x.w.hi - 1] != 1 &&
                       other->field[w->trail[0].y.w.hi][w->trail[0].x.w.hi - 1] != 0) {
                w->trail[0].x.l -= 0x10000;
                task->sub = 10;
                task->timer = 20;
                Sound_Play(0, 16, -1);
                obj = Object_Alloc();
                if (obj != NULL) {
                    obj->active = 1;
                    obj->type = 0;
                    obj->arg = 0;
                    obj->u.debris.row = w->trail[0].y.w.hi;
                    obj->u.debris.col = w->trail[0].x.w.hi;
                    if (other->flags & 0x20000000) {
                        obj->u.debris.cell = 1;
                    } else {
                        obj->u.debris.cell = other->field[w->trail[0].y.w.hi][w->trail[0].x.w.hi];
                    }
                    obj->owner = other;
                }
                other->field[w->trail[0].y.w.hi][w->trail[0].x.w.hi] = 0;
            } else if (++task->count == 2) {
                task->step = 99;
            } else {
                task->sub = 30;
            }
            break;
        case 30:
            if (other->field[w->trail[0].y.w.hi][w->trail[0].x.w.hi + 1] == 0) {
                w->trail[0].x.l += 0x10000;
                task->sub = 10;
                task->timer = 30;
            } else if ((other->field[w->trail[0].y.w.hi][w->trail[0].x.w.hi + 1] & 0xF) != task->color &&
                       other->field[w->trail[0].y.w.hi][w->trail[0].x.w.hi + 1] != 1 &&
                       other->field[w->trail[0].y.w.hi][w->trail[0].x.w.hi + 1] != 0) {
                w->trail[0].x.l += 0x10000;
                task->sub = 10;
                task->timer = 30;
                Sound_Play(0, 16, -1);
                obj = Object_Alloc();
                if (obj != NULL) {
                    obj->active = 1;
                    obj->type = 0;
                    obj->arg = 0;
                    obj->u.debris.row = w->trail[0].y.w.hi;
                    obj->u.debris.col = w->trail[0].x.w.hi;
                    if (other->flags & 0x20000000) {
                        obj->u.debris.cell = 1;
                    } else {
                        obj->u.debris.cell = other->field[w->trail[0].y.w.hi][w->trail[0].x.w.hi];
                    }
                    obj->owner = other;
                }
                other->field[w->trail[0].y.w.hi][w->trail[0].x.w.hi] = 0;
            } else if (++task->count == 2) {
                task->step = 99;
            } else {
                task->sub = 20;
            }
            break;
        }
        break;
    case 99:
        other->flags &= ~8;
        other->flags &= ~0x2000;
        other->flags &= ~0x1000;
        p->active_item = 0;
        ItemTask_End(task);
        break;
    }
}

void ColorDrill_DrawTrail(DrillTrailTask *task) {
    PlayerState *other;
    DrillTrailWork *work;
    SVECTOR *v;
    s32 i;
    s16 x;
    s16 y;

    other = task->player->other;
    work = &task->u.work;
    Field_SetupView(other);
    SetRotMatrix(&other->mat);
    SetTransMatrix(&other->mat);

    v = (SVECTOR *)HW_PTR(0x1F800000);
    for (i = 0; i < 4; i++) {
        x = (work->items[i].x - 6) * 14;
        y = work->items[i].y * 14;
        v[0].vz = 0;
        v[1].vz = 0;
        v[2].vz = 0;
        v[3].vz = 0;
        v[0].vx = x;
        v[0].vy = y;
        v[1].vx = x + 14;
        v[1].vy = y;
        v[2].vx = x;
        v[2].vy = y + 14;
        v[3].vx = x + 14;
        v[3].vy = y + 14;

        gte_ldv3(&v[0], &v[1], &v[2]);
        gte_rtpt();
        gte_ldv0(&v[3]);
        gte_stsxy3_ft4(&work->poly[i][g_db_index]);
        gte_rtps();
        gte_stsxy(&work->poly[i][g_db_index].x3);

        Ot_AddPrim(&g_db->ot[5], &work->poly[i][g_db_index]);
    }
}

void ColorDrill_DrawRoulette(DropTask *task) {
    PlayerState *other;
    DropWork *work;
    SVECTOR *v;

    other = task->player->other;
    work = &task->u.work;
    Field_SetupView(other);
    SetRotMatrix(&other->mat);
    SetTransMatrix(&other->mat);

    v = (SVECTOR *)HW_PTR(0x1F800000);
    v[0].vx = -28;
    v[0].vy = 140;
    v[0].vz = 0;
    v[1].vx = 28;
    v[1].vy = 84;
    v[1].vz = 0;

    gte_ldv0(&v[0]);
    gte_rtps();
    gte_ldv0(&v[1]);
    gte_stsxy(&work->tile[g_db_index].x0);
    gte_rtps();
    gte_stsxy(&v[0]);

    work->tile[g_db_index].w = v[0].vx - work->tile[g_db_index].x0;
    work->tile[g_db_index].h = v[0].vy - work->tile[g_db_index].y0;
    Ot_AddPrim(&g_db->ot[5], &work->tile[g_db_index]);
}

void ItemTask_UpdatePlayers(void) {
    s32 i;
    s32 state;

    if (g_mode_flags_latched & 8) {
        for (i = 0; i < 2; i++) {
            state = (s16)g_players[i].item_slot.item;
            if (state > 0 && state < 20) {
                g_item_funcs[state](&g_players[i]);
            }
        }
    }
}

void ItemTask_Init(void) {
    s32 i;

    g_item_task_free = 6;
    g_item_task_head = NULL;
    g_item_task_tail = NULL;
    for (i = 0; i < 6; i++) {
        g_item_tasks[i].hdr.raw = 0;
        *g_item_tasks[i].step = 0;
        memset(&g_item_tasks[i].work, 0, 0x100);
    }
}

Channel *ItemTask_Alloc(void) {
    s32 i;
    Channel *p;
    Channel *tail;

    if (g_item_task_free != 0) {
        p = g_item_tasks;
        for (i = 0; i < 6; i++, p++) {
            if (p->hdr.s.active == 0) {
                g_item_task_free--;
                if (g_item_task_head == NULL) {
                    g_item_task_tail = p;
                    g_item_task_head = p;
                    p->next = NULL;
                    p->prev = NULL;
                } else {
                    tail = g_item_task_tail;
                    g_item_task_tail = p;
                    p->next = tail->next;
                    tail->next = p;
                    p->prev = tail;
                }
                return p;
            }
        }
    }
    return NULL;
}

void ItemTask_End(u8 *task) {
    *task = 2;
}

void ItemTask_UpdateAll(void) {
    Channel *node;
    u8 type;

    if (g_item_task_head == NULL) {
        return;
    }

    node = g_item_task_head;
    do {
        if (node->hdr.s.active == 1) {
            type = node->hdr.s.type;
            if (type > 0 && type < 20) {
                ((ChannelFunc *)&g_item_funcs)[type](node);
            } else {
                node->hdr.s.active = 2;
            }
        } else {
            if (node->prev == NULL) {
                g_item_task_head = node->next;
            } else {
                node->prev->next = node->next;
            }
            if (node->next == NULL) {
                g_item_task_tail = node->prev;
            } else {
                node->next->prev = node->prev;
            }
            node->hdr.raw = 0;
            node->step[0] = 0;
            memset(&node->work, 0, sizeof(node->work));
            g_item_task_free++;
        }
        node = node->next;
    } while (node != NULL);

    if (g_item_task_head != NULL) {
        VsHud_DrawItemQueue(g_item_task_head);
    }
}

void Game_LoadTextures(void) {
    TimLoadEntry *p;
    RECT rect;

    p = g_game_textures;
    while (p->name[0] != 0) {
        if (File_Load((void *)RAM_PTR(0x801C9000), p->name) > 0) {
            Tim_Upload((void *)RAM_PTR(0x801C9000), p->x, p->y, p->clut);
        }
        p++;
    }

    rect.x = 0;
    rect.y = 0x1F8;
    rect.w = 0xB0;
    rect.h = 1;
    StoreImage(&rect, (u32 *)RAM_PTR(0x801DC000));
    rect.y++;
    LoadImage(&rect, (u32 *)RAM_PTR(0x801DC000));
    rect.y++;
    LoadImage(&rect, (u32 *)RAM_PTR(0x801DC000));
    rect.y++;
    LoadImage(&rect, (u32 *)RAM_PTR(0x801DC000));
    rect.y++;
    LoadImage(&rect, (u32 *)RAM_PTR(0x801DC000));
    rect.y++;
    LoadImage(&rect, (u32 *)RAM_PTR(0x801DC000));
}

void Game_StartThread(void) {
    Matrix_InitScratch();
    g_sys.attract = 0;
    g_sys.hud_hidden = 1;
    Thread_Wait(1);
    Thread_Exec(Game_ThreadMain);
    while (1) {
        Thread_Wait(1);
    }
}

void Game_LoadGraphics(void) {
    Game_LoadTextures();
    GameCommon_Reset();
}

void ClutFade_Reset(void) {
    ClutFade_StopAll();
}

s32 ClutFade_UpdateAll(void) {
    s16 i;
    s16 j;

    for (i = 0; i < 32; i++) {
        if (g_clut_fades[i].frames != 0) {
            for (j = 0; j < g_clut_fades[i].count; j++) {
                g_clut_fades[i].r[j] += g_clut_fades[i].dr[j];
                g_clut_fades[i].g[j] += g_clut_fades[i].dg[j];
                g_clut_fades[i].b[j] += g_clut_fades[i].db[j];
                g_clut_fades[i].clut[j] = ((g_clut_fades[i].r[j] & 0x7C00) >> 10) |
                                          ((g_clut_fades[i].g[j] & 0x7C00) >> 5) |
                                          (g_clut_fades[i].b[j] & 0x7C00);
                if (g_clut_fades[i].stp_mask & (1 << j)) {
                    g_clut_fades[i].clut[j] |= 0x8000;
                }
            }
            LoadImage(&g_clut_fades[i].rect, (u32 *)g_clut_fades[i].clut);
            g_clut_fades[i].frames--;
        }
    }
}

void ClutFade_Stop(s16 i) {
    g_clut_fades[i].frames = 0;
}

void ClutFade_StopAll(void) {
    s16 i;
    for (i = 0; i < 32; i++) {
        g_clut_fades[i].frames = 0;
    }
}

void Clut_LoadRow(u32 index, s16 x, u32 *data, s32 w) {
    RECT rect;
    index &= 0xFFFF;
    rect.x = x + (index & 0x3F) * 16;
    rect.y = index >> 6;
    rect.w = w;
    rect.h = 1;
    LoadImage(&rect, data);
}

s16 ClutFade_Start(u16 clut, s16 x_off, u16 *src, u16 *dst, s16 count, s16 frames) {
    s16 i;
    s16 j;
    ClutFade *p;

    if (count > 16) {
        count = 16;
    }
    for (i = 0; i < 32; i++) {
        if (g_clut_fades[i].frames == 0) {
            p = &g_clut_fades[i];
            p->rect.h = 1;
            p->rect.x = ((clut % 64) * 16) + x_off;
            p->rect.y = clut / 64;
            p->rect.w = count;
            p->stp_mask = 0;
            for (j = 0; j < count; j++) {
                if (src[j] == 0 || dst[j] == 0) {
                    p->r[j] = p->dr[j] = 0;
                    p->g[j] = p->dg[j] = 0;
                    p->b[j] = p->db[j] = 0;
                } else {
                    p->r[j] = (src[j] << 10) & 0x7C00;
                    p->g[j] = (src[j] << 5) & 0x7C00;
                    p->b[j] = src[j] & 0x7C00;
                    p->dr[j] = (((dst[j] << 10) & 0x7C00) - p->r[j]) / frames;
                    p->dg[j] = (((dst[j] << 5) & 0x7C00) - p->g[j]) / frames;
                    p->db[j] = ((dst[j] & 0x7C00) - p->b[j]) / frames;
                }
                if (dst[j] & 0x8000) {
                    p->stp_mask |= 1 << j;
                }
            }
            p->count = count;
            p->frames = frames;
            return i;
        }
    }
    return -1;
}

void Thread_InitAll(void) {
    ThreadCB *tcb = BIOS_TCB_TABLE;
    Thread *t = THREADS;
    s32 i;
    for (i = 0; i < 3; i++) {
        tcb++;
        t->flags = 0;
        t->stack = RAM_PTR(0x801FE400) + i * 0x800;
        t++;
        tcb->sr = 0x40000401;
    }
}

void Thread_Schedule(void) {
    for (g_cur_thread = (Process *)RAM_PTR(0x801F2000);
         g_cur_thread < (Process *)RAM_PTR(0x801F2000) + 3; g_cur_thread++) {
        switch ((u16)g_cur_thread->flags) {
        case 3:
            EnterCriticalSection();
            g_cur_thread->id = OpenTh(g_cur_thread->entry, (uptr)g_cur_thread->stack, g_cur_thread->stack_size);
            ExitCriticalSection();
        case 2:
            g_cur_thread->flags = 4;
            ChangeTh(g_cur_thread->id);
            break;
        }
    }
}

void Thread_Start(s32 i, void *func) {
    Thread *t = &THREADS[i];
    t->flags = 2;
    EnterCriticalSection();
    t->id = OpenTh(func, (uptr)t->stack, t->stack_size);
    ExitCriticalSection();
}

void Thread_Wait(s16 frames) {
    Process *p = g_cur_thread;
    p->timer = frames;
    p->flags = 1;
    ChangeTh(0xFF000000);
}

void Thread_Exit(void) {
    g_cur_thread->flags = 0;
    EnterCriticalSection();
    CloseTh(g_cur_thread->id);
    ExitCriticalSection();
    ChangeTh(0xFF000000);
}

void Thread_Stop(s32 i) {
    Thread *t = &THREADS[i];
    if (t->flags != 0) {
        t->flags = 0;
        EnterCriticalSection();
        CloseTh(t->id);
        ExitCriticalSection();
    }
}

void Thread_Exec(void (*func)(void)) {
    g_cur_thread->flags = 3;
    g_cur_thread->entry = func;
    EnterCriticalSection();
    CloseTh(g_cur_thread->id);
    ExitCriticalSection();
    ChangeTh(0xFF000000);
}

void Thread_Suspend(s32 i) {
    THREADS[i].flags |= 0x10;
}

void Thread_Resume(s32 i) {
    THREADS[i].flags &= ~0x10;
}

s32 Logo_Load(void) {
    TimPos pos;
    File_Load((void *)RAM_PTR(0x801C9000), "TIM/LOGOS.TIM");
    pos.px = 0x2C0;
    pos.py = 0x100;
    pos.cx = 0;
    pos.cy = 0x1E4;
    Tim_LoadAt((u32 *)RAM_PTR(0x801C9000), &pos);
    Logo_InitSprites();
    return 1;
}

void Logo_InitSprites(void) {
    s16 i;
    s16 j;
    s16 h;
    SprtPair *pair;
    SPRT *sp;

    for (i = 0; i < 2; i++) {
        pair = &g_logo_sprites[i];
        for (j = 0; j < 2; j++) {
            SetDrawTPage(&pair->tpage[j], 1, 0, GetTPage(1, 1, 0x2C0, 0x100));
            sp = &pair->sprt[j];
            SetSprt(sp);
            sp->clut = 0x7900;
            h = 0x40;
            if (j != 0) {
                h = 0x28;
            }
            sp->x0 = 0x20;
            sp->y0 = (0xF0 - h) >> 1;
            sp->w = 0x100;
            sp->h = h;
            sp->r0 = 0x80;
            sp->g0 = 0x80;
            sp->b0 = 0x80;
            sp->u0 = 0;
            sp->v0 = j * 64;
        }
    }
}

void Logo_Draw(s32 i) {
    SprtPair *p = &g_logo_sprites[g_db_index];

    Ot_AddPrim(&g_db->ot[0x80], &p->sprt[i]);
    Ot_AddPrim(&g_db->ot[0x80], &p->tpage[i]);
}

void Logo_LoadQSound(void) {
    s32 i;

    for (i = 0; i < 10; i++) {
        if (File_Load((void *)RAM_PTR(0x801C9000), "TIM/Q.TIM") >= 0) {
            break;
        }
    }
    Background_Upload((void *)RAM_PTR(0x801C9000));
    Background_InitSprites();
}

void Logo_DrawQSound(s32 i) {
    Background_Draw();
}

void Str_FromBits(char *buf, s32 value, s32 bits) {
    while (--bits >= 0) {
        if ((value >> bits) & 1) {
            *buf = 'O';
        } else {
            *buf = '-';
        }
        buf++;
    }
    *buf = 0;
}

void Str_FromInt(char *buf, s32 val, s32 len) {
    s32 neg;
    s32 i;

    neg = 0;
    if (val < 0) {
        val = -val;
        neg = 1;
    }
    buf[len] = 0;
    for (i = len - 1; i >= 0; i--) {
        if (i == len - 1 || val != 0) {
            buf[i] = val % 10 + '0';
        } else if (neg) {
            neg = 0;
            buf[i] = '-';
        } else {
            buf[i] = ' ';
        }
        val /= 10;
    }
}

void Str_FromIntZeroPad(char *buf, s32 val, s32 len) {
    s32 neg;
    s32 i;

    neg = 0;
    if (val < 0) {
        val = -val;
        neg = 1;
    }
    buf[len] = 0;
    for (i = len - 1; i >= 0; i--) {
        if (i == len - 1 || val != 0) {
            buf[i] = val % 10 + '0';
        } else if (neg) {
            neg = 0;
            buf[i] = '-';
        } else {
            buf[i] = '0';
        }
        val /= 10;
    }
}

void Str_FromHex(char *buf, u32 value, s32 len) {
    s32 i;
    s32 d;
    buf[len] = 0;
    for (i = len - 1; i >= 0; i--) {
        d = value % 16;
        if (d < 10) {
            buf[i] = d + '0';
        } else {
            buf[i] = d + 'A' - 10;
        }
        value /= 16;
    }
}

void Object_InitPool(void) {
    s32 i;
    u32 j;
    Object *p;
    u32 *q;

    for (i = 0; i < 0x6A; i++) {
        p = &g_objects[i];
        q = (u32 *)p;
        for (j = 0; j < sizeof(Object) / 4; j++) {
            *q++ = 0;
        }
    }
    p = &g_objects[0x69];
    g_object_free_top = &g_object_free_list[0x6A];
    for (i = 0; i < 0x6A; i++) {
        *--g_object_free_top = p--;
    }
    g_object_free_count = 0x6A;
}

Object *Object_Alloc(void) {
    if (g_object_free_count > 0) {
        g_object_free_count--;
        return *g_object_free_top++;
    }
    return NULL;
}

void Object_Free(s32 *p) {
    p[0] = 0;
    p[1] = 0;
    g_object_free_count++;
    *--g_object_free_top = (Object *)p;
}

void Object_UpdateAllStub1(void) {
    Object_UpdateAll();
}

void Object_UpdateAllStub2(void) {
    Object_UpdateAll();
}

void Object_UpdateAll(void) {
    Object *obj = g_objects;
    s32 i;

    for (i = 0; i < 0x6A; i++, obj++) {
        if (obj->active) {
            g_object_funcs[obj->type](obj);
        }
    }
}

u16 Tim_Upload(TimHeader *tim, s16 x, s16 y, u16 clut) {
    u16 tpage;
    u32 flags;
    s32 mode;
    s32 clut_size;
    TimPixel *pix;

    flags = tim->flags;
    clut_size = tim->clut_size;
    mode = flags & 3;
    pix = (TimPixel *)((u8 *)tim + (clut_size + 8));
    if (flags & 8) {
        switch (mode) {
        case 0:
            Clut_LoadRow(clut, 0, tim->clut_data, (clut_size - 12) / 2);
            tpage = LoadTPage(pix->data, 0, 0, x, y, pix->w * 4, pix->h);
            break;
        case 1:
            Clut_LoadRow(clut, 0, tim->clut_data, (clut_size - 12) / 2);
            tpage = LoadTPage(pix->data, 1, 0, x, y, pix->w * 2, pix->h);
            break;
        case 2:
        case 3:
            tpage = LoadTPage(pix->data, mode, 0, x, y, pix->w, pix->h);
            break;
        }
    }
    DrawSync(0);
    return tpage;
}

u16 Image_Upload(RawImage *img, s16 x, s16 y) {
    u16 ret = LoadTPage(img->data, img->mode, 0, x, y, img->w, img->h);
    DrawSync(0);
    return ret;
}

void Bg3D_ThreadMainStub(void) {
    s32 buf[10];

    do {
        if (!(g_mode_flags_latched & 0x40)) {
            goto next;
        }
    loop:
        do {
            Task_Yield();
        } while (g_mode_flags_latched & 0x40);
        for (;;) {
        next:
            do {
                Task_Yield();
            } while (g_mode_flags_latched & 1);
            if (g_mode_flags_latched & 0x40) {
                goto loop;
            }
        }
    } while (0);
}
