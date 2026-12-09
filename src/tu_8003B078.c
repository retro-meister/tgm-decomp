#include "game.h"
#include "gtemac.h"

typedef struct {
    u8 unk_00;
    u8 unk_01;
    u8 pad_02[10];
    POLY_FT4 poly[2];
} Unk3B104;
typedef struct {
    PlayerState *owner;
    s16 x;
    s16 y;
    Unk3B104 item[16];
    DR_TPAGE tpage[2];
} Work3B104;
void func_80058A40(DR_TPAGE *p, s32 dfe, s32 dtd, u16 tpage);
void func_80060C3C(void *m);
void func_80060CCC(void *m);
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
} Unk3B104_2;
extern u8 *D_80179768;
void func_8005018C(u8 *ot, void *prim);
s32 func_80055F1C(void);
s32 func_8005FE4C(s32 x);
void func_8003B104(Task *task);
void func_8003B328(Task3B328 *task);

void func_8003B078(Task *task) {
    switch (task->state) {
    case 0:
        func_8003B104(task);
        break;
    case 1:
        func_8003B328(task);
        break;
    case 2:
        task->state++;
        break;
    case 3:
        func_8004FE30(task);
        break;
    }
}

void func_8003B104(Task *task) {
    Work3B104 *work = (Work3B104 *)&task->owner;
    Unk3B104 *item;
    SVECTOR *sv = (SVECTOR *)0x1F800000;
    s32 i;

    task->state++;
    for (i = 0; i < 16; i++) {
        item = &work->item[i];
        item->unk_00 = 0;
        item->unk_01 = 0;
        func_800588D0(&item->poly[0]);
        func_8005881C(&item->poly[0], 1);
        item->poly[0].r0 = 0x80;
        item->poly[0].g0 = 0x20;
        item->poly[0].tpage = 0x25;
        item->poly[0].b0 = 0;
        item->poly[0].clut = 0x2014;
        item->poly[0].u0 = 0;
        item->poly[0].v0 = 0x64;
        item->poly[0].u1 = 0x13;
        item->poly[0].v1 = 0x64;
        item->poly[0].u2 = 0;
        item->poly[0].v2 = 0x77;
        item->poly[0].u3 = 0x13;
        item->poly[0].v3 = 0x77;
        item->poly[1] = item->poly[0];
    }
    func_80058A40(&work->tpage[0], 0, 1, 0x20);
    work->tpage[1] = work->tpage[0];
    sv->vx = 0;
    sv->vy = 0x134;
    sv->vz = 0;
    func_80060C3C(&D_80176938[task->arg]);
    func_80060CCC(&D_80176938[task->arg]);
    gte_ldv0(sv);
    gte_rtps();
    gte_stsxy((u32 *)sv);
    work->x = sv->vx;
    work->y = sv->vy;
    func_8003F028(0, 0xD, -1);
}

void func_8003B328(Task3B328 *task) {
    Work3B104 *work = (Work3B104 *)&task->owner;
    Unk3B104_2 *item;
    s16 cx;
    s16 cy;
    s32 i;
    s32 r;
    s32 y;
    s32 size;
    u8 u;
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
            setRGB0(&item->poly[D_80179770], r, r >> 2, r >> 6);
            item->x += (((cx - 8) << 12) - item->x) >> 3;
            item->y += (((cy - 8) << 12) - item->y) >> 3;
            u = item->unk_01;
            u += (0x80 - u) >> 3;
            item->unk_01 = u;
            size = u >> 4;
            r = item->x >> 12;
            y = item->y >> 12;
            setXYWH(&item->poly[D_80179770], r, y, size, size);
            r = cx - r - 8;
            y = cy - y - 8;
            if (func_8005FE4C(r * r + y * y) < 8) {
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
