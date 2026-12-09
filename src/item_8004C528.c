#include "game.h"
#include "gtemac.h"

extern s32 D_8013E188[2];
void func_80057DC8(void);
s32 func_80057ABC(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7, s32 a8, s32 a9);
void func_800581A4(void *arg0, s32 arg1, s32 arg2);
void func_80057DE4(s32 arg0);
typedef struct {
    u8 active;
    u8 type;
    s16 timer;
    u8 pad_04[4];
    u8 step;
    u8 pad_09[0x403];
    PlayerState *player;
} PlayerTask;
void func_80019FD0(PlayerState *p);
s32 func_80049E64(PlayerTask *task);
s32 func_80049EE4(PlayerState *p);
void func_8004EDBC(PlayerTask *task);
typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    s16 x1, y1;
    s16 x2, y2;
    u32 pad;
} LINE_F3;
typedef struct {
    POLY_G4 poly[10];
    LINE_F3 line0[4];
    LINE_F3 line1[4];
    LINE_F3 trail[2][6];
    DR_TPAGE tpage[2];
    s16 col;
    s16 cursorX;
    s16 unk_35C;
    u8 unk_35E;
    u8 unk_35F;
    u8 unk_360;
    u8 unk_361;
} Work4C7D0;
typedef struct {
    u8 active;
    u8 type;
    s16 timer;
    s16 count;
    s16 wait;
    u8 step;
    u8 pad_09[3];
    Work4C7D0 work;
    u8 pad_36E[0x40C - 0xC - sizeof(Work4C7D0)];
    PlayerState *player;
} PlayerTask_2;
extern u32 *D_80179768;
void func_8003F114(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4);
void func_800589C0(LINE_F3 *p);
void func_80058A40(DR_TPAGE *p, s32 dfe, s32 dtd, s32 tpage);
void func_80060C3C(PlayerState *);
void func_80060CCC(PlayerState *);
typedef struct {
    u8 pad0[0x1C8];
    LINE_F3 line[4];
    u8 pad1[0x35A - 0x228];
    s16 cursorX;
} Work4D878;
void func_8004D878(Work4D878 *w, MATRIX *m);
void func_8004DAEC(POLY_G4 *poly, s16 amount);
s16 func_8004DB70(PlayerState *p);

char *D_80074914[] = {
    "\x82\x58\x8B\x89", "\x82\x57\x8B\x89", "\x82\x56\x8B\x89", "\x82\x55\x8B\x89", "\x82\x54\x8B\x89",
    "\x82\x53\x8B\x89", "\x82\x52\x8B\x89", "\x82\x51\x8B\x89", "\x82\x50\x8B\x89", "\x8F\x89\x92\x69",
    "\x93\xF1\x92\x69", "\x8E\x4F\x92\x69", "\x8E\x6C\x92\x69", "\x8C\xDC\x92\x69", "\x98\x5A\x92\x69",
    "\x8E\xB5\x92\x69", "\x94\xAA\x92\x69", "\x8B\xE3\x92\x69", "\x96\xBC\x90\x6C",
};

