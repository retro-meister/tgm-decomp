#include "game.h"

typedef struct {
    s16 x;
    s16 y;
    u16 unk_4;
    u16 unk_6;
} Unk18DD8;

void func_80060C3C(PlayerState *p);
void func_80060CCC(PlayerState *p);

void func_80018DD8(PlayerState *p, Unk18DD8 *out) {
    s32 col = p->unk_A2 - 6;
    s32 row = p->unk_A6;

    out->x = col * 14;
    out->y = row * 14;
    out->unk_4 = p->unk_9C;
    out->unk_6 = p->unk_9E;
    func_80060C3C(p);
    func_80060CCC(p);
}
