#include "game.h"

typedef struct Object {
    u8 active;
    u8 unk_01;
    u8 type;
    u8 pad_03[0x8C9];
} Object;

extern Object D_80185BE0[0x6A];
extern void (*D_80074A98[])(Object *obj);

void func_8004FEA0(void) {
    Object *obj = D_80185BE0;
    s32 i;

    for (i = 0; i < 0x6A; i++, obj++) {
        if (obj->active) {
            D_80074A98[obj->type](obj);
        }
    }
}
