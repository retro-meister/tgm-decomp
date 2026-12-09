#include "game.h"

#define setRGB0(p, _r0, _g0, _b0) \
    (p)->r0 = _r0, (p)->g0 = _g0, (p)->b0 = _b0

#define setUV4(p, _u0, _v0, _u1, _v1, _u2, _v2, _u3, _v3) \
    (p)->u0 = (_u0), (p)->v0 = (_v0), (p)->u1 = (_u1), (p)->v1 = (_v1), \
    (p)->u2 = (_u2), (p)->v2 = (_v2), (p)->u3 = (_u3), (p)->v3 = (_v3)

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
    u8 unk_01;
    s16 timer;
    s16 color;
    s16 count;
    u8 step;
    u8 sub;
    u8 pad_0A[2];
    DropWork work;
    u8 pad_1AC[0x260];
    PlayerState *player;
} DropTask;

extern u8 D_801859B8[];
extern u8 D_8007A0C8[][3];
extern char D_800704E8[];
extern u16 D_8017976C;

void func_80019FD0(PlayerState *p);
s32 func_80049E64(DropTask *task);
s32 func_80049EE4(PlayerState *p);
void func_8004AD28(s32 x, s32 y, char *str, s32 color);
void func_8004E908(DropTask *task);
void func_8004EAC8(DropTask *task);
void func_8004EDBC(DropTask *task);
void func_80058984(TILE *p);

void func_8004DE74(DropTask *task) {
    PlayerState *p = task->player;
    PlayerState *other = p->other;
    DropWork *w = &task->work;
    Object *obj;
    s32 i;
    s32 x;
    s32 c;
    s16 cell;

    if (func_80049E64(task) != 0) {
        return;
    }

    switch (task->step) {
    case 0:
        func_80019FD0(p);
        if (!(other->flags & 0x20) && p->unk_AB == 0 && func_80049EE4(other) == 0) {
            p->unk_AB = 0x13;
            other->flags |= 0x2008;
            for (i = 0; i < 4; i++) {
                func_800588D0(&w->prim[i][0]);
                func_8005881C(&w->prim[i][0], 1);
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
            task->color = func_80055F1C() % 7 + 2;
            task->count = 0;
            D_801859B8[other->unk_34] = task->color;
            func_80058984(&w->tile[0]);
            w->tile[0].w = 0x38;
            w->tile[0].h = 0x38;
            w->tile[1] = w->tile[0];
            c = task->color;
            w->tile[0].r0 = D_8007A0C8[c][0];
            w->tile[0].g0 = D_8007A0C8[c][1];
            w->tile[0].b0 = D_8007A0C8[c][2];
            w->tile[1].r0 = D_8007A0C8[c][0];
            w->tile[1].g0 = D_8007A0C8[c][1];
            w->tile[1].b0 = D_8007A0C8[c][2];
            task->step++;
        }
        break;
    case 1:
        if (--task->timer == 0) {
            task->timer = 0xEF;
            task->step++;
            func_8003F028(0, 6, -1);
            other->flags |= 0x1000;
        }
        break;
    case 2:
        if (D_801C1208 & 0x100) {
            x = 0x3C;
            if (other->unk_34 != 0) {
                x = 0x104;
            }
        } else if (D_801C1208 & 8) {
            x = 0x3C;
            if (other->unk_34 != 0) {
                x = 0x104;
            }
        } else {
            x = 0xA0;
        }
        func_8004AD28(x - 40, 100, D_800704E8, 1);
        if (!(D_8017976C & 7)) {
            c = func_80055F1C() % 7 + 2;
            w->tile[0].r0 = D_8007A0C8[c][0];
            w->tile[0].g0 = D_8007A0C8[c][1];
            w->tile[0].b0 = D_8007A0C8[c][2];
            w->tile[1].r0 = D_8007A0C8[c][0];
            w->tile[1].g0 = D_8007A0C8[c][1];
            w->tile[1].b0 = D_8007A0C8[c][2];
            task->color = c;
            D_801859B8[other->unk_34] = task->color;
        }
        func_8004EAC8(task);
        if (D_801C2120[other->unk_34] & 0x98) {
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
        func_8004E908(task);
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
        func_8004E908(task);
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
                func_8003F028(0, 16, -1);
                obj = func_8004FDF4();
                if (obj != NULL) {
                    obj->active = 1;
                    obj->type = 0;
                    obj->arg = 0;
                    obj->unk_08 = w->trail[0].y.w.hi;
                    obj->unk_0A = w->trail[0].x.w.hi;
                    if (other->flags & 0x20000000) {
                        obj->unk_0C = 1;
                    } else {
                        obj->unk_0C = other->field[w->trail[0].y.w.hi][w->trail[0].x.w.hi];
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
                func_8003F028(0, 16, -1);
                obj = func_8004FDF4();
                if (obj != NULL) {
                    obj->active = 1;
                    obj->type = 0;
                    obj->arg = 0;
                    obj->unk_08 = w->trail[0].y.w.hi;
                    obj->unk_0A = w->trail[0].x.w.hi;
                    if (other->flags & 0x20000000) {
                        obj->unk_0C = 1;
                    } else {
                        obj->unk_0C = other->field[w->trail[0].y.w.hi][w->trail[0].x.w.hi];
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
                func_8003F028(0, 16, -1);
                obj = func_8004FDF4();
                if (obj != NULL) {
                    obj->active = 1;
                    obj->type = 0;
                    obj->arg = 0;
                    obj->unk_08 = w->trail[0].y.w.hi;
                    obj->unk_0A = w->trail[0].x.w.hi;
                    if (other->flags & 0x20000000) {
                        obj->unk_0C = 1;
                    } else {
                        obj->unk_0C = other->field[w->trail[0].y.w.hi][w->trail[0].x.w.hi];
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
        p->unk_AB = 0;
        func_8004EDBC(task);
        break;
    }
}
