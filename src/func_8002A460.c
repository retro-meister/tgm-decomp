#include "common.h"

typedef struct {
    u8 pad_00[0x30];
    u32 flags;
    u8 pad_34[0x20];
    u32 unk_54;
    u32 unk_58;
    u32 unk_5C;
    u8 pad_60[2];
    u16 unk_62;
    u16 unk_64;
    u8 pad_66[2];
    u8 unk_68;
} PlayerState;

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
    if (p->unk_64 > 16 && p->unk_5C >= func_8002A544(p->unk_64) && p->unk_54 <= D_80073D24 && p->unk_68 == 3) {
        func_8002A580(p);
        func_8003F028(0, 0x1E, -1);
        p->unk_64 = 18;
        p->unk_58 = p->unk_54;
    }
}
