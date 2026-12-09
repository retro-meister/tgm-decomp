#include "game.h"
#include "psyq.h"
#include "gtemac.h"

MATRIX *func_8006138C(SVECTOR *r, MATRIX *m);
void func_80060C3C(MATRIX *);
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
    Wobble wobble;
    u8 pad_12[0x3FA];
    PlayerState *player;
} PlayerTask;
void func_80019FD0(PlayerState *p);
s32 func_80049E64(PlayerTask *);
s32 func_80049EE4(PlayerState *p);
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
extern u16 D_8017976C;
void func_8004AD28(s32 x, s32 y, char *str, s32 color);
void func_80058984(TILE *p);
typedef struct {
    s16 unk_00;
    s16 x;
    s16 unk_04;
    s16 y;
    u8 pad_08[8];
} Unk8004E908Item;
typedef struct {
    Unk8004E908Item items[4];
    POLY_FT4 poly[4][2];
} Unk8004E908Work;
typedef struct {
    u8 pad_00[0x0C];
    Unk8004E908Work work;
    u8 pad_18C[0x280];
    PlayerState *player;
} Unk8004E908Task;
extern u32 *D_80179768;
void func_80015BCC(PlayerState *p);
void func_8005018C(u32 *, void *);
void func_80060CCC(PlayerState *p);
typedef struct {
    u8 pad_00[0x180];
    TILE tile[2];
} Unk8004EAC8Work;
typedef struct {
    u8 pad_00[0x0C];
    Unk8004EAC8Work work;
    u8 pad_1AC[0x260];
    PlayerState *player;
} Unk8004EAC8Task;
typedef struct {
    u32 hdr;
    u8 pad_04[4];
    u32 unk_08[1];
    u8 work[0x400];
    u8 pad_40C[0xC];
} Channel;
extern s16 D_801C42C4;
extern s32 D_801722F8;
extern s32 D_801C0060;
extern Channel D_801C42D0[6];
void func_80055EEC(void *dst, s32 c, s32 n);
typedef struct Channel_2 {
    u8 active;
    u8 pad_01[0x40F];
    struct Channel_2 *prev;
    struct Channel_2 *next;
} Channel_2;
typedef struct Channel_3 {
    union {
        struct {
            u8 active;
            u8 type;
            u8 unk_02;
            u8 unk_03;
        } s;
        u32 raw;
    } hdr;
    u8 pad_04[4];
    s32 unk_08;
    u8 work[0x400];
    u8 pad_40C[4];
    struct Channel_3 *prev;
    struct Channel_3 *next;
} Channel_3;
typedef void (*ChannelFunc)(Channel_3 *);
void func_80048F08(Channel_3 *node);
typedef struct {
    char name[0x12];
    s16 unk_12;
    s16 unk_14;
    s16 unk_16;
} TimLoadEntry;
void func_80031558(void);
void func_8001A9E4(void);
void func_8003AB60(void);
typedef struct {
    RECT rect;
    u32 unk_08;
    u16 clut[16];
    u32 stp_mask;
    u16 r[16];
    s16 dr[16];
    u16 g[16];
    s16 dg[16];
    u16 b[16];
    s16 db[16];
    s16 count;
    s16 frames;
} ClutFade;
typedef struct {
    RECT rect;
    u32 unk_08;
    u16 clut[16];
    u32 stp_mask;
    s16 r[16];
    s16 dr[16];
    s16 g[16];
    s16 dg[16];
    s16 b[16];
    s16 db[16];
    s16 count;
    s16 frames;
} ClutFade_2;
typedef struct {
    u8 pad_00[0x94];
    u32 sr;
    u8 pad_98[0x28];
} ThreadCB;
typedef struct {
    u16 unk_00;
    s16 unk_02;
    s32 unk_04;
    u32 unk_08;
    s32 unk_0C;
    s32 unk_10;
    u8 pad_14[0x34];
    u16 state[8];
    u16 unk_58;
    u16 unk_5A;
    u8 pad_5C[0x24];
} Process_2;
s32 func_80055C9C(s32, u32, s32);
void func_80055CBC(u32 arg0);
void func_80055CCC(void);
void func_80055CDC(void);
void func_80029D44(u32 *addr, TimPos *pos);
extern SprtPair D_801793F8[2];
void func_80058A40(DR_TPAGE *p, s32 dfe, s32 dtd, s32 tpage);
void func_80040BBC(void *dst);
void func_800404B4(void);
void func_800406E0(void);
typedef struct {
    u32 data[0x233];
} PoolEntry;
extern PoolEntry D_80185BE0[0x6A];
extern PoolEntry **D_80176890;
extern PoolEntry *D_80179760[];
extern s16 D_801795AC;
typedef struct {
    u32 id;
    u32 flags;
    u32 clut_size;
    u16 clut_x;
    u16 clut_y;
    u16 clut_w;
    u16 clut_h;
    u16 clut_data[1];
} TimHeader;
typedef struct {
    u32 size;
    s16 x;
    s16 y;
    s16 w;
    s16 h;
    u16 data[1];
} TimPixel;
u16 func_8005747C(void *, s32, s32, s32, s32, s32, s32);
void func_80059098(s32 mode);
typedef struct {
    u16 unk_00;
    u16 unk_02;
    u16 unk_04;
    u16 unk_06;
    u16 data[1];
} Unk80050090;
void func_8005186C(void);

