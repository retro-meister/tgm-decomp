#include "game.h"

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