u8 D_80074960[5][12] = {
    { 0, 0, 0, 0, 0xC8, 0, 0, 0, 0, 0, 0xC8, 0 },
    { 0, 0xC8, 0, 0xFF, 0xFF, 0xFF, 0, 0xC8, 0, 0xFF, 0xFF, 0xFF },
    { 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { 0xFF, 0xFF, 0xFF, 0, 0xC8, 0, 0xFF, 0xFF, 0xFF, 0, 0xC8, 0 },
    { 0, 0xC8, 0, 0, 0, 0, 0, 0xC8, 0, 0, 0, 0 },
};

u8 D_8007499C[] = { 0, 0x0A, 0x0D, 0x0F, 0x12, 0, 0, 0 };

u8 D_800749A4[] = { 0x0A, 3, 2, 3 };

void func_8004C528(void) {
    s32 r;
    func_80057DC8();
    r = func_80057ABC(0x78, 0x9C, 0x60, 0x40, 0x3C0, 0x100, 0x3C0, 0x200, 0, 0x40);
    D_8013E188[1] = r;
    D_8013E188[0] = r;
}

void func_8004C590(void) {
    s32 sel[2];
    s32 i;

    for (i = 0; i < 2; i++) {
        sel[i] = D_80176938[i].grade;
        sel[i] = (sel[i] < 0) ? 0 : (sel[i] > 18) ? 18 : sel[i];
    }
    func_800581A4("%s %s", D_80074914[sel[0]], D_80074914[sel[1]]);
    func_80057DE4(-1);
}

void func_8004C634(PlayerTask *task) {
    PlayerState *p = task->player;
    PlayerState *other = p->other;
    Object *obj;

    if (func_80049E64(task) != 0) {
        return;
    }

    switch (task->step) {
    case 0:
        func_80019FD0(p);
        if (!(other->flags & 0x20) && p->unk_AB == 0 && func_80049EE4(other) == 0) {
            p->unk_AB = 11;
            obj = func_8004FDF4();
            if (obj != NULL) {
                obj->active = 1;
                obj->type = 2;
                obj->arg = other->unk_34;
                obj->unk_08 = 45;
            }
            other->flags |= 0x2008;
            task->timer = 60;
            task->step++;
        }
        break;
    case 1:
        task->timer--;
        if (task->timer == 0) {
            other->unk_9A = (other->unk_9A & 0xFF0F) | 0x20;
            task->step++;
        }
        break;
    case 2:
        other->flags |= 0x04000000;
        task->step++;
        break;
    case 3:
        other->flags &= ~0x2000;
        other->flags &= ~8;
        p->unk_AB = 0;
        func_8004EDBC(task);
        break;
    }
}

void func_8004C7D0(PlayerTask_2 *task) {
    PlayerState *p = task->player;
    PlayerState *other = p->other;
    Work4C7D0 *w = &task->work;
    s32 i;
    s32 buf;
    s32 z0;
    s32 z1;
    LINE_F3 *l0;
    LINE_F3 *l1;
    POLY_G4 *g;
    Object *obj;
    s32 x;
    s32 t;

    if (func_80049E64(task) != 0) {
        return;
    }

    switch (task->step) {
    case 0:
        func_80019FD0(p);
        if (!(other->flags & 0x20) && p->unk_AB == 0 && func_80049EE4(other) == 0) {
            p->unk_AB = 12;
            other->flags |= 0x2008;
            func_80058A40(&w->tpage[0], 0, 1, func_8005863C(1, 1, 0, 0) & 0xFFFF);
            func_80058A40(&w->tpage[1], 0, 1, func_8005863C(1, 1, 0, 0) & 0xFFFF);
            for (i = 0; i < 10; i++) {
                u8 *c = D_80074960[i % 5];
                g = &w->poly[i];
                func_800588E4(g);
                func_8005881C(g, 1);
                g->r0 = c[0];
                g->g0 = c[1];
                g->b0 = c[2];
                g->r1 = c[3];
                g->g1 = c[4];
                g->b1 = c[5];
                g->r2 = c[6];
                g->g2 = c[7];
                g->b2 = c[8];
                g->r3 = c[9];
                g->g3 = c[10];
                g->b3 = c[11];
            }
            for (i = 0; i < 4; i++) {
                func_800589C0(&w->line0[i]);
                setRGB0(&w->line0[i], 0x10, 0xFF, 0x10);
                func_800589C0(&w->line1[i]);
                setRGB0(&w->line1[i], 0xFF, 0xFF, 0x10);
            }
            for (buf = 0; buf < 2; buf++) {
                for (i = 0; i < 6; i++) {
                    func_800589C0(&w->trail[buf][i]);
                }
            }
            w->col = func_8004DB70(other);
            w->cursorX = w->col * 0xE - 0x46;
            w->unk_35C = 0x54;
            w->unk_35F = 0;
            w->unk_35E = 0;
            w->unk_361 = 0;
            w->unk_360 = 0;
            task->timer = 20;
            task->step++;
        }
        break;
    case 1:
        task->timer--;
        if (task->timer == 0) {
            task->timer = 30;
            task->count = 0;
            task->step++;
        }
        break;
    case 2:
        if (w->unk_35C > 0) {
            if (D_801C2120[other->unk_34] & 0x2000) {
                w->unk_360++;
                if ((u8)(w->unk_360 % 3) == 0) {
                    w->col++;
                }
                w->col = (w->col < 0) ? 0 : (w->col >= 10) ? 9 : w->col;
                w->cursorX = w->col * 0xE - 0x46;
            }
            if (D_801C2120[other->unk_34] & 0x8000) {
                w->unk_361++;
                if ((u8)(w->unk_361 % 3) == 0) {
                    w->col--;
                }
                w->col = (w->col < 0) ? 0 : (w->col >= 10) ? 9 : w->col;
                w->cursorX = w->col * 0xE - 0x46;
            }
        }
        func_8004D878(w, other);
        if (w->unk_35C > 0) {
            func_80060C3C(other);
            func_80060CCC(other);
            buf = D_80179770;
            D_80185BC8->vz = 5;
            D_80185BC8->vy = w->unk_35C + 0x134;
            D_80185BC8->vx = w->cursorX - w->unk_35C;
            l0 = &w->line0[buf * 2];
            l1 = &w->line0[buf * 2 + 1];
            gte_ldv0(D_80185BC8);
            gte_rtps();
            gte_stsxy(&l0->x1);
            D_80185BC8->vx += 0xE + w->unk_35C * 2;
            gte_ldv0(D_80185BC8);
            gte_rtps();
            gte_stsxy(&l0->x0);
            gte_stsxy(&l1->x0);
            gte_stszotz(&z0);
            D_80185BC8->vy -= 0xE + w->unk_35C * 2;
            gte_ldv0(D_80185BC8);
            gte_rtps();
            gte_stsxy(&l1->x1);
            D_80185BC8->vx = w->cursorX - w->unk_35C;
            gte_ldv0(D_80185BC8);
            gte_rtps();
            gte_stsxy(&l0->x2);
            gte_stsxy(&l1->x2);
            gte_stszotz(&z1);
            z1 = (z1 + z0) / 2;
            func_80058768(&D_80179768[z1 / 4 + 0x1C], l0);
            func_80058768(&D_80179768[z1 / 4 + 0x1C], l1);
            for (i = 0; i < w->unk_35E; i++) {
                setRGB0(&w->trail[buf][i * 2], 0x10, 0xA0, 0x10);
                setRGB0(&w->trail[buf][i * 2 + 1], 0x10, 0xA0, 0x10);
                func_80058768(&D_80179768[z1 / 4 + 0x1C], &w->trail[buf][i * 2]);
                func_80058768(&D_80179768[z1 / 4 + 0x1C], &w->trail[buf][i * 2 + 1]);
            }
        }
        if (w->unk_35C <= 0) {
            task->timer--;
            if (task->timer == 0) {
                task->timer = 0;
                task->count = 21;
                task->step++;
            }
        } else {
            task->count++;
            if ((task->count & 3) == 0) {
                w->unk_35C -= 4;
                if (w->unk_35C < 0) {
                    w->unk_35C = 0;
                }
                func_8003F028(0, 0x1A, -1);
                w->trail[0][w->unk_35F] = *l0;
                (&w->trail[0][w->unk_35F])[1] = *l1;
                w->trail[1][w->unk_35F] = *l0;
                (&w->trail[1][w->unk_35F])[1] = *l1;
                w->unk_35F = (w->unk_35F + 2) % 6;
                w->unk_35E = (w->unk_35E + 1) % 3;
            }
        }
        break;
    case 3:
        if (task->timer == 0) {
            func_8003F114(0, 0xE, -1, 0x64, 0);
        }
        func_80060C3C(other);
        func_80060CCC(other);
        buf = D_80179770;
        for (i = 0; i < 5; i++) {
            g = &w->poly[buf * 5 + i];
            D_80185BC8->vz = 5;
            t = w->col * 0xE;
            x = D_8007499C[i] + t - 0x4D;
            D_80185BC8->vy = 0x126;
            D_80185BC8->vx = x;
                gte_ldv0(D_80185BC8);
                gte_rtps();
                gte_stsxy(&g->x0);
                D_80185BC8->vx += D_800749A4[i];
                gte_ldv0(D_80185BC8);
                gte_rtps();
                gte_stsxy(&g->x1);
                gte_stszotz(&z0);
                D_80185BC8->vy -= task->timer * 0xE;
                gte_ldv0(D_80185BC8);
                gte_rtps();
                gte_stsxy(&g->x3);
                D_80185BC8->vx = x;
            gte_ldv0(D_80185BC8);
            gte_rtps();
            gte_stsxy(&g->x2);
            gte_stszotz(&z1);
            z1 = (z1 + z0) / 2;
            func_80058768(&D_80179768[z1 / 4 + 0x1C], g);
        }
        func_80058768(&D_80179768[z1 / 4 + 0x1C], &w->tpage[buf]);
        i = task->count;
        if (i >= 2) {
            task->count--;
        }
        if (other->field[i][w->col + 1] != 0) {
            obj = func_8004FDF4();
            if (obj != NULL) {
                obj->active = 1;
                obj->type = 0;
                obj->arg = 0;
                obj->unk_08 = i;
                obj->unk_0A = w->col + 1;
                obj->unk_0C = other->field[i][w->col + 1];
                obj->owner = other;
            }
            other->field[i][w->col + 1] = 0;
            func_8003F028(0, 2, -1);
        }
        task->timer++;
        if (task->timer >= 21) {
            task->timer = 15;
            task->count = 30;
            task->step++;
        }
        break;
    case 4:
        if (task->timer != 0) {
            task->timer--;
        }
        func_80060C3C(other);
        func_80060CCC(other);
        buf = D_80179770;
        for (i = 0; i < 5; i++) {
            g = &w->poly[buf * 5 + i];
            if (task->timer <= 0) {
                func_8004DAEC(g, 0x10);
            }
            D_80185BC8->vz = 5;
            t = w->col * 0xE;
            x = D_8007499C[i] + t - 0x4D;
            D_80185BC8->vy = 0x126;
            D_80185BC8->vx = x;
            gte_ldv0(D_80185BC8);
            gte_rtps();
            gte_stsxy(&g->x0);
            D_80185BC8->vx += D_800749A4[i];
            gte_ldv0(D_80185BC8);
            gte_rtps();
            gte_stsxy(&g->x1);
            gte_stszotz(&z0);
            D_80185BC8->vy -= 0x118;
            gte_ldv0(D_80185BC8);
            gte_rtps();
            gte_stsxy(&g->x3);
            D_80185BC8->vx = x;
            gte_ldv0(D_80185BC8);
            gte_rtps();
            gte_stsxy(&g->x2);
            gte_stszotz(&z1);
            z1 = (z1 + z0) / 2;
            func_80058768(&D_80179768[z1 / 4 + 0x1C], g);
        }
        func_80058768(&D_80179768[z1 / 4 + 0x1C], &w->tpage[buf]);
        if (task->timer <= 0) {
            task->count--;
            if (task->count == 0) {
                task->timer = 50;
                task->step++;
            }
        }
        break;
    case 5:
        task->timer--;
        if (task->timer == 0) {
            task->step++;
        }
        break;
    case 6:
        for (i = 0; i < 3; i++) {
            other->unk_88[i] = 0;
            other->unk_78[i] = 0;
            other->unk_90[i] = 0;
            other->unk_80[i] = 0;
        }
        other->flags &= ~8;
        other->flags &= ~0x2000;
        p->unk_AB = 0;
        func_8004EDBC(task);
        break;
    }
}

void func_8004D878(Work4D878 *w, MATRIX *m) {
    LINE_F3 *l0;
    LINE_F3 *l1;
    s32 z0;
    s32 z1;
    s32 buf;

    func_80060C3C(m);
    func_80060CCC(m);
    buf = D_80179770;
    l0 = &w->line[buf * 2];
    l1 = &w->line[buf * 2 + 1];
    D_80185BC8->vz = 5;
    D_80185BC8->vy = 0x134;
    D_80185BC8->vx = w->cursorX;
    gte_ldv0(D_80185BC8);
    gte_rtps();
    gte_stsxy(&l0->x1);
    D_80185BC8->vx += 0xE;
    gte_ldv0(D_80185BC8);
    gte_rtps();
    gte_stsxy(&l0->x0);
    gte_stsxy(&l1->x0);
    gte_stszotz(&z0);
    D_80185BC8->vy -= 0xE;
    gte_ldv0(D_80185BC8);
    gte_rtps();
    gte_stsxy(&l1->x1);
    D_80185BC8->vx = w->cursorX;
    gte_ldv0(D_80185BC8);
    gte_rtps();
    gte_stsxy(&l0->x2);
    gte_stsxy(&l1->x2);
    gte_stszotz(&z1);
    z1 = (z1 + z0) / 2;
    if (buf != 0) {
        l0->r0 = 0xFF;
        l0->g0 = 0xFF;
        l0->b0 = 0;
        l1->r0 = 0xFF;
        l1->g0 = 0xFF;
        l1->b0 = 0;
    } else {
        l0->r0 = 0;
        l0->g0 = 0xFF;
        l0->b0 = 0;
        l1->r0 = 0;
        l1->g0 = 0xFF;
        l1->b0 = 0;
    }
    func_80058768(&D_80179768[z1 / 4 + 0x1C], l0);
    func_80058768(&D_80179768[z1 / 4 + 0x1C], l1);
}

void func_8004DAEC(POLY_G4 *poly, s16 amount) {
    u8 *colors[4];
    u8 *c;
    s32 i;
    s32 j;
    s32 v;

    colors[0] = &poly->r0;
    colors[1] = &poly->r1;
    colors[2] = &poly->r2;
    colors[3] = &poly->r3;
    for (i = 0; i < 4; i++) {
        c = colors[i];
        for (j = 0; j < 3; j++) {
            v = *c;
            if (v >= amount) {
                v -= amount;
            }
            *c++ = v;
        }
    }
}

s16 func_8004DB70(PlayerState *p) {
    if ((p->unk_9C & 0xF) == 2 && ((s16)p->unk_9E == 1 || (s16)p->unk_9E == 3)) {
        return p->x.w.hi + 1;
    }
    return p->x.w.hi;
}