void func_8004E908(Unk8004E908Task *task);
void func_8004EAC8(Unk8004EAC8Task *task);
void func_8004EDBC(u8 *arg0);
void func_8004F294(void);
void func_8004F724(s16 arg0);
void func_8004F808(s32 arg0);
void func_8004F90C(void);
void func_8004FEA0(void);

void func_8004C370();
void func_80049680();
void func_8004AFC8();
void func_80042080();
void func_8004387C();
void func_8004A018();
void func_8004A390();
void func_80046C5C();
void func_800471BC();
void func_8004B43C();
void func_8004C634();
void func_8004C7D0();
void func_8004BC98();
void func_8004B97C();
void func_80043FA8();
void func_8004B188();
void func_800491F4();
void func_8004DBFC(PlayerTask *task);
void func_8004DE74(DropTask *task);
void func_80031C40();
void func_8003AB88();
void func_8003B078();
void func_8003B6B4();
void func_8003C168();
void func_8003C768();
void func_8003D0F0();
void func_8003DCDC();
void func_8003E028();
void func_8003E330();
void func_8003E86C();

void (*D_800749A8[])(PlayerState *) = {
    (void *)0x0000000C, func_8004C370, func_80049680, func_8004AFC8, func_80042080, func_8004387C,
    func_8004A018, func_8004A390, func_80046C5C, func_800471BC, func_8004B43C, func_8004C634,
    func_8004C7D0, func_8004BC98, func_8004B97C, func_80043FA8, func_8004B188, func_800491F4,
    func_8004DBFC, func_8004DE74,
};

TimLoadEntry D_800749F8[] = {
    { { 84, 73, 77, 47, 66, 76, 79, 75, 46, 84, 73, 77, 0, 0, 0, 0, 0, 0 }, 320, 0, 32257 },
    { { 84, 73, 77, 47, 83, 78, 79, 87, 46, 84, 73, 77, 0, 0, 0, 0, 0, 0 }, 320, 100, 8212 },
    { { 84, 73, 77, 47, 83, 80, 73, 82, 65, 76, 46, 84, 73, 77, 0, 0, 0, 0 }, 320, 130, 11156 },
    { { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }, 0, 0, 0 },
    { { 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0 }, 1, 1, 1 },
    { { 1, 0, 1, 0, 1, 0, 1, 0, -1, 127, -1, 127, -1, 127, -1, 127, -1, 127 }, 32767, 32767, 32767 },
};

s32 D_80074A88[] = { 2147450879, 2147450879, 2147450879, 2147450879 };

void (*D_80074A98[])(Object *obj) = {
    func_80031C40, func_8003AB88, func_8003B078, func_8003B6B4, func_8003C168, func_8003C768,
    func_8003D0F0, func_8003DCDC, func_8003E028, func_8003E330, func_8003E86C,
};

void func_8004DBC4(s16 x, s16 y, s16 z) {
    MATRIX m;
    SVECTOR r;

    r.vx = x;
    r.vy = y;
    r.vz = z;
    func_8006138C(&r, &m);
    func_80060C3C(&m);
}

