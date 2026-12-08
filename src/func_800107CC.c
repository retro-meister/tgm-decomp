#include "game.h"

void func_80011248(PlayerState *p);
void func_800113D8(PlayerState *p);
void func_80011478(PlayerState *p);
void func_800114E0(PlayerState *p);
void func_80011550(PlayerState *p);

void func_800107CC(PlayerState *p) {
    switch (p->unk_24) {
    case 0:
        func_80011248(p);
        break;
    case 1:
        func_800113D8(p);
        break;
    case 2:
        func_80011478(p);
        break;
    case 3:
        func_800114E0(p);
        break;
    case 4:
        func_80011550(p);
        break;
    }
}
