#include "game.h"

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u8 r1, g1, b1, p1;
    s16 x1, y1;
} LINE_G2;
typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u8 r1, g1, b1, p1;
    s16 x1, y1;
    u8 r2, g2, b2, p2;
    s16 x2, y2;
} POLY_G3;
typedef struct {
    PlayerState *owner;
    LINE_G2 line[10][3][2];
    DR_TPAGE tpage[2];
    s32 pos[10][4][2];
    s16 cx;
    s16 cy;
    POLY_G3 poly[8][2];
} Work3D17C;
void func_800589AC(LINE_G2 *p);
void func_80058894(POLY_G3 *p);
void func_80058A40(DR_TPAGE *p, s32 dfe, s32 dtd, u16 tpage);
typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u8 r1, g1, b1, pad1;
    s16 x1, y1;
    u8 r2, g2, b2, pad2;
    s16 x2, y2;
} POLY_G3_2;
typedef struct {
    s32 x;
    s32 y;
} Point32;
typedef struct {
    s16 x;
    s16 y;
} Point16;
typedef struct {
    u32 unk000;
    LINE_G2 line[10][3][2];
    DR_TPAGE tpage[2];
    Point32 pt[10][4];
    s16 cx;
    s16 cy;
    POLY_G3_2 tri[8][2];
} BurstWork;
typedef struct {
    u8 pad00[3];
    u8 flags;
    u8 state;
    u8 phase;
    u8 pad06[2];
    s16 timer;
    s16 radius;
    u8 pad0C[2];
    s16 angle;
    u8 pad10[0xA8];
    BurstWork work;
} BurstTask;
typedef struct {
    u8 pad00[0x28];
    Point16 pt[8];
} Scratch;
extern u8 *D_80179768;
extern u16 D_8017976C;
void func_8005018C(void *ot, void *prim);

void func_8003D17C(Task *task);
void func_8003D4B0(BurstTask *t);

void func_8003D0F0(Task *task) {
    switch (task->state) {
    case 0:
        func_8003D17C(task);
        break;
    case 1:
        func_8003D4B0(task);
        break;
    case 2:
        task->state++;
        break;
    case 3:
        func_8004FE30(task);
        break;
    }
}

void func_8003D17C(Task *task) {
    Work3D17C *work = (Work3D17C *)&task->owner;
    s32 i;
    s32 j;

    task->unk_08 = 0x78;
    task->unk_0A = 0x2000;
    task->unk_0C = 0;
    task->state++;
    task->arg = func_80055F1C() & 7;
    for (i = 0; i < 10; i++) {
        for (j = 0; j < 3; j++) {
            func_800589AC(&work->line[i][j][0]);
            func_8005881C(&work->line[i][j][0], 1);
            work->line[i][j]->r0 = 0x90 - j * 48;
            work->line[i][j]->g0 = 0x48 - j * 24;
            work->line[i][j]->b0 = 0x30 - j * 16;
            work->line[i][j]->r1 = 0x90 - (j + 1) * 48;
            work->line[i][j]->g1 = 0x48 - (j + 1) * 24;
            work->line[i][j]->b1 = 0x30 - (j + 1) * 16;
            work->line[i][j][1] = work->line[i][j][0];
        }
    }
    func_80058A40(&work->tpage[0], 0, 1, 0x20);
    work->tpage[1] = work->tpage[0];
    work->cx = task->unk_AA;
    work->cy = task->unk_AE;
    for (i = 0; i < 10; i++) {
        for (j = 0; j < 4; j++) {
            work->pos[i][j][0] = func_8005FA5C((i << 12) / 10) * 10 + (work->cx << 12);
            work->pos[i][j][1] = func_8005FB2C((i << 12) / 10) * 10 + (work->cy << 12);
        }
    }
    for (i = 0; i < 8; i++) {
        func_80058894(&work->poly[i][0]);
        func_8005881C(&work->poly[i][0], 1);
        work->poly[i][1] = work->poly[i][0];
    }
    switch (func_80055F1C() & 7) {
    case 0:
    case 1:
    case 2:
    case 3:
        func_8003F028(0, 0x22, -1);
        break;
    case 4:
    case 5:
        func_8003F028(0, 0xB, -1);
        break;
    default:
        func_8003F028(0, 9, -1);
        break;
    }
}