void func_8004DBFC(PlayerTask *task) {
    PlayerState *p = task->player;
    PlayerState *other = p->other;
    Wobble *w = &task->wobble;

    if (func_80049E64(task) != 0) {
        return;
    }

    switch (task->step) {
    case 0:
        func_80019FD0(p);
        if (!(other->flags & 0x20) && p->unk_AB == 0 && func_80049EE4(other) == 0) {
            p->unk_AB = 0x12;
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
            func_8003F028(0, 15, -1);
        }
        if (w->x == 50) {
            task->step++;
        } else {
            w->x--;
            w->y--;
            other->unk_5A4 = w->x;
            other->unk_5A6 = w->y;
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
            other->unk_5A4 = w->x;
            other->unk_5A6 = w->y;
            task->step_timer = 1;
        }
        if (--task->timer <= 0) {
            func_8003F028(0, 13, -1);
            task->step++;
        }
        break;
    case 3:
        if (w->x == 100) {
            task->step++;
        } else {
            w->x++;
            w->y++;
            other->unk_5A4 = w->x;
            other->unk_5A6 = w->y;
        }
        break;
    case 4:
        p->unk_AB = 0;
        other->unk_5A6 = 100;
        other->unk_5A4 = 100;
        func_8004EDBC(task);
        break;
    }
}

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
        func_8004AD28(x - 40, 100, "ROULETTE!!", 1);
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

void func_8004E908(Unk8004E908Task *task) {
    PlayerState *other;
    Unk8004E908Work *work;
    SVECTOR *v;
    s32 i;
    s16 x;
    s16 y;

    other = task->player->other;
    work = &task->work;
    func_80015BCC(other);
    func_80060C3C(other);
    func_80060CCC(other);

    v = (SVECTOR *)0x1F800000;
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
        gte_stsxy3_ft4(&work->poly[i][D_80179770]);
        gte_rtps();
        gte_stsxy(&work->poly[i][D_80179770].x3);

        func_8005018C(&D_80179768[0x21], &work->poly[i][D_80179770]);
    }
}

void func_8004EAC8(Unk8004EAC8Task *task) {
    PlayerState *other;
    Unk8004EAC8Work *work;
    SVECTOR *v;

    other = task->player->other;
    work = &task->work;
    func_80015BCC(other);
    func_80060C3C(other);
    func_80060CCC(other);

    v = (SVECTOR *)0x1F800000;
    v[0].vx = -28;
    v[0].vy = 140;
    v[0].vz = 0;
    v[1].vx = 28;
    v[1].vy = 84;
    v[1].vz = 0;

    gte_ldv0(&v[0]);
    gte_rtps();
    gte_ldv0(&v[1]);
    gte_stsxy(&work->tile[D_80179770].x0);
    gte_rtps();
    gte_stsxy(&v[0]);

    work->tile[D_80179770].w = v[0].vx - work->tile[D_80179770].x0;
    work->tile[D_80179770].h = v[0].vy - work->tile[D_80179770].y0;
    func_8005018C((*(u8 * *)&D_80179768) + 0x84, &work->tile[D_80179770]);
}

void func_8004EBEC(void) {
    s32 i;
    s32 state;

    if (D_801C1208 & 8) {
        for (i = 0; i < 2; i++) {
            state = D_80176938[i].state;
            if (state > 0 && state < 20) {
                D_800749A8[state](&D_80176938[i]);
            }
        }
    }
}

void func_8004EC7C(void) {
    s32 i;

    D_801C42C4 = 6;
    D_801722F8 = 0;
    D_801C0060 = 0;
    for (i = 0; i < 6; i++) {
        D_801C42D0[i].hdr = 0;
        *D_801C42D0[i].unk_08 = 0;
        func_80055EEC(D_801C42D0[i].work, 0, 0x100);
    }
}

