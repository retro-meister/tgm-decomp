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

void func_80058934(SPRT *p);
void func_80058844(void *p, s32 tge);
s32 func_80051DCC(s32 arg0);
void func_80058A40(DR_TPAGE *p, s32 dfe, s32 dtd, s32 tpage);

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
