#include "game.h"

#define SP_T (*(s32 *)HW_PTR(0x1F800008))
#define SP_RECT ((RECT *)HW_PTR(0x1F800010))

typedef struct {
    POLY_G4 g4[2];
    s16 count;
    s16 hit;
} Wipe;

typedef struct {
    u8 active;
    u8 type;
    s16 timer;
    u8 pad_04[4];
    u8 step;
    u8 pad_09[3];
    union {
        Wipe w;
        TaskWork pad;
    } u;
    PlayerState *player;
} PlayerTask;

TASK_LAYOUT(PlayerTask, player);

void Field_ClearItemBlocks(PlayerState *p);
s32 ItemTask_ShouldStop(PlayerTask *task);
s32 Item_IsAttackActive(PlayerState *p);
s32 Item_IsViewAttackActive(PlayerState *p);
void ItemTask_End(PlayerTask *task);

void Item_DelEven(PlayerTask *task) {
    PlayerState *p = task->player;
    PlayerState *other = p->other;
    Wipe *w = &task->u.w;
    POLY_G4 *g;
    s32 i;
    s32 k;
    s32 empty;
    s32 row;

    if (ItemTask_ShouldStop(task) != 0) {
        return;
    }

    switch (task->step) {
    case 0:
        w->hit = 0;
        task->step++;
        break;
    case 1:
        Field_ClearItemBlocks(p);
        if (!(p->flags & 0x20) && p->active_item == 0) {
            if (Item_IsViewAttackActive(other)) {
                w->hit = 1;
            }
            if (Item_IsAttackActive(other)) {
                p->flags |= 0x2000000;
            } else {
                p->active_item = 8;
                if (w->hit == 0) {
                    p->flags |= 8;
                    task->step += 2;
                } else {
                    task->step++;
                }
            }
        }
        break;
    case 2:
        if (p->phase == 100) {
            p->flags |= 0x2008;
            task->step++;
        }
        break;
    case 3:
        p->flags &= ~0x2000000;
        row = 1;
        w->count = 21;
        while (row) {
            if (--w->count == 1) {
                break;
            }
            for (k = 1; k < 11; k++) {
                if (p->field[w->count][k] != 0) {
                    row = 0;
                }
            }
        }
        for (k = 1; k < 11; k++) {
            p->field[21][k] = 0;
        }
        if (w->count < 2) {
            p->active_item = 0;
            ItemTask_End(task);
            p->flags &= ~8;
            break;
        }
        g = &w->g4[0];
        SetPolyG4(g);
        SetSemiTrans(g, 1);
        setRGB0(g, 0xF0, 0xF0, 0xF0);
        setRGB1(g, 0xF0, 0xF0, 0xF0);
        setRGB2(g, 0, 0, 0);
        setRGB3(g, 0, 0, 0);
        w->g4[1] = w->g4[0];
        task->timer = 0;
        task->step++;
        break;
    case 4:
        row = w->count;
        SP_RECT[0].w = 10;
        SP_RECT[0].x = -70;
        SP_RECT[1].w = 10;
        SP_RECT[1].x = 70;
        SP_RECT[2].w = 10;
        SP_RECT[2].x = -70;
        SP_RECT[3].w = 10;
        SP_RECT[3].x = 70;
        SP_RECT[0].y = (row + 1) * 14;
        SP_RECT[1].y = (row + 1) * 14;
        SP_RECT[2].y = row * 14;
        SP_RECT[3].y = row * 14;
        SP_T = g_db_index;
        Item_ProjectQuad(&p->mat, &w->g4[SP_T]);
        if ((++task->timer & 7) == 0) {
            Sound_Play(0, 5, -1);
            for (k = 1; k < 11; k++) {
                if (p->field[row][k] != 0) {
                    p->field[row][k] = 0;
                }
            }
            row -= 2;
            if (row <= 0) {
                task->timer = 30;
                task->step++;
            }
            w->count = row;
        }
        break;
    case 5:
        if (--task->timer == 0) {
            task->step++;
            Sound_Play(0, 3, -1);
        }
        break;
    case 6:
        task->step++;
        row = w->count;
        i = 1;
        if (row == 0) {
            for (row = 2; i != 10; row++, i++) {
                for (k = 1; k < 11; k++) {
                    p->field[row][k] = p->field[row + i][k];
                    p->field[row + i][k] = 0;
                }
            }
        } else {
            for (row = 1; i != 11; row++, i++) {
                for (k = 1; k < 11; k++) {
                    p->field[row][k] = p->field[row + i][k];
                    p->field[row + i][k] = 0;
                }
            }
        }
        task->timer = 50;
        break;
    case 7:
        if (--task->timer == 0) {
            task->step++;
        }
        break;
    case 8:
        p->flags &= ~8;
        p->active_item = 0;
        w->hit = 0;
        ItemTask_End(task);
        break;
    }
}
