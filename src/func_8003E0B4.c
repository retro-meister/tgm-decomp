#include "common.h"

typedef struct {
    u8 pad_0[4];
    u8 state;
    u8 pad_5[3];
    s16 timer;
    s16 count;
} Obj;

void func_8003E0B4(Obj *obj) {
    obj->timer = 200;
    obj->count = 0;
    obj->state++;
}
