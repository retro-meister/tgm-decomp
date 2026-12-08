#include "game.h"

extern s16 D_80073CD6;
extern u32 D_80073D24;

void func_80053178(void);
u32 func_8002A544(s16 grade);
void func_8002A580(PlayerState *p);
void func_8003F028(s32 arg0, s32 arg1, s32 arg2);

void func_8002A460(PlayerState *p) {
    if (p->flags & 0x300000) {
        return;
    }
    if (p->unk_62 < D_80073CD6) {
        return;
    }
    func_80053178();
    p->flags |= 0x100000;
    if (p->grade > 16 && p->score >= func_8002A544(p->grade) && p->unk_54 <= D_80073D24 && p->unk_68 == 3) {
        func_8002A580(p);
        func_8003F028(0, 0x1E, -1);
        p->grade = 18;
        p->unk_58 = p->unk_54;
    }
}
