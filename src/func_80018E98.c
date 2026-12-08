#include "game.h"

s32 func_80018F7C(PlayerState *p, s16 x, s16 y, s16 rot);
void func_80060C3C(PlayerState *p);
void func_80060CCC(PlayerState *p);

void func_80018E98(PlayerState *p, RECT *r) {
    s32 y = p->unk_A6;
    s32 i = y;
    s32 x = (p->unk_A2 - 6) * 14;

    while (i > 0) {
        if (func_80018F7C(p, p->unk_A2, y - 1, p->unk_9E) != 0) {
            i = 0;
        } else {
            y = y - 1;
        }
        i--;
    }
    y *= 14;
    r->x = x;
    r->y = y;
    r->w = p->unk_9C;
    r->h = p->unk_9E;
    func_80060C3C(p);
    func_80060CCC(p);
}
