#include "game.h"

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u8 r1, g1, b1, p1;
    s16 x1, y1;
} LINE_G2;

typedef struct {
    u8 unk_00;
    u8 pad_01[7];
    LINE_G2 line[2];
} Unk3B740A;

typedef struct {
    u8 unk_00;
    u8 unk_01;
    u8 pad_02[6];
    POLY_FT4 poly[2];
} Unk3B740B;

typedef struct {
    PlayerState *owner;
    Unk3B740A a[27];
    Unk3B740B b[8];
    DR_TPAGE tpage[2];
} Work3B740;

void func_800589AC(LINE_G2 *p);
void func_80058A40(DR_TPAGE *p, s32 dfe, s32 dtd, u16 tpage);

void func_8003B740(Task *task) {
    Work3B740 *work = (Work3B740 *)&task->owner;
    Unk3B740A *a;
    Unk3B740B *b;
    s32 i;

    task->state++;
    for (i = 0; i < 27; i++) {
        a = &work->a[i];
        a->unk_00 = 0;
        func_800589AC(&a->line[0]);
        func_8005881C(&a->line[0], 1);
        a->line[1] = a->line[0];
    }
    for (i = 0; i < 8; i++) {
        b = &work->b[i];
        b->unk_00 = 0;
        b->unk_01 = 0;
        func_800588D0(&b->poly[0]);
        func_8005881C(&b->poly[0], 1);
        b->poly[0].r0 = 0xC0;
        b->poly[0].g0 = 0x20;
        b->poly[0].tpage = 0x25;
        b->poly[0].b0 = 0;
        b->poly[0].clut = 0x2014;
        b->poly[0].u0 = 0;
        b->poly[0].v0 = 0x64;
        b->poly[0].u1 = 0x13;
        b->poly[0].v1 = 0x64;
        b->poly[0].u2 = 0;
        b->poly[0].v2 = 0x77;
        b->poly[0].u3 = 0x13;
        b->poly[0].v3 = 0x77;
        b->poly[1] = b->poly[0];
    }
    func_80058A40(&work->tpage[0], 0, 1, 0x20);
    work->tpage[1] = work->tpage[0];
}