void func_8003D4B0(BurstTask *t) {
    BurstWork *w;
    Scratch *sp;
    s16 tick;
    s32 i;
    s32 j;
    s16 mode;
    s16 val;
    s16 r;
    s16 cx;
    s16 cy;

    sp = (Scratch *)0x1F800000;
    tick = 0;
    if (!(D_801C1208 & 2)) {
        tick = 1;
    }
    w = &t->work;
    switch (t->phase) {
    case 0:
        t->timer = 0x3C;
        t->phase = 1;
        t->radius = 0x2C0;
        mode = func_80055F1C() & 3;
        val = t->angle;
        for (i = 0; i < 8; i++) {
            setRGB0(&w->tri[i][0], t->timer * 3, t->timer * 3, t->timer * 3);
            setRGB1(&w->tri[i][0], 0, 0, 0);
            setRGB2(&w->tri[i][0], 0, 0, 0);
            w->tri[i][1] = w->tri[i][0];
        }
        for (i = 0; i < 10; i++) {
            for (j = 0; j < 4; j++) {
                w->pt[i][j].x = func_8005FA5C((i << 12) / 10 + val) * 10 + (w->cx << 12);
                w->pt[i][j].y = func_8005FB2C((i << 12) / 10 + val) * 10 + (w->cy << 12);
            }
        }
        for (i = 0; i < 10; i++) {
            for (j = 0; j < 3; j++) {
                switch (mode) {
                case 0:
                    setRGB0(&w->line[i][j][0], 0x90 - j * 0x30, 0x48 - j * 0x18, 0x30 - j * 0x10);
                    setRGB1(&w->line[i][j][0], 0x90 - (j + 1) * 0x30, 0x48 - (j + 1) * 0x18, 0x30 - (j + 1) * 0x10);
                    setRGB0(&w->line[i][j][1], 0x90 - j * 0x30, 0x48 - j * 0x18, 0x30 - j * 0x10);
                    setRGB1(&w->line[i][j][1], 0x90 - (j + 1) * 0x30, 0x48 - (j + 1) * 0x18, 0x30 - (j + 1) * 0x10);
                    break;
                case 1:
                    setRGB0(&w->line[i][j][0], 0x48 - j * 0x18, 0x90 - j * 0x30, 0x30 - j * 0x10);
                    setRGB1(&w->line[i][j][0], 0x48 - (j + 1) * 0x18, 0x90 - (j + 1) * 0x30, 0x30 - (j + 1) * 0x10);
                    setRGB0(&w->line[i][j][1], 0x48 - j * 0x18, 0x90 - j * 0x30, 0x30 - j * 0x10);
                    setRGB1(&w->line[i][j][1], 0x48 - (j + 1) * 0x18, 0x90 - (j + 1) * 0x30, 0x30 - (j + 1) * 0x10);
                    break;
                case 2:
                    setRGB0(&w->line[i][j][0], 0x30 - j * 0x10, 0x48 - j * 0x18, 0x90 - j * 0x30);
                    setRGB1(&w->line[i][j][0], 0x30 - (j + 1) * 0x10, 0x48 - (j + 1) * 0x18, 0x90 - (j + 1) * 0x30);
                    setRGB0(&w->line[i][j][1], 0x30 - j * 0x10, 0x48 - j * 0x18, 0x90 - j * 0x30);
                    setRGB1(&w->line[i][j][1], 0x30 - (j + 1) * 0x10, 0x48 - (j + 1) * 0x18, 0x90 - (j + 1) * 0x30);
                    break;
                }
            }
        }
        break;
    case 1:
        if (tick) {
            if (--t->timer == 0) {
                t->phase++;
            }
            if (D_8017976C % 6 == 0) {
                for (i = 0; i < 10; i++) {
                    for (j = 3; j > 0; j--) {
                        w->pt[i][j].x = w->pt[i][j - 1].x;
                        w->pt[i][j].y = w->pt[i][j - 1].y;
                    }
                }
            }
            val = t->angle;
            t->radius += -t->radius >> 6;
            r = t->radius >> 8;
            for (i = 0; i < 10; i++) {
                w->pt[i][0].x += r * func_8005FA5C((i << 12) / 10 + val);
                w->pt[i][0].y += 0x400 + r * func_8005FB2C((i << 12) / 10 + val);
            }
            r = t->timer;
            for (i = 0; i < 8; i++) {
                sp->pt[i].x = (r * func_8005FA5C(i << 9)) >> 12;
                sp->pt[i].y = (r * func_8005FB2C(i << 9)) >> 12;
            }
        }
        for (i = 0; i < 10; i++) {
            for (j = 0; j < 3; j++) {
                setXY2(&w->line[i][j][D_80179770],
                       w->pt[i][j].x >> 12, w->pt[i][j].y >> 12,
                       w->pt[i][j + 1].x >> 12, w->pt[i][j + 1].y >> 12);
                func_8005018C(D_80179768 + 0x84, &w->line[i][j][D_80179770]);
            }
        }
        val = t->timer;
        mode = t->flags;
        cx = w->cx;
        cy = w->cy;
        for (i = 0; i < 8; i++) {
            setRGB0(&w->tri[i][D_80179770], val, val, val);
            if (tick) {
                if (mode & 1) {
                    w->tri[i][D_80179770].r0 += 0x20;
                }
                if (mode & 2) {
                    w->tri[i][D_80179770].g0 += 0x20;
                }
                if (mode & 4) {
                    w->tri[i][D_80179770].b0 += 0x20;
                }
            }
            w->tri[i][D_80179770].x0 = cx;
            w->tri[i][D_80179770].y0 = cy;
            w->tri[i][D_80179770].x1 = sp->pt[i].x + cx;
            w->tri[i][D_80179770].y1 = sp->pt[i].y + cy;
            w->tri[i][D_80179770].x2 = sp->pt[(i + 1) % 8].x + cx;
            w->tri[i][D_80179770].y2 = sp->pt[(i + 1) % 8].y + cy;
            func_8005018C(D_80179768 + 0x84, &w->tri[i][D_80179770]);
        }
        break;
    case 2:
        t->state++;
        break;
    }
    func_8005018C(D_80179768 + 0x84, &w->tpage[D_80179770]);
}
