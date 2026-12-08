#include "common.h"

typedef struct {
    u8 pad_00[0x9A];
    u16 unk9A;
} Obj;

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 pad;
} Vec;

void func_80060C3C(void);
void func_80060CCC(Obj *obj);

void func_80018E4C(Obj *obj, Vec *v) {
    v->x = -28;
    v->y = 336;
    v->z = obj->unk9A;
    v->pad = 0;
    func_80060C3C();
    func_80060CCC(obj);
}
