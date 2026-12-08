#include "game.h"

u32 func_8002A544(s16 grade);
void func_8002A580(PlayerState *p);
void func_8003F028(s32 arg0, s32 arg1, s32 arg2);

s32 func_8002A378(PlayerState *p) {
    u8 promoted;

    if (p->flags & 0x300000) {
        return 0;
    }
    promoted = 0;
    if (p->grade > 16) {
        p->grade = 17;
        return 0;
    }
    while (p->score >= func_8002A544(p->grade)) {
        promoted = 1;
        p->grade++;
    }
    if (p->grade > 17) {
        p->grade = 17;
        return 0;
    }
    if (promoted) {
        func_8002A580(p);
        func_8003F028(0, 0x1D, -1);
        p->unk_58 = p->unk_54;
        p->unk_70 = func_8002A544(p->grade);
        return 1;
    }
    return 0;
}
