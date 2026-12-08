#include "game.h"

extern u8 D_80073D28;
extern u8 D_80073D29;
extern u32 D_80073D2C;
extern u8 D_80073D30;
extern u8 D_80073D31;
extern u32 D_80073D34;

void func_8002A228(PlayerState *p) {
    if (p->unk_66 == D_80073D28 && p->unk_54 <= D_80073D2C && p->unk_64 >= D_80073D29) {
        p->unk_68 |= 1;
    }
    if (p->unk_66 == D_80073D30 && p->unk_54 <= D_80073D34 && p->unk_64 >= D_80073D31) {
        p->unk_68 |= 2;
    }
}
