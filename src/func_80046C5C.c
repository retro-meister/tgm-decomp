#include "game.h"

#define setRGB0(p, _r0, _g0, _b0) \
    (p)->r0 = (_r0), (p)->g0 = (_g0), (p)->b0 = (_b0)
#define setRGB1(p, _r1, _g1, _b1) \
    (p)->r1 = (_r1), (p)->g1 = (_g1), (p)->b1 = (_b1)
#define setRGB2(p, _r2, _g2, _b2) \
    (p)->r2 = (_r2), (p)->g2 = (_g2), (p)->b2 = (_b2)
#define setRGB3(p, _r3, _g3, _b3) \
    (p)->r3 = (_r3), (p)->g3 = (_g3), (p)->b3 = (_b3)

#define SP_T (*(s32 *)0x1F800008)
#define SP_RECT ((RECT *)0x1F800010)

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
    Wipe w;
    u8 pad_58[0x3B4];
    PlayerState *player;
} PlayerTask;

void func_80019FD0(PlayerState *p);
void func_80049BEC(PlayerState *p, POLY_G4 *poly);
s32 func_80049E64(PlayerTask *task);
s32 func_80049F24(PlayerState *p);
s32 func_80049FD8(PlayerState *p);
void func_8004EDBC(PlayerTask *task);

void func_80046C5C(PlayerTask *task) {
    PlayerState *p = task->player;
    PlayerState *other = p->other;
    Wipe *w = &task->w;
    POLY_G4 *g;
    s32 i;
    s32 k;
    s32 empty;
    s32 row;

    if (func_80049E64(task) != 0) {
        return;
    }

    switch (task->step) {
    case 0:
        w->hit = 0;
        task->step++;
        break;
    case 1:
        func_80019FD0(p);
        if (!(p->flags & 0x20) && p->unk_AB == 0) {
            if (func_80049FD8(other)) {
                w->hit = 1;
            }
            if (func_80049F24(other)) {
                p->flags |= 0x2000000;
            } else {
                p->unk_AB = 8;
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
        if (p->unk_25 == 100) {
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
            p->unk_AB = 0;
            func_8004EDBC(task);
            p->flags &= ~8;
            break;
        }
        g = &w->g4[0];
        func_800588E4(g);
        func_8005881C(g, 1);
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
        SP_T = D_80179770;
        func_80049BEC(p, &w->g4[SP_T]);
        if ((++task->timer & 7) == 0) {
            func_8003F028(0, 5, -1);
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
            func_8003F028(0, 3, -1);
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
        p->unk_AB = 0;
        w->hit = 0;
        func_8004EDBC(task);
        break;
    }
}
