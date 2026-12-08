#include "game.h"

typedef struct {
    u8 active;
    u8 unk_01;
    u8 type;
    u8 arg;
    u8 state;
    u8 pad_05[0x03];
    s16 unk_08;
    s16 unk_0A;
    u8 pad_0C[0xAC];
    PlayerState *owner;
} Task3E8F8;

typedef struct {
    PlayerState *owner;
    POLY_FT4 poly[2];
    s16 unk_54;
    s16 unk_56;
    s16 unk_58;
} EffectWork3E8F8;

u16 func_80051DCC(s32 arg0);
u16 func_80051E48(s32 arg0, s32 arg1);

void func_8003E8F8(Task3E8F8 *task) {
    EffectWork3E8F8 *work;
    POLY_FT4 *p;
    s32 x0;
    s32 y0;
    s32 x1;
    s32 y1;
    s32 i;

    work = (EffectWork3E8F8 *)&task->owner;
    work->unk_54 = 0x50;
    work->unk_58 = 0;
    work->unk_56 = -1;
    x0 = task->unk_08 - 5;
    y0 = task->unk_0A + 5;
    x1 = task->unk_08 + 0x20;
    y1 = task->unk_0A + 0x28;
    task->state++;
    for (i = 0; i < 2; i++) {
        p = &work->poly[i];
        func_800588D0(p);
        p->r0 = 0x50;
        p->g0 = 0x50;
        p->b0 = 0x50;
        p->x0 = x0;
        p->y0 = y0;
        p->x1 = x1;
        p->y1 = y0;
        p->x2 = x0;
        p->y2 = y1;
        p->x3 = x1;
        p->y3 = y1;
        p->u0 = 0;
        p->v0 = 0x96;
        p->u1 = 0x24;
        p->v1 = 0x96;
        p->u2 = 0;
        p->v2 = 0xB8;
        p->v3 = 0xB8;
        p->u3 = 0x24;
        func_8005881C(p, 1);
        p->tpage = func_80051DCC(1);
        p->clut = func_80051E48(1, 0);
    }
}
