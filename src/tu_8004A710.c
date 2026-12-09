#include "game.h"

typedef struct {
    SPRT_8 unk_0000[128];
    SPRT_8 unk_0800[768];
    SPRT unk_3800[512];
} TextBuf;
extern u32 *D_80179768;
extern TextBuf D_801797B0[2];
extern DR_TPAGE D_80172808[2];
extern DR_TPAGE D_80177488[2];
extern DR_TPAGE D_80179370[2];
extern u16 D_801C3958[2];
extern u16 D_801C5BB4[2];
extern u16 D_801C5C9C[2];
void func_8005018C(u32 *ot, void *prim);
extern u16 D_801C3994;
extern u16 D_801859F8[16];
extern u16 D_801C3960[16];
u16 func_80058678(s32 x, s32 y);
void func_8005890C(SPRT_8 *p);
void func_80058844(void *p, s32 abe);
void func_80058A40(DR_TPAGE *p, s32 dfe, s32 dtd, u16 tpage);
typedef struct {
    u8 active;
    u8 type;
    s16 timer;
    s16 unk_04;
    u8 pad_06[2];
    u8 step;
    u8 pad_09[0x403];
    PlayerState *player;
} PlayerTask;
void func_80019FD0(PlayerState *p);
s32 func_80049E64(PlayerTask *task);
s32 func_80049EE4(PlayerState *p);
void func_8004EDBC(PlayerTask *task);
typedef struct {
    u8 active;
    u8 type;
    s16 timer;
    s16 count;
    u8 pad_06[2];
    u8 step;
    u8 pad_09[0x403];
    PlayerState *player;
} PlayerTask_2;
typedef struct {
    s16 cell[22][12];
} FieldCopy;
typedef struct {
    FieldCopy save;
    s16 list[22];
    s16 num;
} FieldWork;
typedef struct {
    u8 active;
    u8 type;
    s16 timer;
    s16 wait;
    u8 pad_06[2];
    u8 step;
    u8 pad_09[3];
    FieldWork work;
    u8 pad_24A[0x1C2];
    PlayerState *player;
} PlayerTask_3;
void func_80055EEC(void *dst, s32 val, s32 len);
#define SP_COL (*(s32 *)0x1F800004)

void func_8004A710(void) {
    s32 n;
    SPRT_8 *sp8;
    SPRT *sp;
    u32 *ot1;
    u32 *ot2;

    sp8 = D_801797B0[D_80179770].unk_0000;
    n = D_801C3958[D_80179770];
    ot1 = &D_80179768[0x420];
    ot2 = &D_80179768[0x1F];
    while (n-- > 0) {
        func_8005018C(ot1, sp8++);
    }
    func_8005018C(ot1, &D_80172808[D_80179770]);

    n = D_801C5BB4[D_80179770];
    sp8 = D_801797B0[D_80179770].unk_0800;
    while (n-- > 0) {
        func_8005018C(ot2, sp8++);
    }
    func_8005018C(ot2, &D_80177488[D_80179770]);

    n = D_801C5C9C[D_80179770];
    sp = D_801797B0[D_80179770].unk_3800;
    while (n-- > 0) {
        func_8005018C(ot2, sp++);
    }
    func_8005018C(ot2, &D_80179370[D_80179770]);

    D_801C3958[D_80179770] = 0;
    D_801C5BB4[D_80179770] = 0;
    D_801C5C9C[D_80179770] = 0;
}

void func_8004A8E0(void) {
    s32 i;
    SPRT_8 *p0;
    SPRT_8 *p1;
    SPRT *s0;
    SPRT *s1;

    D_801C5C9C[0] = D_801C5C9C[1] = 0;
    D_801C5BB4[0] = D_801C5BB4[1] = 0;
    D_801C3958[0] = D_801C3958[1] = 0;
    D_801C3994 = 15;
    for (i = 0; i < 16; i++) {
        D_801859F8[i] = func_80058678(0x3E0, i);
    }
    for (i = 0; i < 16; i++) {
        if (i == 8 || i == 15) {
            D_801C3960[i] = func_80058678(0x3E0, i == 8 ? 16 : 17);
        } else {
            D_801C3960[i] = func_80058678(0x3E0, i);
        }
    }
    p0 = D_801797B0[0].unk_0000;
    p1 = D_801797B0[1].unk_0000;
    for (i = 0; i < 128; i++, p0++, p1++) {
        func_8005890C(p0);
        func_8005890C(p1);
        func_80058844(p0, 1);
        func_80058844(p1, 1);
        p0->r0 = p0->g0 = p0->b0 = p1->r0 = p1->g0 = p1->b0 = 0x80;
    }
    func_80058A40(&D_80172808[0], 0, 1, D_801C3994);
    func_80058A40(&D_80172808[1], 0, 1, D_801C3994);
    p0 = D_801797B0[0].unk_0800;
    p1 = D_801797B0[1].unk_0800;
    for (i = 0; i < 768; i++, p0++, p1++) {
        func_8005890C(p0);
        func_8005890C(p1);
        func_80058844(p0, 1);
        func_80058844(p1, 1);
        p0->r0 = p0->g0 = p0->b0 = p1->r0 = p1->g0 = p1->b0 = 0x80;
    }
    func_80058A40(&D_80177488[0], 0, 1, D_801C3994);
    func_80058A40(&D_80177488[1], 0, 1, D_801C3994);
    s0 = D_801797B0[0].unk_3800;
    s1 = D_801797B0[1].unk_3800;
    for (i = 0; i < 512; i++, s0++, s1++) {
        func_80058934(s0);
        func_80058934(s1);
        func_80058844(s0, 1);
        func_80058844(s1, 1);
        s0->w = s0->h = s1->w = s1->h = 12;
        s0->r0 = s0->g0 = s0->b0 = s1->r0 = s1->g0 = s1->b0 = 0x80;
    }
    func_80058A40(&D_80179370[0], 0, 1, D_801C3994);
    func_80058A40(&D_80179370[1], 0, 1, D_801C3994);
}

