#include "game.h"

extern s32 D_80179768;

void func_8005018C(s32 a, s32 *b);
void func_8002A378(PlayerState *p);
void func_8002A460(PlayerState *p);
s32 func_80029DDC(void);
void func_800403D0(s32 id);
void func_80028F10(u8 mode);
void func_800296A4(u8 mode);
void func_8002A7D4(u8 mode);
void func_80047BE4(void);
void func_80040788(void);
void func_800406E0(void);

void func_8003A8B0(s32 *arg0) {
    u8 buf[0x40];
    PlayerState *p1;
    PlayerState *p2;
    s32 mode;
    s32 id;

    func_8005018C(D_80179768 + 0x200, &arg0[D_80179770 * 2 + 1]);
    p1 = &D_80176938[0];
    p2 = &D_80176938[1];
    if (!(D_801C1208 & 0x100)) {
        if (D_801C1208 & 8) {
            mode = 1;
        } else {
            mode = 0;
        }
    } else if (D_801C1208 & 8) {
        mode = 1;
    } else {
        mode = 2;
    }
    if (!(D_801C1208 & 2)) {
        if (!(D_801C1208 & 8)) {
            if ((p1->flags & 0x100001) == 1) {
                func_8002A378(p1);
            }
            if ((p2->flags & 0x100001) == 1) {
                func_8002A378(p2);
            }
        }
        id = func_80029DDC();
        if (!(D_801C1208 & 8)) {
            if ((p1->flags & 0x100001) == 1) {
                func_8002A460(p1);
            }
            if ((p2->flags & 0x100001) == 1) {
                func_8002A460(p2);
            }
            if (id != 0) {
                if (!(p1->flags & 0x100000) && !(p2->flags & 0x100000) && id != D_80172300.unk_0C) {
                    func_800403D0(id);
                }
            } else {
                if ((p1->flags & 1) && !(p2->flags & 0x100001) && D_80172300.unk_0C != p1->unk_66) {
                    func_800403D0(p1->unk_66);
                }
                if ((p2->flags & 1) && !(p1->flags & 0x100001) && D_80172300.unk_0C != p2->unk_66) {
                    func_800403D0(p2->unk_66);
                }
            }
        }
    }
    if (!(D_801C1208 & 0x10)) {
        func_80028F10(mode);
        func_800296A4(mode);
        if (!(D_801C1208 & 8)) {
            func_8002A7D4(mode);
        }
        if (D_801C1208 & 8) {
            func_80047BE4();
        }
    }
    func_80040788();
    func_800406E0();
}
