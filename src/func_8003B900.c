#include "game.h"

#define setXYWH(p, _x0, _y0, _w, _h) \
    (p)->x0 = (_x0), (p)->y0 = (_y0), \
    (p)->x1 = (_x0) + (_w), (p)->y1 = (_y0), \
    (p)->x2 = (_x0), (p)->y2 = (_y0) + (_h), \
    (p)->x3 = (_x0) + (_w), (p)->y3 = (_y0) + (_h)

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u8 r1, g1, b1, p1;
    s16 x1, y1;
} LINE_G2;

typedef struct {
    u8 state;
    u8 angle;
    u8 pad_02[2];
    s32 speed;
    LINE_G2 line[2];
} Spark;

typedef struct {
    u8 state;
    u8 unk_01;
    u8 angle;
    u8 pad_03;
    s32 speed;
    POLY_FT4 poly[2];
} Flare;

typedef struct {
    PlayerState *owner;
    Spark a[27];
    Flare b[8];
    DR_TPAGE tpage[2];
} Work3B740;

extern u32 *D_80179768;

s32 func_80055F1C(void);
void func_8005018C(u32 *ot, void *prim);

void func_8003B900(Task *task) {
    Work3B740 *work = (Work3B740 *)&task->owner;
    Spark *a;
    Flare *b;
    s32 i;
    s32 ang;
    s16 spd;

    for (i = 0; i < 27; i++) {
        a = &work->a[i];
        switch (a->state) {
        case 0:
            a->state = 1;
            a->angle = func_80055F1C() & 0x3F;
            a->speed = ((func_80055F1C() & 0x1F) + 8) << 12;
            a->line[0].r0 = 0xFF;
            a->line[0].g0 = 0xEF;
            a->line[0].b0 = 0x10;
            a->line[0].r1 = 0xFF;
            a->line[0].g1 = 0xEF;
            a->line[0].b1 = 0x10;
            a->line[0].x0 = a->line[0].x1 = 0xA0;
            a->line[0].y0 = a->line[0].y1 = 0x78;
            a->line[1] = a->line[0];
            break;
        case 1:
            if (D_80179770 == 0) {
                a->line[D_80179770].r1 = a->line[D_80179770].r0;
                a->line[D_80179770].g1 = a->line[D_80179770].g0;
                a->line[D_80179770].b1 = a->line[D_80179770].b0;
                a->line[D_80179770].x1 = a->line[D_80179770].x0;
                a->line[D_80179770].y1 = a->line[D_80179770].y0;
                a->line[D_80179770].r0 += (0x64 - a->line[D_80179770].r0) >> 4;
                a->line[D_80179770].g0 += (0xA - a->line[D_80179770].g0) >> 2;
                a->line[D_80179770].b0 += -a->line[D_80179770].b0 >> 2;
                a->speed += -a->speed >> 5;
                if ((a->speed >> 12) <= 0) {
                    a->state = 2;
                }
                ang = a->angle << 6;
                spd = a->speed >> 12;
                a->line[D_80179770].x0 += spd * func_8005FA5C(ang) / 4096;
                a->line[D_80179770].y0 += spd * func_8005FB2C(ang) / 4096;
            } else {
                a->line[D_80179770].r0 = a->line[D_80179770 - 1].r0;
                a->line[D_80179770].g0 = a->line[D_80179770 - 1].g0;
                a->line[D_80179770].b0 = a->line[D_80179770 - 1].b0;
                a->line[D_80179770].r1 = a->line[D_80179770 - 1].r1;
                a->line[D_80179770].g1 = a->line[D_80179770 - 1].g1;
                a->line[D_80179770].b1 = a->line[D_80179770 - 1].b1;
                a->line[D_80179770].x0 = a->line[D_80179770 - 1].x0;
                a->line[D_80179770].y0 = a->line[D_80179770 - 1].y0;
                a->line[D_80179770].x1 = a->line[D_80179770 - 1].x1;
                a->line[D_80179770].y1 = a->line[D_80179770 - 1].y1;
            }
            func_8005018C(&D_80179768[0x21], &a->line[D_80179770]);
            break;
        case 2:
            break;
        }
    }
    for (i = 0; i < 8; i++) {
        b = &work->b[i];
        switch (b->state) {
        case 0:
            b->state = 1;
            b->angle = func_80055F1C() & 0x3F;
            b->speed = ((func_80055F1C() & 0x3F) + 8) << 12;
            b->poly[0].r0 = 0xFF;
            b->poly[0].g0 = 0x50;
            b->poly[0].b0 = 0x20;
            b->poly[0].x0 = 0x9C;
            b->poly[0].y0 = 0x74;
            b->poly[0].x1 = 0xA4;
            b->poly[0].y1 = 0x74;
            b->poly[0].x2 = 0x9C;
            b->poly[0].y2 = 0x7C;
            b->poly[0].x3 = 0xA4;
            b->poly[0].y3 = 0x7C;
            b->poly[1] = b->poly[0];
            break;
        case 1:
            if (D_80179770 == 0) {
                b->poly[D_80179770].r0 += -b->poly[D_80179770].r0 >> 2;
                b->poly[D_80179770].g0 += -b->poly[D_80179770].g0 >> 2;
                b->poly[D_80179770].b0 += -b->poly[D_80179770].b0 >> 2;
                b->speed += -b->speed >> 4;
                if ((b->speed >> 12) <= 0) {
                    b->state = 2;
                }
                ang = b->angle << 6;
                spd = b->speed >> 12;
                b->poly[D_80179770].x0 += spd * func_8005FA5C(ang) / 4096;
                b->poly[D_80179770].y0 += spd * func_8005FB2C(ang) / 4096;
                setXYWH(&b->poly[D_80179770], b->poly[D_80179770].x0, b->poly[D_80179770].y0, 8, 8);
            } else {
                b->poly[D_80179770].r0 = b->poly[D_80179770 - 1].r0;
                b->poly[D_80179770].g0 = b->poly[D_80179770 - 1].g0;
                b->poly[D_80179770].b0 = b->poly[D_80179770 - 1].b0;
                setXYWH(&b->poly[D_80179770], b->poly[D_80179770 - 1].x0, b->poly[D_80179770 - 1].y0, 8, 8);
            }
            func_8005018C(&D_80179768[0x21], &b->poly[D_80179770]);
            break;
        case 2:
            break;
        }
    }
    func_8005018C(&D_80179768[0x21], &work->tpage[D_80179770]);
}
