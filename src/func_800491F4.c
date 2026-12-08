#include "game.h"

#define setRGB0(p, _r0, _g0, _b0) \
    (p)->r0 = (_r0), (p)->g0 = (_g0), (p)->b0 = (_b0)
#define setRGB1(p, _r1, _g1, _b1) \
    (p)->r1 = (_r1), (p)->g1 = (_g1), (p)->b1 = (_b1)
#define setRGB2(p, _r2, _g2, _b2) \
    (p)->r2 = (_r2), (p)->g2 = (_g2), (p)->b2 = (_b2)
#define setRGB3(p, _r3, _g3, _b3) \
    (p)->r3 = (_r3), (p)->g3 = (_g3), (p)->b3 = (_b3)

#define SP_I (*(s32 *)0x1F800000)
#define SP_T (*(s32 *)0x1F800008)
#define SP_RECT ((RECT *)0x1F800010)

typedef struct {
    POLY_G4 g4[2][2];
    s32 frame;
    s16 x0;
    s16 x1;
} Wipe;

typedef struct {
    u8 active;
    u8 type;
    s16 timer;
    s16 count;
    u8 pad_06[2];
    u8 step;
    u8 pad_09[3];
    Wipe w;
    u8 pad_A4[0x368];
    PlayerState *player;
} PlayerTask;

void func_80019FD0(PlayerState *p);
void func_80049BEC(PlayerState *p, POLY_G4 *poly);
s32 func_80049E64(PlayerTask *task);
s32 func_80049EE4(PlayerState *p);
s32 func_80049F24(PlayerState *p);
void func_8004EDBC(PlayerTask *task);

void func_800491F4(PlayerTask *task) {
    PlayerState *p = task->player;
    PlayerState *other = p->other;
    Wipe *w = &task->w;
    s32 i;
    s32 k;

    if (func_80049E64(task) != 0) {
        return;
    }

    switch (task->step) {
    case 0:
        func_80019FD0(p);
        if (!(other->flags & 0x20) && p->unk_AB == 0 && func_80049EE4(other) == 0 && func_80049F24(other) == 0) {
            p->unk_AB = 0x11;
            for (i = 0; i < 2; i++) {
                func_800588E4(&w->g4[0][i]);
                func_8005881C(&w->g4[0][i], 1);
                setRGB0(&w->g4[0][i], 0, 0, 0);
                setRGB1(&w->g4[0][i], 0xF0, 0xF0, 0xF0);
                setRGB2(&w->g4[0][i], 0, 0, 0);
                setRGB3(&w->g4[0][i], 0xF0, 0xF0, 0xF0);
                w->g4[1][i] = w->g4[0][i];
            }
            task->count = 1;
            w->x0 = -70;
            w->frame = 0;
            w->x1 = -56;
            other->flags |= 0x2000;
            p->flags |= 8;
            other->flags |= 8;
            p->flags |= 0x2000;
            task->timer = 50;
            task->step++;
        }
        break;
    case 1:
        if (--task->timer == 0) {
            task->step++;
            func_8003F028(0, 6, -1);
        }
        break;
    case 2:
        if (w->frame++ & 1) {
            for (SP_I = 1; SP_I < 21; SP_I++) {
                SP_T = other->field[SP_I][task->count];
                if (!(SP_T & 0x100)) {
                    other->field[SP_I][task->count] = p->field[SP_I][task->count];
                }
                p->field[SP_I][task->count] = SP_T & ~0x100;
            }
            task->count++;
        }
        SP_RECT[0].w = 10;
        SP_RECT[0].x = w->x0;
        SP_RECT[0].y = 0x126;
        SP_RECT[1].w = 10;
        SP_RECT[1].x = w->x1;
        SP_RECT[1].y = 0x126;
        SP_RECT[2].w = 10;
        SP_RECT[2].x = w->x0;
        SP_RECT[2].y = 0xE;
        SP_RECT[3].w = 10;
        SP_RECT[3].x = w->x1;
        SP_RECT[3].y = 0xE;
        SP_T = D_80179770;
        func_80049BEC(p, &w->g4[SP_T][0]);
        func_80049BEC(other, &w->g4[SP_T][1]);
        w->x0 += 7;
        w->x1 += 7;
        for (k = 1; k < 11; k++) {
            other->field[21][k] = 0;
            p->field[21][k] = 0;
        }
        if (task->count == 11) {
            task->timer = 50;
            task->step++;
        }
        break;
    case 3:
        if (--task->timer == 0) {
            p->flags &= ~8;
            other->flags &= ~8;
            other->flags &= ~0x2000;
            p->unk_AB = 0;
            func_8004EDBC(task);
        }
        break;
    }
}
