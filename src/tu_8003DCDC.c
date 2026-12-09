#include "game.h"

typedef struct {
    SPRT sprt[2];
    DR_TPAGE tpage[2];
    s16 unk_38;
} SprtWork;
typedef struct {
    u8 active;
    u8 unk_01;
    u8 type;
    u8 arg;
    u8 state;
    u8 pad_05[0x03];
    u16 unk_08;
    u8 pad_0A[0xAE];
    SprtWork work;
} SprtTask;
void func_80058844(void *p, s32 tge);
s32 func_80051DCC(s32 arg0);
void func_80058A40(DR_TPAGE *p, s32 dfe, s32 dtd, s32 tpage);
typedef struct {
    u8 active;
    u8 unk_01;
    u8 type;
    u8 arg;
    u8 state;
    u8 pad_05[0x03];
    u16 unk_08;
    u16 unk_0A;
    u8 pad_0C[0x02];
    s16 unk_0E;
    u8 pad_10[0x9A];
    s16 unk_AA;
    u8 pad_AC[0x02];
    s16 unk_AE;
    u8 pad_B0[0x08];
    SprtWork work;
} SprtTask_2;
extern u8 *D_80179768;
void func_8005018C(void *ot, void *prim);
u16 func_80051E48(s32 arg0, s32 arg1);

void func_8003DD68(SprtTask *t);
void func_8003DE44(SprtTask_2 *t);

void func_8003DCDC(Task *task) {
    switch (task->state) {
    case 0:
        func_8003DD68(task);
        break;
    case 1:
        func_8003DE44(task);
        break;
    case 2:
        task->state++;
        break;
    case 3:
        func_8004FE30(task);
        break;
    }
}

void func_8003DD68(SprtTask *t) {
    s32 i;
    SprtWork *w;
    SPRT *s;

    w = &t->work;
    w->unk_38 = 0;
    t->unk_08 = 2;
    t->state++;
    for (i = 0; i < 2; i++) {
        s = &w->sprt[i];
        func_80058934(s);
        func_80058844(s, 1);
        s->w = 0x1C;
        s->h = 0x1A;
        s->r0 = 0x80;
        s->g0 = 0x80;
        s->b0 = 0x80;
    }
    func_80058A40(&w->tpage[0], 0, 1, func_80051DCC(0) & 0xFFFF);
    w->tpage[1] = w->tpage[0];
}

void func_8003DE44(SprtTask_2 *t) {
    SprtWork *w;
    SPRT *s;
    u8 *ot;
    s32 arg;
    s32 x;
    s32 y;
    u8 u;
    u8 v;
    s32 mod;
    Object *obj;

    w = &t->work;
    arg = t->arg;
    x = t->unk_AA;
    y = t->unk_AE;
    ot = D_80179768 + 0x84;
    s = &w->sprt[D_80179770];
    if (arg >= 18) {
        u = 0xBE;
        v = 0x41;
    } else {
        u = (arg % 9) * 0x1C;
        v = 0;
        if (arg >= 9) {
            v = 0x1A;
        }
    }
    mod = arg % 9;
    if (arg >= 9) {
        s->clut = ((mod + 0x1E7) << 6) | 0xC;
    } else {
        s->clut = func_80051E48(0, mod);
    }
    s->x0 = x;
    s->y0 = y;
    s->u0 = u;
    s->v0 = v;
    func_8005018C(ot, s);
    func_8005018C(ot, &w->tpage[D_80179770]);
    if (w->unk_38 == 0) {
        w->unk_38 = 1;
        obj = func_8004FDF4();
        if (obj != NULL) {
            obj->type = 0xA;
            obj->active = 1;
            obj->arg = arg;
            obj->unk_08 = x;
            obj->unk_0A = y - 10;
            obj->owner = NULL;
        }
    }
    if (!(D_801C1208 & t->unk_0E)) {
        t->state++;
    }
}
