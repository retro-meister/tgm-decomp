#include "common.h"

typedef struct {
    s32 a;
    s32 b;
    s32 c;
} Vec3;

typedef struct {
    u8 pad_000[0xAB];
    u8 unkAB;
    u8 pad_0AC[0x388 - 0xAC];
    Vec3 unk388;
} Obj;

void func_80049BD4(Obj *obj) {
    Vec3 *v = &obj->unk388;
    v->a = 0;
    v->b = 0;
    v->c = 0;
    obj->unkAB = 0;
}
