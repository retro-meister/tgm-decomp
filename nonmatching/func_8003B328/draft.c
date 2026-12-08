#include "game.h"

typedef struct {
    u8 active;
    u8 unk_01;
    u8 type;
    u8 arg;
    u8 state;
    u8 pad_05[0x03];
    s16 unk_08;
    u16 unk_0A;
    u8 pad_0C[0x02];
    s16 unk_0E;
    u8 pad_10[0xA8];
    PlayerState *owner;
} Task3B328;

typedef struct {
    u8 unk_00;
    u8 unk_01;
    u8 pad_02[2];
    s32 x;
    s32 y;
    POLY_FT4 poly[2];
} Unk3B104;

typedef struct {
    PlayerState *owner;
    s16 x;
    s16 y;
    Unk3B104 item[16];
    DR_TPAGE tpage[2];
} Work3B104;

extern u8 *D_80179768;

void func_8005018C(u8 *ot, void *prim);
s32 func_80055F1C(void);
s32 func_8005FE4C(s32 x);

void func_8003B328(Task3B328 *task) {
    Work3B104 *work = (Work3B104 *)&task->owner;
    Unk3B104 *item;
    POLY_FT4 *poly;
    s16 cx;
    s16 cy;
    s32 i;
    s32 r;
    s32 x;
    s32 y;
    s32 size;
    s32 dx;
    s32 dy;
    s32 active;

    cx = work->x;
    cy = work->y;
    for (i = 0; i < 16; i++) {
        item = &work->item[i];
        switch (item->unk_00) {
        case 0:
            if (task->unk_08 != 0) {
                item->unk_00 = 1;
                item->unk_01 = 0x10;
                item->x = (cx + func_80055F1C() % 120 - 0x3C) << 12;
                item->y = (cy + func_80055F1C() % 120 - 0x3C) << 12;
                item->poly[0].r0 = 0;
                item->poly[0].g0 = 0;
                item->poly[0].b0 = 0;
                item->poly[1].r0 = 0;
                item->poly[1].g0 = 0;
                item->poly[1].b0 = 0;
            }
            break;
        case 1:
            r = item->poly[D_80179770].r0;
            r += (0xC0 - r) >> 1;
            item->poly[D_80179770].r0 = r;
            item->poly[D_80179770].g0 = r >> 2;
            item->poly[D_80179770].b0 = r >> 6;
            item->x += (((cx - 8) << 12) - item->x) >> 3;
            item->y += (((cy - 8) << 12) - item->y) >> 3;
            item->unk_01 += (0x80 - item->unk_01) >> 3;
            size = item->unk_01 >> 4;
            poly = &item->poly[D_80179770];
            x = item->x >> 12;
            y = item->y >> 12;
            poly->x0 = x;
            poly->y0 = y;
            poly->x1 = x + size;
            poly->y1 = y;
            poly->x2 = x;
            poly->y2 = y + size;
            poly->x3 = x + size;
            poly->y3 = y + size;
            dx = cx - x - 8;
            dy = cy - y - 8;
            if (func_8005FE4C(dx * dx + dy * dy) < 8) {
                item->unk_00 = 2;
            }
            func_8005018C(D_80179768 + 0x80, &item->poly[D_80179770]);
            break;
        case 2:
            item->unk_00 = 0;
            break;
        }
    }
    func_8005018C(D_80179768 + 0x80, &work->tpage[D_80179770]);
    if (task->unk_08 == 0) {
        active = 0;
        for (i = 0; i < 16; i++) {
            if (work->item[i].unk_00 != 0) {
                active = 1;
            }
        }
        if (active == 0) {
            task->state++;
        }
    } else {
        task->unk_08--;
    }
}
