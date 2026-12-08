#include "game.h"

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 pad;
} Vec;

void func_80060C3C(void);
void func_80060CCC(PlayerState *obj);

void func_80018E4C(PlayerState *obj, Vec *v) {
    v->x = -28;
    v->y = 336;
    v->z = obj->unk_9A;
    v->pad = 0;
    func_80060C3C();
    func_80060CCC(obj);
}