void func_8004AC00(s16 x, s16 y, u8 *str, s32 color) {
    s16 cx;
    s16 cy;
    u8 col;
    u8 code;
    SPRT_8 *sp;

    cx = x;
    cy = y;
    col = color;
    sp = &D_801797B0[D_80179770].unk_0000[D_801C3958[D_80179770]];
    code = 0x75;
    {
        s16 sx = x;

        if (color & 0x80) {
            col = color & 0x7F;
            code = 0x77;
        }

        while (*str != 0) {
            if (*str == '\n') {
                cx = sx;
                cy += 8;
                str++;
            } else {
                if (*str != ' ') {
                    sp->x0 = cx;
                    sp->y0 = cy;
                    sp->u0 = ((u32)*str << 28) >> 25;
                    sp->v0 = (*str >> 4) * 8;
                    sp->code = code;
                    sp->clut = D_801859F8[col];
                    sp++;
                    D_801C3958[D_80179770]++;
                }
                str++;
                cx += 8;
            }
        }
    }
}

void func_8004AD28(s16 x, s16 y, u8 *str, s32 color) {
    s16 cx;
    s16 cy;
    s16 sx;
    u8 col;
    u8 code;
    SPRT_8 *sp;

    cx = x;
    cy = y;
    col = color;
    code = 0x75;
    sp = &D_801797B0[D_80179770].unk_0800[D_801C5BB4[D_80179770]];
    sx = x;
    if (color & 0x80) {
        col = color & 0x7F;
        code = 0x77;
    }

    while (*str != 0) {
        if (*str == '\n') {
            cx = sx;
            cy += 8;
        } else {
            if (*str != ' ') {
                sp->x0 = cx;
                sp->y0 = cy;
                sp->u0 = ((u32)*str << 28) >> 25;
                sp->v0 = (*str >> 4) * 8;
                sp->code = code;
                sp->clut = D_801859F8[col];
                D_801C5BB4[D_80179770]++;
                sp++;
            }
            if (*str == ' ') {
                cx += 6;
            } else {
                cx += 8;
            }
        }
        str++;
    }
}

void func_8004AE68(s16 x, s16 y, u8 *str, s32 color) {
    s16 cx;
    s16 cy;
    s16 sx;
    u8 col;
    u8 code;
    SPRT *sp;

    cx = x;
    cy = y;
    col = color;
    code = 0x65;
    sp = &D_801797B0[D_80179770].unk_3800[D_801C5C9C[D_80179770]];
    sx = x;
    if (color & 0x80) {
        col = color & 0x7F;
        code = 0x67;
    }

    while (*str != 0) {
        if (*str == '\n') {
            cx = sx;
            cy += 12;
            str++;
        } else {
            if (*str != ' ') {
                sp->x0 = cx;
                sp->y0 = cy;
                sp->u0 = ((*str - 0x20) & 0xF) * 12;
                sp->v0 = ((*str - 0x20) / 16) * 12 + 0x40;
                sp->code = code;
                sp->clut = D_801C3960[col];
                sp++;
                D_801C5C9C[D_80179770]++;
            }
            str++;
            cx += 9;
        }
    }
}

