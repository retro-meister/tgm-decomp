#include "game.h"

typedef struct {
    PlayerState *owner;
    POLY_G4 poly[2];
    DR_TPAGE tpage[2];
    s16 unk_5C;
    s16 unk_5E;
} Work8003E3BC;
typedef struct {
    u8 active;
    u8 unk_01;
    u8 type;
    u8 arg;
    u8 state;
    u8 unk_05;
    u8 pad_06[0x02];
    s16 unk_08;
    u16 unk_0A;
    s16 unk_0C;
    s16 unk_0E;
    u8 pad_10[0xA8];
    Work8003E3BC work;
} Task8003E3BC;
void func_80058844(void *p, s32 tge);
void func_80058A40(DR_TPAGE *p, s32 dfe, s32 dtd, s32 tpage);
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
extern u8 *D_80179768;
void func_8004AD28(s32 x, s32 y, char *str, s32 color);
void func_8005018C(u8 *ot, void *prim);

void func_8003E3BC(Task8003E3BC *t);
void func_8003E554(Task3E554 *task);

void func_8003E330(Task *task) {
    switch (task->state) {
    case 0:
        func_8003E3BC(task);
        break;
    case 1:
        func_8003E554(task);
        break;
    case 2:
        task->state++;
        break;
    case 3:
        func_8004FE30(task);
        break;
    }
}

void func_8003E3BC(Task8003E3BC *t) {
    Work8003E3BC *w;
    PlayerState *owner;
    POLY_G4 *p;
    s16 x;
    s16 y;
    s32 i;

    t->unk_05 = 0;
    t->state++;
    w = &t->work;
    owner = w->owner;
    if (!(D_801C1208 & 0x100)) {
        x = 0x78;
    } else {
        if (owner->unk_34 == 0) {
            x = 0xA;
        } else {
            x = 0xE9;
        }
    }
    y = 0xC9 - t->unk_08 * 8;
    for (i = 0; i < 2; i++) {
        p = &w->poly[i];
        func_800588E4(p);
        func_8005881C(p, 1);
        func_80058844(p, 0);
        p->r0 = 0;
        p->g0 = 0;
        p->b0 = 0;
        p->r1 = 0;
        p->g1 = 0;
        p->b1 = 0;
        p->r2 = 0;
        p->g2 = 0;
        p->b2 = 0;
        p->r3 = 0;
        p->g3 = 0;
        p->b3 = 0;
        p->x0 = 0;
        p->y0 = 0;
        p->x1 = 0;
        p->y1 = 0;
        p->x2 = 0;
        p->y2 = 0;
        p->x3 = 0;
        p->y3 = 0;
    }
    func_80058A40(&w->tpage[0], 0, 1, func_8005863C(0, 2, 0, 0) & 0xFFFF);
    func_80058A40(&w->tpage[1], 0, 1, func_8005863C(0, 2, 0, 0) & 0xFFFF);
    w->unk_5C = 0;
    w->unk_5E = -0x10;
    t->unk_0C = x;
    t->unk_0E = y;
}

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
        sprintf(buf, "%d", work->owner->unk_74);
    } else {
        sprintf(buf, "%dx%d", work->owner->unk_74, work->owner->unk_50);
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
