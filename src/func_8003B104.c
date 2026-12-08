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
