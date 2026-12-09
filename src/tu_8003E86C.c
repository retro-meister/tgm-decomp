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
typedef struct {
    PlayerState *owner;
    POLY_FT4 poly[2];
    s16 unk_54;
    s16 unk_56;
    s16 unk_58;
    s16 unk_5A;
} Work8003EA44;
typedef struct {
    u8 active;
    u8 unk_01;
    u8 type;
    u8 arg;
    u8 state;
    u8 pad_05[0xB3];
    Work8003EA44 work;
} Task8003EA44;
extern u8 *D_80179768;
void func_8005018C(void *ot, void *prim);

void func_8003E8F8(Task3E8F8 *task);
void func_8003EA44(Task8003EA44 *t);

void func_8003E86C(Task *task) {
    switch (task->state) {
    case 0:
        func_8003E8F8(task);
        break;
    case 1:
        func_8003EA44(task);
        break;
    case 2:
        task->state++;
        break;
    case 3:
        func_8004FE30(task);
        break;
    }
}

void func_8003E8F8(Task3E8F8 *task) {
    EffectWork3E8F8 *work;
    POLY_FT4 *p;
    s32 x;
    s32 y;
    s32 i;

    work = (EffectWork3E8F8 *)&task->owner;
    work->unk_54 = 0x50;
    work->unk_58 = 0;
    work->unk_56 = -1;
    x = task->unk_08;
    y = task->unk_0A;
    task->state++;
    for (i = 0; i < 2; i++) {
        p = &work->poly[i];
        func_800588D0(p);
        p->r0 = 0x50;
        p->g0 = 0x50;
        p->b0 = 0x50;
        p->x0 = x - 5;
        p->y0 = y + 5;
        p->x1 = x + 0x20;
        p->y1 = y + 5;
        p->x2 = x - 5;
        p->y2 = y + 0x28;
        p->x3 = x + 0x20;
        p->y3 = y + 0x28;
        p->u0 = 0;
        p->v0 = 0x96;
        p->u1 = 0x24;
        p->v1 = 0x96;
        p->u2 = 0;
        p->v2 = 0xB8;
        p->u3 = 0x24;
        p->v3 = 0xB8;
        func_8005881C(p, 1);
        p->tpage = func_80051DCC(1);
        p->clut = func_80051E48(1, 0);
    }
}

void func_8003EA44(Task8003EA44 *t) {
    Work8003EA44 *w;
    POLY_FT4 *p;
    u8 *ot;

    w = &t->work;
    ot = D_80179768 + 0x78;
    p = &w->poly[D_80179770];
    switch (w->unk_58) {
    case 0:
        w->unk_58++;
        w->unk_54 = 0x50;
        p->r0 = w->unk_54;
        p->g0 = w->unk_54;
        p->b0 = w->unk_54;
        w->unk_5A = 0;
        break;
    case 1:
        p->r0 = w->unk_54;
        p->g0 = w->unk_54;
        p->b0 = w->unk_54;
        if (!(D_801C1208 & 3)) {
            w->unk_58++;
        }
        break;
    case 2:
        if (!(D_801C1208 & 3)) {
            w->unk_54 += w->unk_56 * (w->unk_5A == 2 ? 2 : 20);
        }
        if (w->unk_54 <= 0) {
            w->unk_54 = 0;
        }
        p->r0 = w->unk_54;
        p->g0 = w->unk_54;
        p->b0 = w->unk_54;
        if (w->unk_54 <= 0) {
            w->unk_54 = 0x50;
            w->unk_5A++;
            if (w->unk_5A >= 3) {
                w->unk_58++;
            } else {
                w->unk_58--;
            }
        }
        break;
    default:
        t->state++;
        break;
    }
    func_8005018C(ot, p);
}
