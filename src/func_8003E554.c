#include "game.h"

typedef struct {
    u8 pad_00[0x50];
    u32 unk_50;
    u8 pad_54[0x20];
    u16 unk_74;
} Unk3E554Owner;

typedef struct {
    Unk3E554Owner *owner;
    POLY_G4 poly[2];
    DR_TPAGE tpage[2];
    s16 alpha;
} Work3E554;

typedef struct {
    u8 pad_00[4];
    u8 state;
    u8 step;
    u8 pad_06[4];
    s16 timer;
    s16 x;
    s16 y;
    u8 pad_10[0xA8];
    Work3E554 work;
} Task3E554;

extern char D_8006F784[];
extern char D_8006F788[];
extern u8 *D_80179768;

void func_8004AD28(s32 x, s32 y, char *str, s32 color);
void func_8005018C(u8 *ot, void *prim);

void func_8003E554(Task3E554 *task) {
    char buf[16];
    Work3E554 *work;
    POLY_G4 *poly;
    u8 *ot;
    s32 x;
    s32 y;
    s32 w;
    s32 left;

    work = &task->work;
    ot = D_80179768 + 0x74;
    if (work->owner->unk_50 < 2) {
        sprintf(buf, D_8006F784, work->owner->unk_74);
    } else {
        sprintf(buf, D_8006F788, work->owner->unk_74, work->owner->unk_50);
    }
    left = task->x;
    w = strlen(buf) * 4 - 40;
    y = task->y;
    x = left - w;
    func_8004AD28(x, y, buf, 0);
    poly = &work->poly[D_80179770];
    func_8005018C(ot, poly);
    func_8005018C(ot, &work->tpage[D_80179770]);
    if (D_801C1208 & 3) {
        return;
    }
    switch (task->step) {
    case 0:
        task->timer = 40;
        task->step++;
        break;
    case 1:
        if (--task->timer < 21) {
            task->step++;
            poly = &work->poly[0];
            poly->x0 = x;
            poly->y0 = y;
            poly->x1 = x + strlen(buf) * 8;
            poly->y1 = y;
            poly->x2 = x;
            poly->y2 = y + 8;
            poly->x3 = x + strlen(buf) * 8;
            poly->y3 = y + 8;
            poly = &work->poly[1];
            poly->x0 = x;
            poly->y0 = y;
            poly->x1 = x + strlen(buf) * 8;
            poly->y1 = y;
            poly->x2 = x;
            poly->y2 = y + 8;
            poly->x3 = x + strlen(buf) * 8;
            poly->y3 = y + 8;
        }
        break;
    case 2:
        work->alpha += 16;
        if (work->alpha >= 255) {
            work->alpha = 255;
        }
        poly->r0 = work->alpha;
        poly->g0 = work->alpha;
        poly->b0 = work->alpha;
        poly->r1 = work->alpha;
        poly->g1 = work->alpha;
        poly->b1 = work->alpha;
        poly->r2 = work->alpha;
        poly->g2 = work->alpha;
        poly->b2 = work->alpha;
        poly->r3 = work->alpha;
        poly->g3 = work->alpha;
        poly->b3 = work->alpha;
        if (--task->timer > 0) {
            break;
        }
    default:
        task->state++;
        break;
    }
}