Channel_2 *func_8004ED18(void) {
    s32 i;
    Channel_2 *p;
    Channel_2 *tail;

    if (D_801C42C4 != 0) {
        p = (*(Channel_2 (*)[6])&D_801C42D0);
        for (i = 0; i < 6; i++, p++) {
            if (p->active == 0) {
                D_801C42C4--;
                if ((*(Channel_2 * *)&D_801722F8) == NULL) {
                    (*(Channel_2 * *)&D_801C0060) = p;
                    (*(Channel_2 * *)&D_801722F8) = p;
                    p->next = NULL;
                    p->prev = NULL;
                } else {
                    tail = (*(Channel_2 * *)&D_801C0060);
                    (*(Channel_2 * *)&D_801C0060) = p;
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

void func_8004EDBC(u8 *arg0) {
    *arg0 = 2;
}

void func_8004EDC8(void) {
    Channel_3 *node;
    u8 type;

    if ((*(Channel_3 * *)&D_801722F8) == NULL) {
        return;
    }

    node = (*(Channel_3 * *)&D_801722F8);
    do {
        if (node->hdr.s.active == 1) {
            type = node->hdr.s.type;
            if (type > 0 && type < 20) {
                ((ChannelFunc *)&D_800749A8)[type](node);
            } else {
                node->hdr.s.active = 2;
            }
        } else {
            if (node->prev == NULL) {
                (*(Channel_3 * *)&D_801722F8) = node->next;
            } else {
                node->prev->next = node->next;
            }
            if (node->next == NULL) {
                (*(Channel_3 * *)&D_801C0060) = node->prev;
            } else {
                node->next->prev = node->prev;
            }
            node->hdr.raw = 0;
            node->unk_08 = 0;
            func_80055EEC(node->work, 0, 0x400);
            (*(u16 *)&D_801C42C4)++;
        }
        node = node->next;
    } while (node != NULL);

    if ((*(Channel_3 * *)&D_801722F8) != NULL) {
        func_80048F08((*(Channel_3 * *)&D_801722F8));
    }
}

void func_8004EF04(void) {
    TimLoadEntry *p;
    RECT rect;

    p = D_800749F8;
    while (p->name[0] != 0) {
        if (func_8003F4F4((void *)0x801C9000, p->name) > 0) {
            func_8004FF24((void *)0x801C9000, p->unk_12, p->unk_14, p->unk_16);
        }
        p++;
    }

    rect.x = 0;
    rect.y = 0x1F8;
    rect.w = 0xB0;
    rect.h = 1;
    StoreImage(&rect, (u32 *)0x801DC000);
    rect.y++;
    LoadImage(&rect, (u32 *)0x801DC000);
    rect.y++;
    LoadImage(&rect, (u32 *)0x801DC000);
    rect.y++;
    LoadImage(&rect, (u32 *)0x801DC000);
    rect.y++;
    LoadImage(&rect, (u32 *)0x801DC000);
    rect.y++;
    LoadImage(&rect, (u32 *)0x801DC000);
}

void func_8004F038(void) {
    func_80031558();
    D_801C0068.unk_03 = 0;
    D_801C0068.unk_06 = 1;
    func_8004F724(1);
    func_8004F808(func_8001A9E4);
    while (1) {
        func_8004F724(1);
    }
}

void func_8004F090(void) {
    func_8004EF04();
    func_8003AB60();
}

void func_8004F0B8(void) {
    func_8004F294();
}

s32 func_8004F0D8(void) {
    s16 i;
    s16 j;

    for (i = 0; i < 32; i++) {
        if ((*(ClutFade (*)[32])&D_801774D0)[i].frames != 0) {
            for (j = 0; j < (*(ClutFade (*)[32])&D_801774D0)[i].count; j++) {
                (*(ClutFade (*)[32])&D_801774D0)[i].r[j] += (*(ClutFade (*)[32])&D_801774D0)[i].dr[j];
                (*(ClutFade (*)[32])&D_801774D0)[i].g[j] += (*(ClutFade (*)[32])&D_801774D0)[i].dg[j];
                (*(ClutFade (*)[32])&D_801774D0)[i].b[j] += (*(ClutFade (*)[32])&D_801774D0)[i].db[j];
                (*(ClutFade (*)[32])&D_801774D0)[i].clut[j] = (((*(ClutFade (*)[32])&D_801774D0)[i].r[j] & 0x7C00) >> 10) | (((*(ClutFade (*)[32])&D_801774D0)[i].g[j] & 0x7C00) >> 5) | ((*(ClutFade (*)[32])&D_801774D0)[i].b[j] & 0x7C00);
                if ((*(ClutFade (*)[32])&D_801774D0)[i].stp_mask & (1 << j)) {
                    (*(ClutFade (*)[32])&D_801774D0)[i].clut[j] |= 0x8000;
                }
            }
            LoadImage(&(*(ClutFade (*)[32])&D_801774D0)[i].rect, (u32 *)(*(ClutFade (*)[32])&D_801774D0)[i].clut);
            (*(ClutFade (*)[32])&D_801774D0)[i].frames--;
        }
    }
}

void func_8004F264(s16 i) {
    D_801774D0[i].unk_F2 = 0;
}

void func_8004F294(void) {
    s16 i;
    for (i = 0; i < 32; i++) {
        D_801774D0[i].unk_F2 = 0;
    }
}

void func_8004F2E4(u32 index, s16 x, u32 *data, s32 w) {
    RECT rect;
    index &= 0xFFFF;
    rect.x = x + (index & 0x3F) * 16;
    rect.y = index >> 6;
    rect.w = w;
    rect.h = 1;
    LoadImage(&rect, data);
}

s16 func_8004F330(u16 clut, s16 x_off, u16 *src, u16 *dst, s16 count, s16 frames) {
    s16 i;
    s16 j;
    ClutFade_2 *p;

    if (count > 16) {
        count = 16;
    }
    for (i = 0; i < 32; i++) {
        if ((*(ClutFade_2 (*)[32])&D_801774D0)[i].frames == 0) {
            p = &(*(ClutFade_2 (*)[32])&D_801774D0)[i];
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

void func_8004F5C0(void) {
    ThreadCB *tcb = *(ThreadCB **)0x110;
    Thread *t = THREADS;
    s32 i;
    for (i = 0; i < 3; i++) {
        tcb++;
        t->flags = 0;
        t->stack = 0x801FE400 + i * 0x800;
        t++;
        tcb->sr = 0x40000401;
    }
}

void func_8004F60C(void) {
    for ((*(Process_2 * *)&D_801711D4) = (Process_2 *)0x801F2000; (*(Process_2 * *)&D_801711D4) < (Process_2 *)0x801F2180; (*(Process_2 * *)&D_801711D4)++) {
        switch ((*(Process_2 * *)&D_801711D4)->unk_00) {
        case 3:
            func_80055CCC();
            (*(Process_2 * *)&D_801711D4)->unk_04 = func_80055C9C((*(Process_2 * *)&D_801711D4)->unk_0C, (*(Process_2 * *)&D_801711D4)->unk_08, (*(Process_2 * *)&D_801711D4)->unk_10);
            func_80055CDC();
        case 2:
            (*(Process_2 * *)&D_801711D4)->unk_00 = 4;
            func_80055CBC((*(Process_2 * *)&D_801711D4)->unk_04);
            break;
        }
    }
}

void func_8004F6C4(s32 i, void *func) {
    Thread *t = &THREADS[i];
    t->flags = 2;
    func_80055CCC();
    t->id = func_80055C9C(func, t->stack, t->stack_size);
    func_80055CDC();
}

void func_8004F724(s16 arg0) {
    Process *p = D_801711D4;
    p->unk_02 = arg0;
    p->unk_00 = 1;
    func_80055CBC(0xFF000000);
}

void func_8004F758(void) {
    D_801711D4->unk_00 = 0;
    func_80055CCC();
    func_80055CAC(D_801711D4->unk_04);
    func_80055CDC();
    func_80055CBC(0xFF000000);
}

void func_8004F7AC(s32 i) {
    Thread *t = &THREADS[i];
    if (t->flags != 0) {
        t->flags = 0;
        func_80055CCC();
        func_80055CAC(t->id);
        func_80055CDC();
    }
}

void func_8004F808(s32 arg0) {
    D_801711D4->unk_00 = 3;
    D_801711D4->unk_0C = arg0;
    func_80055CCC();
    func_80055CAC(D_801711D4->unk_04);
    func_80055CDC();
    func_80055CBC(0xFF000000);
}

void func_8004F864(s32 i) {
    THREADS[i].flags |= 0x10;
}

void func_8004F888(s32 i) {
    THREADS[i].flags &= ~0x10;
}

s32 func_8004F8AC(void) {
    TimPos pos;
    func_8003F4F4((void *)0x801C9000, "TIM/LOGOS.TIM");
    pos.px = 0x2C0;
    pos.py = 0x100;
    pos.cx = 0;
    pos.cy = 0x1E4;
    func_80029D44((u32 *)0x801C9000, &pos);
    func_8004F90C();
    return 1;
}

void func_8004F90C(void) {
    s16 i;
    s16 j;
    s16 h;
    SprtPair *pair;
    SPRT *sp;

    for (i = 0; i < 2; i++) {
        pair = &D_801793F8[i];
        for (j = 0; j < 2; j++) {
            func_80058A40(&pair->tpage[j], 1, 0, func_8005863C(1, 1, 0x2C0, 0x100));
            sp = &pair->sprt[j];
            func_80058934(sp);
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

void func_8004FA5C(s32 i) {
    SprtPair *p = &D_801793F8[D_80179770];

    func_8005018C((*(u8 * *)&D_80179768) + 0x270, &p->sprt[i]);
    func_8005018C((*(u8 * *)&D_80179768) + 0x270, &p->tpage[i]);
}

void func_8004FAE8(void) {
    s32 i;

    for (i = 0; i < 10; i++) {
        if (func_8003F4F4((void *)0x801C9000, "TIM/Q.TIM") >= 0) {
            break;
        }
    }
    func_80040BBC((void *)0x801C9000);
    func_800404B4();
}

void func_8004FB54(void) {
    func_800406E0();
}

void func_8004FB74(char *buf, s32 value, s32 bits) {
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

void func_8004FBB8(char *buf, s32 val, s32 len) {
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

void func_8004FC6C(char *buf, s32 val, s32 len) {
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

void func_8004FD20(char *buf, u32 value, s32 len) {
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

void func_8004FD6C(void) {
    s32 i;
    u32 j;
    PoolEntry *p;
    u32 *q;

    for (i = 0; i < 0x6A; i++) {
        p = &D_80185BE0[i];
        q = p->data;
        for (j = 0; j < 0x233; j++) {
            *q++ = 0;
        }
    }
    p = &D_80185BE0[0x69];
    D_80176890 = D_80179760;
    for (i = 0; i < 0x6A; i++) {
        *--D_80176890 = p--;
    }
    D_801795AC = 0x6A;
}

Object *func_8004FDF4(void) {
    if (D_801795AC > 0) {
        D_801795AC--;
        return (Object *)*(*(s32 ** *)&D_80176890)++;
    }
    return NULL;
}

void func_8004FE30(s32 *p) {
    p[0] = 0;
    p[1] = 0;
    (*(u16 *)&D_801795AC)++;
    *--(*(s32 ** *)&D_80176890) = p;
}

void func_8004FE60(void) {
    func_8004FEA0();
}

void func_8004FE80(void) {
    func_8004FEA0();
}

void func_8004FEA0(void) {
    Object *obj = (*(Object (*)[0x6A])&D_80185BE0);
    s32 i;

    for (i = 0; i < 0x6A; i++, obj++) {
        if (obj->active) {
            D_80074A98[obj->type](obj);
        }
    }
}

u16 func_8004FF24(TimHeader *tim, s16 x, s16 y, u16 clut) {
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
            func_8004F2E4(clut, 0, tim->clut_data, (clut_size - 12) / 2);
            tpage = func_8005747C(pix->data, 0, 0, x, y, pix->w * 4, pix->h);
            break;
        case 1:
            func_8004F2E4(clut, 0, tim->clut_data, (clut_size - 12) / 2);
            tpage = func_8005747C(pix->data, 1, 0, x, y, pix->w * 2, pix->h);
            break;
        case 2:
        case 3:
            tpage = func_8005747C(pix->data, mode, 0, x, y, pix->w, pix->h);
            break;
        }
    }
    func_80059098(0);
    return tpage;
}

u16 func_80050090(Unk80050090 *arg0, s16 x, s16 y) {
    u16 ret = func_8005747C(arg0->data, arg0->unk_02, 0, x, y, arg0->unk_04, arg0->unk_06);
    func_80059098(0);
    return ret;
}

void func_800500F8(void) {
    s32 buf[10];

    do {
        if (!(D_801C1208 & 0x40)) {
            goto next;
        }
    loop:
        do {
            func_8005186C();
        } while (D_801C1208 & 0x40);
        for (;;) {
        next:
            do {
                func_8005186C();
            } while (D_801C1208 & 1);
            if (D_801C1208 & 0x40) {
                goto loop;
            }
        }
    } while (0);
}
