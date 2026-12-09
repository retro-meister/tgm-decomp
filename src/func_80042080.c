#include "game.h"
#include "gtemac.h"

typedef struct {
    POLY_F4 f4[4];
    s16 count;
    s16 top;
    s16 hit;
} Flash;

typedef struct {
    u8 active;
    u8 type;
    s16 timer;
    s16 count;
    s16 col;
    u8 step;
    u8 pad_09[3];
    Flash w;
    u8 pad_74[0x398];
    PlayerState *player;
} PlayerTask;

extern u32 *D_80179768;

void func_80019FD0(PlayerState *p);
s32 func_80049E64(PlayerTask *task);
s32 func_80049F24(PlayerState *p);
s32 func_80049FD8(PlayerState *p);
void func_8004EDBC(PlayerTask *task);
void func_800589C0(POLY_F4 *p);
void func_80060C3C(PlayerState *p);
void func_80060CCC(PlayerState *p);

void func_80042080(PlayerTask *task) {
    PlayerState *p = task->player;
    PlayerState *other = p->other;
    Flash *w = &task->w;
    POLY_F4 *f;
    POLY_F4 *f2;
    s32 i;
    s32 k;
    s32 z0;
    s32 z1;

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
                p->unk_AB = 4;
                p->flags |= 0x2000;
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
            p->flags |= 8;
            task->step++;
        }
        break;
    case 3:
        p->flags &= ~0x2000000;
        w->count = 0;
        for (i = 1; i < 21; i++) {
            for (k = 1; k < 11; k++) {
                if (p->field[i][k] & 0xF) {
                    w->count = i;
                }
            }
        }
        w->top = w->count / 2;
        w->count -= w->top;
        w->top++;
        task->count = 60;
        task->col = 1;
        for (k = 1; k < 11; k++) {
            p->field[21][k] = 0;
        }
        if (w->count <= 0) {
            task->step = 7;
            break;
        }
        for (i = 0; i < 4; i++) {
            func_800589C0(&w->f4[i]);
            if (i & 1) {
                w->f4[i].r0 = 250;
                w->f4[i].g0 = 250;
                w->f4[i].b0 = 250;
            } else {
                w->f4[i].r0 = 0;
                w->f4[i].g0 = 0;
                w->f4[i].b0 = 250;
            }
        }
        task->step++;
        break;
    case 4:
        func_80060C3C(p);
        func_80060CCC(p);
        D_80185BC8 += 0;
        k = D_80179770;
        D_80185BC8->vz = 5;
        D_80185BC8->vy = w->top * 14;
        D_80185BC8->vx = -70;
        gte_ldv0(D_80185BC8);
        gte_rtps();
        f = &w->f4[k];
        gte_stsxy(&f->x0);
        f2 = &w->f4[k + 2];
        gte_stsxy(&f2->x2);
        gte_stszotz(&z0);
        D_80185BC8->vx = 70;
        gte_ldv0(D_80185BC8);
        gte_rtps();
        gte_stsxy(&f->x1);
        D_80185BC8->vy += w->count * 14;
        gte_ldv0(D_80185BC8);
        gte_rtps();
        gte_stsxy(&f->x2);
        gte_stsxy(&f2->x0);
        gte_stszotz(&z1);
        D_80185BC8->vx = -70;
        gte_ldv0(D_80185BC8);
        gte_rtps();
        gte_stsxy(&f2->x1);
        z1 = (z1 + z0) / 2;
        func_80058768(&D_80179768[z1 / 4 + 0x1C], f);
        func_80058768(&D_80179768[z1 / 4 + 0x1C], f2);
        if (task->count < 40 && (task->count & 1)) {
            if (task->col == 1) {
                func_8003F028(0, 16, -1);
            }
            z0 = task->col;
            for (k = w->top + w->count - 1; k >= w->top; k--) {
                if ((u32)(z0 - 1) < 10 && (p->field[k][z0] & 0xF)) {
                    p->field[k][z0] = (p->field[k][z0] & ~0xF0) | 0x10;
                }
                if ((u32)(z0 - 4) < 10 && (p->field[k][z0 - 3] & 0xF)) {
                    p->field[k][z0 - 3] = 0;
                }
                if (k & 1) {
                    z0--;
                }
            }
            task->col++;
        }
        if (--task->count < -19) {
            task->step++;
        }
        break;
    case 5:
        task->step++;
        for (i = w->count; i != 0; i--) {
            for (k = 1; k < 11; k++) {
                p->field[i + w->top - 1][k] = 0;
            }
        }
        task->timer = 50;
        break;
    case 6:
        if (--task->timer == 0) {
            task->step++;
        }
        break;
    case 7:
        p->flags &= ~8;
        w->hit = 0;
        p->unk_AB = 0;
        func_8004EDBC(task);
        break;
    }
}
