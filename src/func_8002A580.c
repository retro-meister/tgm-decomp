#include "game.h"

typedef struct {
    u16 unk_0;
    u16 unk_2;
    u16 unk_4;
    u8 pad_6[0x36];
} Unk800722A0;

typedef struct {
    u8 active;
    u8 unk_1;
    u8 type;
    u8 unk_3;
    u8 pad_4[4];
    u16 unk_8;
    u16 unk_A;
    u8 pad_C[0xAC];
    PlayerState *owner;
} Obj;

extern Unk800722A0 D_800722A0[];
extern Unk800722A0 D_80072390[];
Obj *func_8004FDF4(void);

void func_8002A580(PlayerState *p) {
    Unk800722A0 *e;
    Obj *o;

    if (!(D_801C1208 & 0x100)) {
        e = &D_800722A0[p->unk_34];
    } else {
        e = &D_80072390[p->unk_34];
    }
    o = func_8004FDF4();
    if (o != NULL) {
        o->active = 1;
        o->type = 10;
        o->unk_3 = p->unk_64;
        o->unk_8 = e->unk_2;
        o->unk_A = e->unk_4;
        o->owner = p;
    }
}