void func_8004AFC8(PlayerTask *task) {
    PlayerState *p = task->player;
    PlayerState *other = p->other;
    s32 i;
    s32 acc;

    if (func_80049E64(task) != 0) {
        return;
    }

    switch (task->step) {
    case 0:
        func_80019FD0(p);
        if (!(other->flags & 0x20) && p->unk_AB == 0 && func_80049EE4(other) == 0) {
            p->unk_AB = 3;
            task->timer = 323;
            task->unk_04 = 0;
            task->step++;
        }
        break;
    case 1:
        if (task->timer == 0) {
            task->timer = 50;
            task->step++;
            break;
        }
        if (task->timer < 301) {
            acc = 0;
            for (i = task->timer; i != 0; i--) {
                acc += i << 14;
            }
            if (p->unk_34 != 0) {
                acc = -acc;
            }
            other->unk_78[1] = acc >> 16;
        }
        task->timer--;
        break;
    case 2:
        task->timer--;
        if (task->timer == 0) {
            task->step++;
        }
        break;
    case 3:
        p->unk_AB = 0;
        for (i = 0; i < 3; i++) {
            other->unk_88[i] = 0;
            other->unk_78[i] = 0;
            other->unk_90[i] = 0;
            other->unk_80[i] = 0;
        }
        func_8004EDBC(task);
        break;
    }
}

void func_8004B188(PlayerTask_2 *task) {
    PlayerState *p = task->player;
    PlayerState *other = p->other;
    s32 i;
    s32 j;

    if (func_80049E64(task) != 0) {
        return;
    }

    switch (task->step) {
    case 0:
        func_80019FD0(p);
        if (!(other->flags & 0x20) && p->unk_AB == 0 && func_80049EE4(other) == 0) {
            p->unk_AB = 0x10;
            other->flags |= 0x10000;
            task->timer = 300;
            task->count = 0;
            task->step++;
        }
        break;
    case 1:
        if (--task->timer > 0) {
            for (i = 1; i < 21; i++) {
                for (j = 1; j < 11; j++) {
                    if (other->field[i][j] & 0xF) {
                        if ((s16)(task->count % 60) / 2 == j / 2) {
                            other->field[i][j] &= ~0x200;
                        } else {
                            other->field[i][j] |= 0x200;
                        }
                    }
                }
            }
            if ((s16)(task->count % 60) == 0) {
                func_8003F028(0, 0x11, -1);
            }
            task->count++;
        } else {
            task->step++;
        }
        break;
    case 2:
        for (i = 1; i < 21; i++) {
            for (j = 1; j < 11; j++) {
                if (other->field[i][j] & 0xF) {
                    other->field[i][j] &= ~0x200;
                }
            }
        }
        task->step++;
        break;
    case 3:
        p->unk_AB = 0;
        other->flags &= ~0x10000;
        func_8004EDBC(task);
        break;
    }
}

void func_8004B43C(PlayerTask_3 *task) {
    PlayerState *p = task->player;
    PlayerState *other = p->other;
    FieldWork *w = &task->work;
    Object *obj;
    s16 i;
    s16 k;

    if (func_80049E64(task) != 0) {
        return;
    }

    switch (task->step) {
    case 0:
        func_80019FD0(p);
        if (!(other->flags & 0x20) && p->unk_AB == 0 && func_80049EE4(other) == 0) {
            p->unk_AB = 10;
            other->flags |= 0x2008;
            task->timer = 0;
            task->wait = 50;
            task->step++;
        }
        break;
    case 1:
        if (--task->wait == 0) {
            w->num = 0;
            task->step++;
        }
        break;
    case 2:
        *(FieldCopy *)w = *(FieldCopy *)other->field;
        func_80055EEC(w->list, 0, sizeof(w->list));
        for (i = 1; i < 21; i++) {
            do {
                SP_COL = (func_80055F1C() & 0xF) + 1;
            } while (SP_COL > 10);
            if (other->field[i][SP_COL] != 0) {
                w->list[i] = SP_COL;
                w->num++;
            }
        }
        task->step++;
        break;
    case 3:
        for (i = 1; i < 21; i++) {
            if (w->list[i] != 0) {
                other->field[i][w->list[i]] = (task->timer & 1) ? 3 : 7;
            }
        }
        if (++task->timer >= 30) {
            *(FieldCopy *)other->field = w->save;
            task->timer = 0;
            func_8003F028(0, 0x1C, -1);
            task->step++;
        }
        break;
    case 4:
        if (++task->timer >= 21) {
            task->timer = 50;
            task->step++;
            other->unk_80[1] = 0;
            break;
        }
        other->unk_80[1] = (task->timer & 2) ? 3 : -3;
        k = w->list[task->timer];
        if (k != 0) {
            obj = func_8004FDF4();
            if (obj != NULL) {
                obj->active = 1;
                obj->type = 0;
                obj->arg = 0;
                obj->unk_08 = task->timer;
                obj->unk_0A = k;
                obj->unk_0C = other->field[task->timer][k];
                obj->owner = other;
            }
            other->field[task->timer][k] = 0;
            if (task->wait == 0) {
                task->wait++;
            }
        }
        if (task->wait != 0) {
            if (++task->wait >= 6) {
                task->wait = 0;
            }
        }
        break;
    case 5:
        if (--task->timer == 0) {
            task->step++;
        }
        break;
    case 6:
        other->flags &= ~8;
        other->flags &= ~0x2000;
        p->unk_AB = 0;
        func_8004EDBC(task);
        break;
    }
}
