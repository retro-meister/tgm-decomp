#include "common.h"

typedef struct {
    u8 pad_00[0x24];
    u8 state;
    u8 pad_25[0x0B];
    u32 flags;
    u8 pad_34[0x68];
    u16 flags9C;
} Obj;

extern u32 D_801C005C;

void func_80010630(Obj *obj);

void func_80011478(Obj *obj) {
    obj->state = 3;
    obj->flags = (obj->flags | 0x90) & ~1;
    D_801C005C |= 0x80;
    func_80010630(obj);
    obj->flags9C |= 0x400;
}
