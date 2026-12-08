#include "game.h"

extern s32 D_800724D4;
extern s32 D_800724D8;
extern s16 D_80073CC2[];

void func_8002A228(PlayerState *p);
s32 func_8002A2E8(PlayerState *p);

s32 func_80029DDC(void) {
    PlayerState *p1;
    PlayerState *p2;
    u8 active;
    s16 lv1;
    s16 lv2;

    active = 0;
    p1 = &D_80176938[0];
    p2 = &D_80176938[1];
    if ((p1->flags & 0x100001) == 1) {
        active = 1;
    } else {
        D_800724D4 = -1;
    }
    if ((p2->flags & 0x100001) == 1) {
        active |= 0x10;
    } else {
        D_800724D8 = -1;
    }
    if (active == 0) {
        return 0;
    }
    lv1 = func_8002A2E8(p1);
    lv2 = func_8002A2E8(p2);
    if (active & 1) {
        if (active & 0x10) {
            if (lv1 == 0 && lv2 == 0) {
                return 0;
            }
            if (lv1 != 0) {
                if (D_800724D4 == p1->unk_62) {
                    return 0;
                }
                if (p1->unk_4C == 0 && !(D_801C1208 & 8)) {
                    p1->unk_62 = D_80073CC2[lv1] - 1;
                    D_800724D4 = p1->unk_62;
                } else {
                    if (p1->unk_66 >= 9) {
                        return 0;
                    }
                    p1->unk_66++;
                    func_8002A228(p1);
                    if (!(D_801C1208 & 8)) {
                        func_8003F028(0, 0x1B, -1);
                    }
                    D_800724D4 = p1->unk_62;
                    if (p1->unk_62 >= p2->unk_62) {
                        return p1->unk_66;
                    }
                    return 0;
                }
            }
            if (lv2 != 0) {
                if (D_800724D8 == p2->unk_62) {
                    return 0;
                }
                if (p2->unk_4C == 0 && !(D_801C1208 & 8)) {
                    p2->unk_62 = D_80073CC2[lv2] - 1;
                    D_800724D8 = p2->unk_62;
                } else {
                    if (p2->unk_66 >= 9) {
                        return 0;
                    }
                    p2->unk_66++;
                    func_8002A228(p2);
                    if (!(D_801C1208 & 8)) {
                        func_8003F028(0, 0x1B, -1);
                    }
                    D_800724D8 = p2->unk_62;
                    if (p2->unk_62 >= p1->unk_62) {
                        return p2->unk_66;
                    }
                    return 0;
                }
            }
        } else {
            if (D_800724D4 == p1->unk_62) {
                return 0;
            }
            if (lv1 == 0) {
                return 0;
            }
            if (p1->unk_4C == 0 && !(D_801C1208 & 8)) {
                p1->unk_62 = D_80073CC2[lv1] - 1;
                D_800724D4 = p1->unk_62;
                return 0;
            } else {
                if (p1->unk_66 < 9) {
                    p1->unk_66++;
                    func_8002A228(p1);
                    if (!(D_801C1208 & 8)) {
                        func_8003F028(0, 0x1B, -1);
                    }
                }
                D_800724D4 = p1->unk_62;
                return p1->unk_66;
            }
        }
    } else if (active & 0x10) {
        if (D_800724D8 == p2->unk_62) {
            return 0;
        }
        if (lv2 == 0) {
            return 0;
        }
        if (p2->unk_4C == 0 && !(D_801C1208 & 8)) {
            p2->unk_62 = D_80073CC2[lv2] - 1;
            D_800724D8 = p2->unk_62;
            return 0;
        } else if (p2->unk_66 < 9) {
            p2->unk_66++;
            func_8002A228(p2);
            if (!(D_801C1208 & 8)) {
                func_8003F028(0, 0x1B, -1);
            }
            D_800724D8 = p2->unk_62;
            return p2->unk_66;
        }
    }
    return 0;
}
