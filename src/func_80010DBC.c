#include "game.h"

extern u8 D_80172310;
extern s32 D_801711D8;
extern s32 D_801C0150;

void func_80010630(PlayerState *p);
s32 func_8001A374(PlayerState *p);
s32 func_8001D920(s32 player);
s32 func_80055F1C(void);

void func_80010DBC(PlayerState *p) {
    PlayerState *o;
    s32 mask;

    o = p->other;
    if (func_8001D920(p->unk_34) == 0) {
        return;
    }
    p->unk_24 = 2;
    func_80010630(p);
    if (p->unk_34 == 0) {
        D_801C005C |= 0x200;
    } else {
        D_801C005C |= 0x400;
    }
    D_801C1208 = D_801C005C;
    mask = 0x200;
    if (p->unk_34 == 0) {
        mask = 0x400;
    }
    if (!(D_801C1208 & 0x100)) {
        if (D_801C1208 & 0x800) {
            if (D_801C1208 & mask) {
                D_801C0068.unk_06 = 1;
                D_80179474 = (u16)(D_80179474 + 1) + func_80055F1C();
                o->flags |= 0x10;
                p->flags |= 4;
                o->flags |= 4;
                p->flags &= ~8;
                D_801C005C |= 0x14;
                D_801C1208 = D_801C005C;
                o->flags &= ~8;
                if (o->flags & 0x800000) {
                    p->flags |= 0x800000;
                } else {
                    p->flags &= ~0x800000;
                }
                if (o->flags & 0x1000000) {
                    p->flags |= 0x1000000;
                } else {
                    p->flags &= ~0x1000000;
                }
                if (o->flags & 0x8000000) {
                    p->flags |= 0x8000000;
                } else {
                    p->flags &= ~0x8000000;
                }
                if (o->flags & 0x10000000) {
                    p->flags |= 0x10000000;
                } else {
                    p->flags &= ~0x10000000;
                }
                if (o->flags & 0x20000000) {
                    p->flags |= 0x20000000;
                } else {
                    p->flags &= ~0x20000000;
                }
                if (o->flags & 0x40000000) {
                    p->flags |= 0x40000000;
                } else {
                    p->flags &= ~0x40000000;
                }
                if (func_8001A374(p) != 0) {
                    D_801C0150++;
                }
                return;
            }
            D_80172310 = 0;
        }
    } else {
        if (D_801C1208 & 0x10000) {
            D_801C005C &= ~0x10000;
            p->flags |= 0x800000;
        } else {
            p->flags &= ~0x800000;
        }
        if (D_801C1208 & 0x40000) {
            D_801C005C &= ~0x40000;
            p->flags |= 0x1000000;
        } else {
            p->flags &= ~0x1000000;
        }
        if (D_801C1208 & 0x80000) {
            D_801C005C &= ~0x80000;
            p->flags |= 0x8000000;
        } else {
            p->flags &= ~0x8000000;
        }
        if (D_801C1208 & 0x100000) {
            D_801C005C &= ~0x100000;
            p->flags |= 0x10000000;
        } else {
            p->flags &= ~0x10000000;
        }
        if (D_801C1208 & 0x200000) {
            D_801C005C &= ~0x200000;
            p->flags |= 0x20000000;
        } else {
            p->flags &= ~0x20000000;
        }
        if (D_801C1208 & 0x800000) {
            D_801C005C &= ~0x800000;
            p->flags |= 0x40000000;
        } else {
            p->flags &= ~0x40000000;
        }
    }
    if (func_8001A374(p) != 0) {
        D_801711D8++;
    }
}
