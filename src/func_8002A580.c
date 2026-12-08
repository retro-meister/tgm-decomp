#include "game.h"

typedef struct {
    u16 unk_0;
    u16 unk_2;
    u16 unk_4;
    u8 pad_6[0x36];
} Unk800722A0;

extern Unk800722A0 D_800722A0[];
extern Unk800722A0 D_80072390[];
Object *func_8004FDF4(void);

void func_8002A580(PlayerState *p) {
    Unk800722A0 *e;
    Object *o;

    if (!(D_801C1208 & 0x100)) {
        e = &D_800722A0[p->unk_34];
    } else {
        e = &D_80072390[p->unk_34];
    }
    o = func_8004FDF4();
    if (o != NULL) {
        o->active = 1;
        o->type = 10;
        o->arg = p->grade;
        o->unk_08 = e->unk_2;
        o->unk_0A = e->unk_4;
        o->owner = p;
    }
}
