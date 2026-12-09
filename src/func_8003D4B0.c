#include "game.h"

#define setRGB0(p, _r0, _g0, _b0) \
    (p)->r0 = _r0, (p)->g0 = _g0, (p)->b0 = _b0

#define setRGB1(p, _r1, _g1, _b1) \
    (p)->r1 = _r1, (p)->g1 = _g1, (p)->b1 = _b1

#define setRGB2(p, _r2, _g2, _b2) \
    (p)->r2 = _r2, (p)->g2 = _g2, (p)->b2 = _b2

#define setXY2(p, _x0, _y0, _x1, _y1) \
    (p)->x0 = (_x0), (p)->y0 = (_y0), (p)->x1 = (_x1), (p)->y1 = (_y1)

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
    u8 r1, g1, b1, pad1;
    s16 x1, y1;
    u8 r2, g2, b2, pad2;
    s16 x2, y2;
} POLY_G3;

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
    POLY_G3 tri[8][2];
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
